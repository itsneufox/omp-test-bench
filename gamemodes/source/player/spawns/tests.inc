/*
    !        neufox's OMP Test Bench: Spawns Tests
    *        Created by itsneufox

    ?        Description:
             Class selection and spawning. Player 0 is simulated, so natives
             that act on a real game client (SetPlayerPos, cameras) do
             nothing here; the class pool natives are real.
*/
#include <pp_hooks>
hook OnTestBench()
{
    new const count = Spawn_GetClassCount();
    new const original_skin = Player_GetSkin(0);

    // Every class in Spawn_Classes was added, in order, with the right data.
    Test_Check(count > 0, "spawns: at least one class is defined");
    Test_Check(GetAvailableClasses() == count, "spawns: GetAvailableClasses matches the class list");
    for (new classid; classid < count; classid++)
    {
        new team, skin, Float:x, Float:y, Float:z, Float:angle, WEAPON:w1, a1, WEAPON:w2, a2, WEAPON:w3, a3;
        Test_Check(GetPlayerClass(classid, team, skin, x, y, z, angle, w1, a1, w2, a2, w3, a3), "spawns: GetPlayerClass finds every class");
        Test_Check(skin == Spawn_GetClassSkin(classid), "spawns: class skin matches the list");
        Test_Check(team == NO_TEAM, "spawns: classes have no team");
        Test_Check(x == CLASS_PREVIEW_X && y == CLASS_PREVIEW_Y && z == CLASS_PREVIEW_Z && angle == CLASS_PREVIEW_A, "spawns: class position is the preview spot");
        Test_Check(w1 == WEAPON_FIST && a1 == 0 && w2 == WEAPON_FIST && a2 == 0 && w3 == WEAPON_FIST && a3 == 0, "spawns: classes give no weapons");
        Test_Check(0 <= skin <= 311 && skin != 74, "spawns: class skin is a valid skin ID");
    }
    new team, skin;
    Test_Check(!GetPlayerClass(count, team, skin), "spawns: GetPlayerClass rejects the class after the last one");
    Test_Check(!GetPlayerClass(-1, team, skin), "spawns: GetPlayerClass rejects a negative class");

    // OnPlayerRequestClass remembers valid classes and forgets invalid ones.
    for (new classid; classid < count; classid++)
    {
        pawn_call_public("OnPlayerRequestClass", "dd", 0, classid);
        Test_Check(Spawn_GetViewedClass(0) == classid, "spawns: viewed class is remembered");
    }
    static const invalid_classes[] = { -1, cellmin, 319, 320, cellmax };
    for (new i; i < sizeof(invalid_classes); i++)
    {
        pawn_call_public("OnPlayerRequestClass", "dd", 0, 0);
        pawn_call_public("OnPlayerRequestClass", "dd", 0, invalid_classes[i]);
        Test_Check(Spawn_GetViewedClass(0) == -1, "spawns: out-of-range class is ignored");
    }
    pawn_call_public("OnPlayerRequestClass", "dd", 0, count);
    Test_Check(Spawn_GetViewedClass(0) == -1, "spawns: class after the last one is ignored");
    Test_Check(Spawn_GetClassSkin(-1) == -1 && Spawn_GetClassSkin(count) == -1, "spawns: no skin for missing classes");

    // Pressing Spawn: blocked before login, allowed after. The viewed class's
    // skin becomes the player's skin, and the account save writes it.
    Player_SetLoggedIn(0, false);
    Player_SetSkin(0, 250);
    pawn_call_public("OnPlayerRequestClass", "dd", 0, count - 1);
    Test_Check(OnPlayerRequestSpawn(0) == 0, "spawns: Spawn is refused before login");
    Test_Check(Player_GetSkin(0) == 250, "spawns: refused spawn doesn't change the skin");
    Player_SetLoggedIn(0, true);
    for (new classid; classid < count; classid++)
    {
        pawn_call_public("OnPlayerRequestClass", "dd", 0, classid);
        Test_Check(OnPlayerRequestSpawn(0) == 1, "spawns: Spawn is allowed after login");
        Test_Check(Player_GetSkin(0) == Spawn_GetClassSkin(classid), "spawns: chosen class sets the skin");
    }
    Player_SetSkin(0, 250);
    pawn_call_public("OnPlayerRequestClass", "dd", 0, -1);
    Test_Check(OnPlayerRequestSpawn(0) == 1 && Player_GetSkin(0) == 250, "spawns: no valid class keeps the current skin");

    pawn_call_public("OnPlayerRequestClass", "dd", 0, 1);
    OnPlayerRequestSpawn(0);
    new skin_field[32];
    format(skin_field, sizeof(skin_field), "`skin` = %d,", Spawn_GetClassSkin(1));
    Account_Save(0);
    Test_Check(strfind(TestDb_LastQuery, skin_field) != -1, "spawns: chosen skin is saved to the account");

    // A returning player spawns at their saved position.
    Player_SetSavedPos(0, 100.0, 200.0, 30.0, 45.0);
    Player_SetSavedInterior(0, 5);
    OnPlayerRequestSpawn(0);
    new Float:x, Float:y, Float:z, Float:angle;
    Player_GetSavedPos(0, x, y, z, angle);
    Test_Check(x == 100.0 && y == 200.0 && z == 30.0 && Player_GetSavedInterior(0) == 5, "spawns: returning player keeps their saved position");

    // A new account (no saved position) spawns outside, at a spawn point.
    Player_SetSavedPos(0, 0.0, 0.0, 0.0, 0.0);
    Player_SetSavedInterior(0, 5);
    Test_Check(!Player_HasSavedPos(0) && OnPlayerRequestSpawn(0) == 1, "spawns: new account may spawn");
    Test_Check(Player_GetSavedInterior(0) == 0, "spawns: new account spawns outside");

    // After dying, the next spawn is a random spawn point outside.
    for (new i; i < 20; i++)
    {
        Player_SetSavedPos(0, 100.0, 200.0, 30.0, 45.0);
        Player_SetSavedInterior(0, 5);
        pawn_call_public("OnPlayerDeath", "ddd", 0, INVALID_PLAYER_ID, 0);
        Player_GetSavedPos(0, x, y, z, angle);
        new bool:is_spawn_point;
        for (new point; point < Spawn_GetPointCount(); point++)
        {
            new Float:px, Float:py, Float:pz, Float:pa;
            Spawn_GetPoint(point, px, py, pz, pa);
            if (px == x && py == y && pz == z && pa == angle)
            {
                is_spawn_point = true;
            }
        }
        Test_Check(is_spawn_point && Player_GetSavedInterior(0) == 0, "spawns: death respawns at a random spawn point outside");
    }

    // Every spawn point is on Grove Street, inside the ring of shell game tables.
    for (new point; point < Spawn_GetPointCount(); point++)
    {
        new Float:px, Float:py, Float:pz, Float:pa;
        Spawn_GetPoint(point, px, py, pz, pa);
        Test_Check(VectorSize(px - SHELL_CENTER_X, py - SHELL_CENTER_Y, 0.0) < 5.0, "spawns: spawn points are at Grove Street");
    }

    Test_ResetPlayer(0);
    Player_SetSkin(0, original_skin);
    return 0;
}
