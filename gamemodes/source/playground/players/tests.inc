/*
    !        neufox's OMP Test Bench: Players Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every player, class and dialog native against its open.mp
             docs page. Simulated players aren't in open.mp's player pool, so
             the natives are tested on two real NPCs (made here, destroyed at
             the end), and with invalid IDs. Every class edited here is put
             back before player/spawns' tests run.

             An NPC has no game client: values a client reports (health,
             armour, position, angle, weapon, special action, state) come
             from the NPC's own sync, so SetPlayerHealth & co. don't change
             what GetPlayerHealth & co. read. Those getters are checked
             against NPC_Set... values after a server tick, in
             Players_TestSynced (the only part that waits, about 200 ms).

             The test build replaces IsPlayerConnected, GetPlayerPos,
             GetPlayerName and SendClientMessage with fakes (tests/fuzz.pwn,
             tests/transport.inc). This file undefines them to reach the real
             natives and defines them again at the end.
*/
#undef IsPlayerConnected
#undef GetPlayerPos
#undef GetPlayerName
#undef SendClientMessage

static const Players_TestCommands[][] = {
    "mymoney", "mygiveweapon", "myremoveweapon", "myresetweapons", "myammo", "myarmweapon", "myweapons", "myenter",
    "myexit", "myseat", "myhealth", "myarmour", "myskin", "mypos", "myposfindz", "myangle",
    "myinterior", "myworld", "myvelocity", "mydistance", "myfightstyle", "myskill", "myspecialaction", "myanim",
    "myclearanim", "myaniminfo", "mydrunk", "mygravity", "mystate", "mycampos", "mycamlookat", "mycambehind",
    "mycammove", "mycamobject", "mycamplayerobject", "mycaminfo", "mycamtarget", "mywidescreen", "myspectate", "myspectateinfo",
    "mylastshot", "mywanted", "myweather", "mytime", "myclock", "myshopname", "myaudio", "mystopaudio",
    "myexplosion", "mysound", "mybounds", "myremovebuilding", "mymapicon", "myremovemapicon", "mystuntbonus", "mycrimereport",
    "mycollisions", "playerhelp", "myspawninfo", "myspawn", "myclassselection", "myclass", "editclass", "mydialog",
    "mydialoginfo", "myhidedialog", "playerreset", "mymessage", "mygametext", "mygametextf", "mygametextinfo", "myhidegametext",
    "mydeathmessage", "myplayermessage", "myteam", "myscore", "mycolour", "myname", "mychatbubble", "mynametag",
    "mymarker", "mystreamed", "myplayers", "mycontrol", "myghost", "myteleport", "myweaponsallowed", "myrecord"
};

// Test_Check, printing the description of every failure (Test_Check stops after 30).
static stock Players_Check(const bool:condition, const description[])
{
    if (!condition)
    {
        printf("[TEST] players: failed: %s", description);
    }
    return Test_Check(condition, description);
}

#define PLAYERS_TEST_TAGS {_, bool, WEAPON, PLAYER_STATE, FIGHT_STYLE, SPECIAL_ACTION, WEAPONSTATE, CAM_MODE, DIALOG_STYLE, KEY}

// Test_Check, printing both values when they differ.
static stock Players_Is(PLAYERS_TEST_TAGS:actual, PLAYERS_TEST_TAGS:expected, const description[])
{
    if (_:actual != _:expected)
    {
        printf("[TEST] players: \"%s\": got %d, expected %d", description, _:actual, _:expected);
    }
    return Test_Check(_:actual == _:expected, description);
}

static stock Players_Near(const Float:actual, const Float:expected, const description[], const Float:tolerance = 0.01)
{
    new const bool:near = floatabs(actual - expected) <= tolerance;
    if (!near)
    {
        printf("[TEST] players: \"%s\": got %f, expected %f", description, actual, expected);
    }
    return Test_Check(near, description);
}

static stock Players_TestCreateNpc(const name[])
{
    new const npcid = NPC_Create(name);
    if (!(0 <= npcid < MAX_PLAYERS) || !NPC_IsValid(npcid))
    {
        return INVALID_PLAYER_ID;
    }
    NPC_SetPos(npcid, 1000.0, -1000.0, 20.0);
    NPC_Spawn(npcid);
    return npcid;
}

// The class list, to check it's exactly the same after the tests.
static Players_TestClassCount;
static Players_TestClasses[PLAYERS_MAX_CLASSES][E_PLAYERS_CLASS];

static stock Players_TestSaveClasses()
{
    Players_TestClassCount = GetAvailableClasses();
    for (new i; i < Players_TestClassCount && i < PLAYERS_MAX_CLASSES; i++)
    {
        GetPlayerClass(i,
            Players_TestClasses[i][E_PLAYERS_CLASS_TEAM], Players_TestClasses[i][E_PLAYERS_CLASS_SKIN],
            Players_TestClasses[i][E_PLAYERS_CLASS_X], Players_TestClasses[i][E_PLAYERS_CLASS_Y], Players_TestClasses[i][E_PLAYERS_CLASS_Z], Players_TestClasses[i][E_PLAYERS_CLASS_ANGLE],
            Players_TestClasses[i][E_PLAYERS_CLASS_WEAPON1], Players_TestClasses[i][E_PLAYERS_CLASS_AMMO1],
            Players_TestClasses[i][E_PLAYERS_CLASS_WEAPON2], Players_TestClasses[i][E_PLAYERS_CLASS_AMMO2],
            Players_TestClasses[i][E_PLAYERS_CLASS_WEAPON3], Players_TestClasses[i][E_PLAYERS_CLASS_AMMO3]
        );
    }
    return 1;
}

static stock bool:Players_TestClassesUnchanged()
{
    if (GetAvailableClasses() != Players_TestClassCount)
    {
        return false;
    }
    for (new i; i < Players_TestClassCount && i < PLAYERS_MAX_CLASSES; i++)
    {
        new data[E_PLAYERS_CLASS];
        GetPlayerClass(i,
            data[E_PLAYERS_CLASS_TEAM], data[E_PLAYERS_CLASS_SKIN],
            data[E_PLAYERS_CLASS_X], data[E_PLAYERS_CLASS_Y], data[E_PLAYERS_CLASS_Z], data[E_PLAYERS_CLASS_ANGLE],
            data[E_PLAYERS_CLASS_WEAPON1], data[E_PLAYERS_CLASS_AMMO1],
            data[E_PLAYERS_CLASS_WEAPON2], data[E_PLAYERS_CLASS_AMMO2],
            data[E_PLAYERS_CLASS_WEAPON3], data[E_PLAYERS_CLASS_AMMO3]
        );
        for (new E_PLAYERS_CLASS:field; field < E_PLAYERS_CLASS; field++)
        {
            if (data[field] != Players_TestClasses[i][field]) return false;
        }
    }
    return true;
}

#include <pp_hooks>
hook OnTestBench()
{
    for (new i; i < sizeof(Players_TestCommands); i++)
    {
        Test_CheckCommand(Players_TestCommands[i], ADMIN_LEVEL_NONE);
    }
    Players_TestSaveClasses();

    Players_TestInvalidIds();

    new const npc = Players_TestCreateNpc("PgPlayerA");
    new const other = Players_TestCreateNpc("PgPlayerB");
    Players_Check(npc != INVALID_PLAYER_ID && other != INVALID_PLAYER_ID, "players: two test NPCs were created");
    if (npc != INVALID_PLAYER_ID && other != INVALID_PLAYER_ID)
    {
        Players_TestCharacter(npc);
        Players_TestWorld(npc);
        Players_TestClient(npc, other);
        Players_TestEquipment(npc);
        Players_TestCamera(npc, other);
        Players_TestClassNatives(npc);
        Players_TestDialogs(npc);
        Players_TestModule(npc);
        Players_TestCommandsOn(npc);
    }

    // Every command with random input: on simulated player 0, then on a real NPC.
    for (new i; i < sizeof(Players_TestCommands); i++)
    {
        Test_FuzzCommand(Players_TestCommands[i]);
        // /editclass edits the real class list (classes aren't per player).
        if (npc != INVALID_PLAYER_ID && strcmp(Players_TestCommands[i], "editclass"))
        {
            Test_FuzzCommand(Players_TestCommands[i], 20, npc);
        }
    }
    Players_RestoreClasses();
    Players_Check(Players_TestClassesUnchanged(), "players: every class is back the way it was (spawns tests run next)");
    Players_Check(!Players_AreClassesEdited(), "players: /editclass reset leaves nothing edited");

    if (npc != INVALID_PLAYER_ID)
    {
        Players_ResetPlayer(npc);
        NPC_Destroy(npc);
    }
    if (other != INVALID_PLAYER_ID)
    {
        Players_ResetPlayer(other);
        NPC_Destroy(other);
    }
    Players_ResetPlayer(0);

    Test_BeginAsync();
    pawn_call_public("Players_TestSynced", "");
    return 0;
}

// ==============================================================================================================================================================
// Invalid player IDs: every native's documented failure value
// ==============================================================================================================================================================
static stock Players_TestInvalidIds()
{
    static const bad_ids[] = { INVALID_PLAYER_ID, -1, MAX_PLAYERS };
    for (new i; i < sizeof(bad_ids); i++)
    {
        new const id = bad_ids[i];
        new Float:x, Float:y, Float:z, Float:w, a, b, KEY:keys, text[64], WEAPON:weapon, DIALOG_STYLE:style;

        // Your world
        Players_Is(SetPlayerWantedLevel(id, 3), false, "players: SetPlayerWantedLevel fails for a bad ID");
        Players_Is(GetPlayerWantedLevel(id), 0, "players: GetPlayerWantedLevel is 0 for a bad ID");
        Players_Is(SetPlayerWeather(id, 5), false, "players: SetPlayerWeather fails for a bad ID");
        // No failure value documented: -1.
        Players_Is(GetPlayerWeather(id), -1, "players: GetPlayerWeather is -1 for a bad ID");
        Players_Is(SetPlayerShopName(id, "FDPIZA"), false, "players: SetPlayerShopName fails for a bad ID");
        Players_Is(PlayAudioStreamForPlayer(id, "http://example.com/a.mp3"), false, "players: PlayAudioStreamForPlayer fails for a bad ID");
        Players_Is(StopAudioStreamForPlayer(id), false, "players: StopAudioStreamForPlayer fails for a bad ID");
        // docs: always true, even when the player doesn't exist; open.mp 1.6.7 returns false.
        Players_Is(CreateExplosionForPlayer(id, 0.0, 0.0, 0.0, 1, 5.0), false, "players: CreateExplosionForPlayer is false for a bad ID (docs: always true)");
        Players_Is(SetPlayerTime(id, 12, 0), false, "players: SetPlayerTime fails for a bad ID");
        Players_Is(GetPlayerTime(id, a, b), false, "players: GetPlayerTime fails for a bad ID");
        Players_Is(PlayerHasClockEnabled(id), false, "players: PlayerHasClockEnabled is false for a bad ID");
        Players_Is(TogglePlayerClock(id, true), false, "players: TogglePlayerClock fails for a bad ID");
        Players_Is(PlayerPlaySound(id, 1057), false, "players: PlayerPlaySound fails for a bad ID");
        Players_Is(SetPlayerWorldBounds(id, 10.0, -10.0, 10.0, -10.0), false, "players: SetPlayerWorldBounds fails for a bad ID");
        Players_Is(ClearPlayerWorldBounds(id), false, "players: ClearPlayerWorldBounds fails for a bad ID");
        Players_Is(GetPlayerWorldBounds(id, x, y, z, w), false, "players: GetPlayerWorldBounds fails for a bad ID");
        Players_Is(RemoveBuildingForPlayer(id, 615, 0.0, 0.0, 0.0, 10.0), false, "players: RemoveBuildingForPlayer fails for a bad ID");
        Players_Is(GetPlayerBuildingsRemoved(id), 0, "players: GetPlayerBuildingsRemoved is 0 for a bad ID");
        Players_Is(SetPlayerMapIcon(id, 0, 0.0, 0.0, 0.0, 5, 0), false, "players: SetPlayerMapIcon fails for a bad ID");
        Players_Is(RemovePlayerMapIcon(id, 0), false, "players: RemovePlayerMapIcon fails for a bad ID");
        Players_Is(EnableStuntBonusForPlayer(id, true), false, "players: EnableStuntBonusForPlayer fails for a bad ID");
        Players_Is(IsPlayerInRangeOfPoint(id, 100000.0, 0.0, 0.0, 0.0), false, "players: IsPlayerInRangeOfPoint is false for a bad ID");
        Players_Is(PlayCrimeReportForPlayer(id, id, 16), false, "players: PlayCrimeReportForPlayer fails for a bad ID");
        Players_Is(DisableRemoteVehicleCollisions(id, true), false, "players: DisableRemoteVehicleCollisions fails for a bad ID");
        Players_Is(SetPlayerGravity(id, 0.01), false, "players: SetPlayerGravity fails for a bad ID");
        Players_Near(GetPlayerGravity(id), 0.0, "players: GetPlayerGravity is 0.0 for a bad ID", 0.0);

        // Character
        Players_Is(SetPlayerDrunkLevel(id, 3000), false, "players: SetPlayerDrunkLevel fails for a bad ID");
        Players_Is(GetPlayerDrunkLevel(id), 0, "players: GetPlayerDrunkLevel is 0 for a bad ID");
        Players_Is(SetPlayerInterior(id, 1), false, "players: SetPlayerInterior fails for a bad ID");
        Players_Is(GetPlayerInterior(id), 0, "players: GetPlayerInterior is 0 for a bad ID");
        Players_Is(SetPlayerSkin(id, 100), false, "players: SetPlayerSkin fails for a bad ID");
        Players_Is(GetPlayerSkin(id), 0, "players: GetPlayerSkin is 0 for a bad ID");
        Players_Is(SetPlayerHealth(id, 50.0), false, "players: SetPlayerHealth fails for a bad ID");
        Players_Is(GetPlayerHealth(id, x), false, "players: GetPlayerHealth fails for a bad ID");
        Players_Is(GetPlayerState(id), PLAYER_STATE_NONE, "players: GetPlayerState is PLAYER_STATE_NONE for a bad ID");
        Players_Is(SetPlayerFightingStyle(id, FIGHT_STYLE_BOXING), false, "players: SetPlayerFightingStyle fails for a bad ID");
        Players_Is(GetPlayerFightingStyle(id), FIGHT_STYLE_NORMAL, "players: GetPlayerFightingStyle is FIGHT_STYLE_NORMAL for a bad ID");
        Players_Is(SetPlayerVelocity(id, 1.0, 0.0, 0.0), false, "players: SetPlayerVelocity fails for a bad ID");
        Players_Is(GetPlayerVelocity(id, x, y, z), false, "players: GetPlayerVelocity fails for a bad ID");
        Players_Near(GetPlayerDistanceFromPoint(id, 10.0, 0.0, 0.0), 0.0, "players: GetPlayerDistanceFromPoint is 0.0 for a bad ID", 0.0);
        Players_Is(SetPlayerPos(id, 0.0, 0.0, 3.0), false, "players: SetPlayerPos fails for a bad ID");
        Players_Is(GetPlayerPos(id, x, y, z), false, "players: GetPlayerPos fails for a bad ID");
        Players_Is(SetPlayerFacingAngle(id, 90.0), false, "players: SetPlayerFacingAngle fails for a bad ID");
        Players_Is(GetPlayerFacingAngle(id, x), false, "players: GetPlayerFacingAngle fails for a bad ID");
        Players_Is(SetPlayerPosFindZ(id, 0.0, 0.0, 3.0), false, "players: SetPlayerPosFindZ fails for a bad ID");
        Players_Is(SetPlayerSkillLevel(id, WEAPONSKILL_PISTOL, 500), false, "players: SetPlayerSkillLevel fails for a bad ID");
        Players_Is(GetPlayerSkillLevel(id, WEAPONSKILL_PISTOL), 0, "players: GetPlayerSkillLevel is 0 for a bad ID");
        Players_Is(SetPlayerSpecialAction(id, SPECIAL_ACTION_HANDSUP), false, "players: SetPlayerSpecialAction fails for a bad ID");
        Players_Is(GetPlayerSpecialAction(id), SPECIAL_ACTION_NONE, "players: GetPlayerSpecialAction is SPECIAL_ACTION_NONE for a bad ID");
        // docs: ApplyAnimation and ClearAnimations always return true, even for a
        // player who doesn't exist; open.mp 1.6.7 returns false.
        Players_Is(ApplyAnimation(id, "DANCING", "dance_loop", 4.1, true, false, false, false, 0), false, "players: ApplyAnimation is false for a bad ID (docs: always true)");
        Players_Is(ClearAnimations(id), false, "players: ClearAnimations is false for a bad ID (docs: always true)");
        Players_Is(GetPlayerAnimationIndex(id), 0, "players: GetPlayerAnimationIndex is 0 for a bad ID");
        Players_Is(GetPlayerCustomSkin(id), 0, "players: GetPlayerCustomSkin is 0 for a bad ID");
        Players_Is(GetPlayerRotationQuat(id, w, x, y, z), false, "players: GetPlayerRotationQuat fails for a bad ID");

        // Messages and players
        Players_Is(SendClientMessage(id, -1, "x"), false, "players: SendClientMessage fails for a bad ID");
        Players_Is(GameTextForPlayer(id, "x", 1000, 3), false, "players: GameTextForPlayer fails for a bad ID");
        Players_Is(HideGameTextForPlayer(id, 3), false, "players: HideGameTextForPlayer fails for a bad ID");
        Players_Is(HasGameText(id, 3), false, "players: HasGameText is false for a bad ID");
        Players_Is(GetGameText(id, 3, text, sizeof(text), a, b), false, "players: GetGameText fails for a bad ID");
        Players_Is(SendDeathMessageToPlayer(id, INVALID_PLAYER_ID, INVALID_PLAYER_ID, 0), false, "players: SendDeathMessageToPlayer fails for a bad ID");
        Players_Is(SendPlayerMessageToPlayer(id, id, "x"), false, "players: SendPlayerMessageToPlayer fails for a bad ID");
        Players_Is(SetPlayerTeam(id, 1), false, "players: SetPlayerTeam fails for a bad ID");
        Players_Is(GetPlayerTeam(id), -1, "players: GetPlayerTeam is -1 for a bad ID");
        Players_Is(SetPlayerScore(id, 10), false, "players: SetPlayerScore fails for a bad ID");
        Players_Is(GetPlayerScore(id), 0, "players: GetPlayerScore is 0 for a bad ID");
        Players_Is(SetPlayerColor(id, 0xFF0000FF), false, "players: SetPlayerColor fails for a bad ID");
        Players_Is(GetPlayerColor(id), 0, "players: GetPlayerColor is 0 for a bad ID");
        Players_Is(SetPlayerName(id, "Nobody"), 0, "players: SetPlayerName is 0 for a bad ID");
        Players_Is(GetPlayerName(id, text), 0, "players: GetPlayerName is 0 for a bad ID");
        Players_Is(SetPlayerVirtualWorld(id, 1), false, "players: SetPlayerVirtualWorld fails for a bad ID");
        Players_Is(GetPlayerVirtualWorld(id), 0, "players: GetPlayerVirtualWorld is 0 for a bad ID");
        Players_Is(IsPlayerNPC(id), false, "players: IsPlayerNPC is false for a bad ID");
        Players_Is(IsPlayerConnected(id), false, "players: IsPlayerConnected is false for a bad ID");
        Players_Is(IsPlayerStreamedIn(id, id), false, "players: IsPlayerStreamedIn is false for a bad ID");
        Players_Is(SetPlayerChatBubble(id, "x", -1, 10.0, 1000), false, "players: SetPlayerChatBubble fails for a bad ID");
        Players_Is(ShowPlayerNameTagForPlayer(id, id, false), false, "players: ShowPlayerNameTagForPlayer fails for a bad ID");
        Players_Is(TogglePlayerControllable(id, false), false, "players: TogglePlayerControllable fails for a bad ID");
        Players_Is(IsPlayerControllable(id), false, "players: IsPlayerControllable is false for a bad ID");
        Players_Is(GetPlayerKeys(id, keys, a, b), false, "players: GetPlayerKeys fails for a bad ID");
        Players_Is(SetPlayerMarkerForPlayer(id, id, -1), false, "players: SetPlayerMarkerForPlayer fails for a bad ID");
        Players_Is(GetPlayerMarkerForPlayer(id, id), 0, "players: GetPlayerMarkerForPlayer is 0 for a bad ID");
        Players_Is(StartRecordingPlayerData(id, PLAYER_RECORDING_TYPE_ONFOOT, "playground_bad"), false, "players: StartRecordingPlayerData fails for a bad ID");
        Players_Is(StopRecordingPlayerData(id), false, "players: StopRecordingPlayerData fails for a bad ID");
        Players_Is(IsPlayerSpawned(id), false, "players: IsPlayerSpawned is false for a bad ID");
        // docs: TogglePlayerGhostMode and AllowPlayerWeapons always return true;
        // open.mp 1.6.7 returns false for a bad ID.
        Players_Is(TogglePlayerGhostMode(id, true), false, "players: TogglePlayerGhostMode is false for a bad ID (docs: always true)");
        Players_Is(GetPlayerGhostMode(id), false, "players: GetPlayerGhostMode is false for a bad ID");
        Players_Is(AllowPlayerTeleport(id, true), false, "players: AllowPlayerTeleport fails for a bad ID");
        Players_Is(IsPlayerTeleportAllowed(id), false, "players: IsPlayerTeleportAllowed is false for a bad ID");
        Players_Is(AllowPlayerWeapons(id, true), false, "players: AllowPlayerWeapons is false for a bad ID (docs: always true)");
        Players_Is(ArePlayerWeaponsAllowed(id), false, "players: ArePlayerWeaponsAllowed is false for a bad ID");
        Players_Is(IsPlayerUsingOfficialClient(id), false, "players: IsPlayerUsingOfficialClient is 0 for a bad ID");
        Players_Is(IsPlayerUsingOmp(id), false, "players: IsPlayerUsingOmp is 0 for a bad ID");
        Players_Is(IsPlayerInDriveByMode(id), false, "players: IsPlayerInDriveByMode is false for a bad ID");
        Players_Is(IsPlayerCuffed(id), false, "players: IsPlayerCuffed is false for a bad ID");
        Players_Is(GetPlayerAnimFlags(id), 0, "players: GetPlayerAnimFlags is 0 for a bad ID");
        Players_Is(GetPlayerAnimationFlags(id), 0, "players: GetPlayerAnimationFlags is 0 for a bad ID");
        Players_Near(GetPlayerZAim(id), 0.0, "players: GetPlayerZAim is 0.0 for a bad ID", 0.0);
        Players_Near(GetPlayerAimZ(id), 0.0, "players: GetPlayerAimZ is 0.0 for a bad ID", 0.0);

        // Money, weapons, vehicles
        Players_Is(GetPlayerMoney(id), 0, "players: GetPlayerMoney is 0 for a bad ID");
        Players_Is(ResetPlayerMoney(id), false, "players: ResetPlayerMoney fails for a bad ID");
        Players_Is(GivePlayerMoney(id, 100), false, "players: GivePlayerMoney fails for a bad ID");
        Players_Is(SetPlayerArmour(id, 50.0), false, "players: SetPlayerArmour fails for a bad ID");
        Players_Is(GetPlayerArmour(id, x), false, "players: GetPlayerArmour fails for a bad ID");
        Players_Is(GivePlayerWeapon(id, WEAPON_DEAGLE, 10), false, "players: GivePlayerWeapon fails for a bad ID");
        Players_Is(RemovePlayerWeapon(id, WEAPON_DEAGLE), false, "players: RemovePlayerWeapon fails for a bad ID");
        Players_Is(GetPlayerWeapon(id), -1, "players: GetPlayerWeapon is -1 for a bad ID");
        Players_Is(ResetPlayerWeapons(id), false, "players: ResetPlayerWeapons fails for a bad ID");
        Players_Is(SetPlayerAmmo(id, WEAPON_DEAGLE, 10), false, "players: SetPlayerAmmo fails for a bad ID");
        Players_Is(SetPlayerArmedWeapon(id, WEAPON_DEAGLE), false, "players: SetPlayerArmedWeapon fails for a bad ID");
        Players_Is(GetPlayerAmmo(id), 0, "players: GetPlayerAmmo is 0 for a bad ID");
        Players_Is(GetPlayerWeaponData(id, WEAPON_SLOT_PISTOL, weapon, a), false, "players: GetPlayerWeaponData fails for a bad ID");
        Players_Is(GetPlayerWeaponState(id), WEAPONSTATE_NO_BULLETS, "players: GetPlayerWeaponState is 0 for a bad ID");
        // docs: 0 when not in a vehicle (no failure value); a bad ID gives INVALID_VEHICLE_ID.
        Players_Is(GetPlayerVehicleID(id), INVALID_VEHICLE_ID, "players: GetPlayerVehicleID is INVALID_VEHICLE_ID for a bad ID");
        Players_Is(GetPlayerVehicleSeat(id), -1, "players: GetPlayerVehicleSeat is -1 for a bad ID");
        Players_Is(PutPlayerInVehicle(id, 1, 0), false, "players: PutPlayerInVehicle fails for a bad ID");
        Players_Is(IsPlayerInVehicle(id, 1), false, "players: IsPlayerInVehicle is false for a bad ID");
        Players_Is(IsPlayerInAnyVehicle(id), false, "players: IsPlayerInAnyVehicle is false for a bad ID");
        Players_Is(RemovePlayerFromVehicle(id), false, "players: RemovePlayerFromVehicle fails for a bad ID");
        Players_Is(GetPlayerSurfingVehicleID(id), INVALID_VEHICLE_ID, "players: GetPlayerSurfingVehicleID is INVALID_VEHICLE_ID for a bad ID");
        Players_Is(GetPlayerSurfingObjectID(id), INVALID_OBJECT_ID, "players: GetPlayerSurfingObjectID is INVALID_OBJECT_ID for a bad ID");
        Players_Is(GetPlayerSurfingOffsets(id, x, y, z), false, "players: GetPlayerSurfingOffsets fails for a bad ID");

        // Camera and spectating
        Players_Is(SetPlayerCameraPos(id, 0.0, 0.0, 10.0), false, "players: SetPlayerCameraPos fails for a bad ID");
        Players_Is(SetPlayerCameraLookAt(id, 0.0, 0.0, 0.0), false, "players: SetPlayerCameraLookAt fails for a bad ID");
        Players_Is(SetCameraBehindPlayer(id), false, "players: SetCameraBehindPlayer fails for a bad ID");
        Players_Is(GetPlayerCameraPos(id, x, y, z), false, "players: GetPlayerCameraPos fails for a bad ID");
        Players_Is(PlayerSpectatePlayer(id, id), false, "players: PlayerSpectatePlayer fails for a bad ID");
        Players_Is(PlayerSpectateVehicle(id, 1), false, "players: PlayerSpectateVehicle fails for a bad ID");
        Players_Is(GetPlayerLastShotVectors(id, x, y, z, w, w, w), false, "players: GetPlayerLastShotVectors fails for a bad ID");
        Players_Is(GetPlayerCameraTargetPlayer(id), INVALID_PLAYER_ID, "players: GetPlayerCameraTargetPlayer is INVALID_PLAYER_ID for a bad ID");
        Players_Is(GetPlayerCameraTargetActor(id), INVALID_ACTOR_ID, "players: GetPlayerCameraTargetActor is INVALID_ACTOR_ID for a bad ID");
        Players_Is(GetPlayerCameraTargetObject(id), INVALID_OBJECT_ID, "players: GetPlayerCameraTargetObject is INVALID_OBJECT_ID for a bad ID");
        Players_Is(GetPlayerCameraTargetVehicle(id), INVALID_VEHICLE_ID, "players: GetPlayerCameraTargetVehicle is INVALID_VEHICLE_ID for a bad ID");
        Players_Is(TogglePlayerSpectating(id, true), false, "players: TogglePlayerSpectating fails for a bad ID");
        Players_Is(EnablePlayerCameraTarget(id, true), false, "players: EnablePlayerCameraTarget fails for a bad ID");
        Players_Is(InterpolateCameraPos(id, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1000), false, "players: InterpolateCameraPos fails for a bad ID");
        Players_Is(InterpolateCameraLookAt(id, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1000), false, "players: InterpolateCameraLookAt fails for a bad ID");
        Players_Is(AttachCameraToObject(id, 0), false, "players: AttachCameraToObject fails for a bad ID");
        Players_Is(AttachCameraToPlayerObject(id, 0), false, "players: AttachCameraToPlayerObject fails for a bad ID");
        Players_Near(GetPlayerCameraAspectRatio(id), 0.0, "players: GetPlayerCameraAspectRatio is 0.0 for a bad ID", 0.0);
        Players_Is(GetPlayerCameraFrontVector(id, x, y, z), false, "players: GetPlayerCameraFrontVector fails for a bad ID");
        Players_Is(GetPlayerCameraMode(id), CAM_MODE_DISCONNECTED, "players: GetPlayerCameraMode is -1 for a bad ID");
        Players_Is(GetPlayerTargetPlayer(id), INVALID_PLAYER_ID, "players: GetPlayerTargetPlayer is INVALID_PLAYER_ID for a bad ID");
        Players_Is(GetPlayerTargetActor(id), INVALID_ACTOR_ID, "players: GetPlayerTargetActor is INVALID_ACTOR_ID for a bad ID");
        Players_Near(GetPlayerCameraZoom(id), 0.0, "players: GetPlayerCameraZoom is 0.0 for a bad ID", 0.0);
        Players_Is(IsPlayerCameraTargetEnabled(id), false, "players: IsPlayerCameraTargetEnabled is false for a bad ID");
        Players_Is(TogglePlayerWidescreen(id, true), false, "players: TogglePlayerWidescreen fails for a bad ID");
        Players_Is(IsPlayerWidescreenToggled(id), false, "players: IsPlayerWidescreenToggled is false for a bad ID");
        // No failure value documented: 0.
        Players_Is(GetPlayerSpectateID(id), 0, "players: GetPlayerSpectateID is 0 for a bad ID");
        Players_Is(GetPlayerSpectateType(id), 0, "players: GetPlayerSpectateType is 0 (none) for a bad ID");

        // Classes, spawning, dialogs
        Players_Is(SetSpawnInfo(id, NO_TEAM, 0, 0.0, 0.0, 3.0, 0.0), false, "players: SetSpawnInfo fails for a bad ID");
        Players_Is(GetSpawnInfo(id, a, b), false, "players: GetSpawnInfo fails for a bad ID");
        Players_Is(SpawnPlayer(id), false, "players: SpawnPlayer fails for a bad ID");
        Players_Is(ForceClassSelection(id), false, "players: ForceClassSelection fails for a bad ID");
        Players_Is(ShowPlayerDialog(id, PLAYERS_DIALOG_ID, DIALOG_STYLE_MSGBOX, "t", "b", "OK", ""), false, "players: ShowPlayerDialog fails for a bad ID");
        Players_Is(HidePlayerDialog(id), false, "players: HidePlayerDialog fails for a bad ID");
        Players_Is(GetPlayerDialogID(id), INVALID_DIALOG_ID, "players: GetPlayerDialogID is INVALID_DIALOG_ID for a bad ID");
        Players_Is(GetPlayerDialogData(id, style, text, sizeof(text), text, sizeof(text), text, sizeof(text), text, sizeof(text)), false, "players: GetPlayerDialogData fails for a bad ID");
    }
}

// ==============================================================================================================================================================
// Character
// ==============================================================================================================================================================
static stock Players_TestCharacter(const npc)
{
    new Float:value, Float:x, Float:y, Float:z;

    // Client-reported values: the setters only tell the (missing) client, so
    // the getters keep the NPC's own values. Players_TestSynced reads them.
    Players_Is(SetPlayerHealth(npc, 55.0), true, "players: SetPlayerHealth works on an NPC");
    Players_Is(GetPlayerHealth(npc, value), true, "players: GetPlayerHealth is true for an NPC");
    Players_Near(value, 100.0, "players: GetPlayerHealth keeps the NPC's own health (100), not SetPlayerHealth's");
    Players_Is(SetPlayerArmour(npc, 75.0), true, "players: SetPlayerArmour works on an NPC");
    Players_Is(GetPlayerArmour(npc, value), true, "players: GetPlayerArmour is true for an NPC");
    Players_Near(value, 0.0, "players: GetPlayerArmour keeps the NPC's own armour (0)");

    Players_Is(SetPlayerSkin(npc, 250), true, "players: SetPlayerSkin works on an NPC");
    Players_Is(GetPlayerSkin(npc), 250, "players: GetPlayerSkin reads it back");
    Players_Is(GetPlayerCustomSkin(npc), 0, "players: GetPlayerCustomSkin is 0 without a custom skin");
    // docs: success is reported for an invalid skin, but the skin becomes 0 (CJ);
    // open.mp 1.6.7 keeps 400 (GetPlayerSkin reads it back).
    Players_Is(SetPlayerSkin(npc, 400), true, "players: SetPlayerSkin is true for skin 400");
    Players_Is(GetPlayerSkin(npc), 400, "players: GetPlayerSkin reads skin 400 back (docs say it becomes 0)");
    if (GetPlayerSkin(npc) == 400)
    {
        print("[TEST] note: SetPlayerSkin(400) keeps skin 400 (docs: becomes skin 0)");
    }
    SetPlayerSkin(npc, 250);

    // Position: GetPlayerPos is where the NPC is (NPC_SetPos); SetPlayerPos only tells the client.
    NPC_SetPos(npc, 100.0, 200.0, 10.0);
    Players_Is(GetPlayerPos(npc, x, y, z), true, "players: GetPlayerPos is true for an NPC");
    Players_Check(x == 100.0 && y == 200.0 && z == 10.0, "players: GetPlayerPos reads the NPC's position");
    Players_Is(SetPlayerPos(npc, 300.0, 400.0, 10.0), true, "players: SetPlayerPos works on an NPC");
    GetPlayerPos(npc, x, y, z);
    Players_Check(x == 100.0 && y == 200.0, "players: SetPlayerPos doesn't move an NPC (no client to move)");
    Players_Near(GetPlayerDistanceFromPoint(npc, 103.0, 204.0, 10.0), 5.0, "players: GetPlayerDistanceFromPoint is 5.0 for a 3-4-5 triangle");
    Players_Near(GetPlayerDistanceFromPoint(npc, 100.0, 200.0, 10.0), 0.0, "players: GetPlayerDistanceFromPoint is 0.0 at the player");
    Players_Is(IsPlayerInRangeOfPoint(npc, 5.1, 103.0, 204.0, 10.0), true, "players: IsPlayerInRangeOfPoint is true just inside the range");
    Players_Is(IsPlayerInRangeOfPoint(npc, 4.9, 103.0, 204.0, 10.0), false, "players: IsPlayerInRangeOfPoint is false just outside it");
    Players_Is(SetPlayerPosFindZ(npc, 110.0, 210.0, 10.0), true, "players: SetPlayerPosFindZ works on an NPC");

    Players_Is(SetPlayerFacingAngle(npc, 90.0), true, "players: SetPlayerFacingAngle works on an NPC");
    Players_Is(GetPlayerFacingAngle(npc, value), true, "players: GetPlayerFacingAngle is true for an NPC");
    new Float:qw, Float:qx, Float:qy, Float:qz;
    Players_Is(GetPlayerRotationQuat(npc, qw, qx, qy, qz), true, "players: GetPlayerRotationQuat is true for an NPC");
    Players_Near(qw * qw + qx * qx + qy * qy + qz * qz, 1.0, "players: GetPlayerRotationQuat is a unit quaternion");

    Players_Is(SetPlayerInterior(npc, 5), true, "players: SetPlayerInterior works on an NPC");
    // The NPC's own interior (NPC_SetInterior) wins; see Players_TestSynced.
    Players_Is(GetPlayerInterior(npc), NPC_GetInterior(npc), "players: GetPlayerInterior is the NPC's interior");

    Players_Is(SetPlayerVirtualWorld(npc, 7), true, "players: SetPlayerVirtualWorld works on an NPC");
    Players_Is(GetPlayerVirtualWorld(npc), 7, "players: GetPlayerVirtualWorld reads it back");
    SetPlayerVirtualWorld(npc, 0);

    Players_Is(SetPlayerVelocity(npc, 1.0, 2.0, 0.5), true, "players: SetPlayerVelocity works on an NPC");
    Players_Is(GetPlayerVelocity(npc, x, y, z), true, "players: GetPlayerVelocity is true for an NPC");
    Players_Check(x == 0.0 && y == 0.0 && z == 0.0, "players: GetPlayerVelocity keeps the NPC's own velocity (standing still)");

    Players_Is(GetPlayerFightingStyle(npc), FIGHT_STYLE_NORMAL, "players: the default fighting style is FIGHT_STYLE_NORMAL");
    Players_Is(SetPlayerFightingStyle(npc, FIGHT_STYLE_KUNGFU), true, "players: SetPlayerFightingStyle works on an NPC");
    Players_Is(GetPlayerFightingStyle(npc), FIGHT_STYLE_KUNGFU, "players: GetPlayerFightingStyle reads it back");
    SetPlayerFightingStyle(npc, FIGHT_STYLE_NORMAL);

    Players_Is(SetPlayerSkillLevel(npc, WEAPONSKILL_PISTOL, 500), true, "players: SetPlayerSkillLevel works on an NPC");
    Players_Is(GetPlayerSkillLevel(npc, WEAPONSKILL_PISTOL), 500, "players: GetPlayerSkillLevel reads it back");
    Players_Is(SetPlayerSkillLevel(npc, WEAPONSKILL_SNIPERRIFLE, 999), true, "players: SetPlayerSkillLevel takes the last skill");
    Players_Is(GetPlayerSkillLevel(npc, WEAPONSKILL_SNIPERRIFLE), 999, "players: the last skill reads back");
    // docs: 0 for an invalid weapon skill.
    Players_Is(GetPlayerSkillLevel(npc, WEAPONSKILL:11), 0, "players: GetPlayerSkillLevel is 0 for skill 11");
    Players_Is(GetPlayerSkillLevel(npc, WEAPONSKILL:-1), 0, "players: GetPlayerSkillLevel is 0 for skill -1");

    Players_Is(SetPlayerSpecialAction(npc, SPECIAL_ACTION_HANDSUP), true, "players: SetPlayerSpecialAction works on an NPC");
    Players_Is(GetPlayerSpecialAction(npc), SPECIAL_ACTION_NONE, "players: GetPlayerSpecialAction keeps the NPC's own action");

    Players_Is(ApplyAnimation(npc, "DANCING", "dance_loop", 4.1, true, false, false, false, 0, SYNC_ALL), true, "players: ApplyAnimation works on an NPC");
    Players_Is(ApplyAnimation(npc, "NOT_A_LIBRARY", "nothing", 4.1, false, false, false, false, 0), true, "players: ApplyAnimation is true for a library that doesn't exist (docs)");
    new const index = GetPlayerAnimationIndex(npc);
    Players_Check(index >= 0, "players: GetPlayerAnimationIndex is never negative");
    Players_Check(GetPlayerAnimFlags(npc) == GetPlayerAnimationFlags(npc), "players: GetPlayerAnimationFlags is GetPlayerAnimFlags");
    Players_Is(ClearAnimations(npc, SYNC_ALL), true, "players: ClearAnimations works on an NPC");

    Players_Is(SetPlayerDrunkLevel(npc, 3000), true, "players: SetPlayerDrunkLevel works on an NPC");
    Players_Is(GetPlayerDrunkLevel(npc), 3000, "players: GetPlayerDrunkLevel reads it back");
    SetPlayerDrunkLevel(npc, 0);

    // docs: default gravity is 0.008.
    Players_Near(GetPlayerGravity(npc), 0.008, "players: GetPlayerGravity starts at 0.008", 0.0001);
    Players_Is(SetPlayerGravity(npc, 0.02), true, "players: SetPlayerGravity works on an NPC");
    Players_Near(GetPlayerGravity(npc), 0.02, "players: GetPlayerGravity reads it back", 0.0001);
    SetPlayerGravity(npc, 0.008);

    // PLAYER_STATE_ONFOOT after its first sync (Players_TestSynced).
    new const PLAYER_STATE:spawn_state = GetPlayerState(npc);
    Players_Check(spawn_state == PLAYER_STATE_SPAWNED || spawn_state == PLAYER_STATE_ONFOOT, "players: a just-spawned NPC is PLAYER_STATE_SPAWNED (or already on foot)");
    Players_Is(IsPlayerSpawned(npc), true, "players: IsPlayerSpawned is true for a spawned NPC");
    Players_Is(IsPlayerNPC(npc), true, "players: IsPlayerNPC is true for an NPC");
    Players_Is(IsPlayerConnected(npc), true, "players: IsPlayerConnected is true for an NPC");
    Players_Is(IsPlayerCuffed(npc), false, "players: IsPlayerCuffed is false without the cuffed special action");
    Players_Is(IsPlayerInDriveByMode(npc), false, "players: IsPlayerInDriveByMode is false on foot");
    Players_Is(IsPlayerUsingOfficialClient(npc), false, "players: IsPlayerUsingOfficialClient is 0 for an NPC");
    // NPCs never report a client, so the value differs between machines
    // (1 on some, 0 on GitHub's runners): only check it's a valid bool.
    new const using_omp = _:IsPlayerUsingOmp(npc);
    Test_Check(using_omp == 0 || using_omp == 1, "players: IsPlayerUsingOmp is 0 or 1 for an NPC");
    Players_Near(GetPlayerZAim(npc), GetPlayerAimZ(npc), "players: GetPlayerAimZ is GetPlayerZAim", 0.0);
    new KEY:keys, updown, leftright;
    Players_Is(GetPlayerKeys(npc, keys, updown, leftright), true, "players: GetPlayerKeys is true for an NPC");
    Players_Check(keys == KEY_NONE && updown == 0 && leftright == 0, "players: an idle NPC holds no keys");

}

// ==============================================================================================================================================================
// Your world
// ==============================================================================================================================================================
static stock Players_TestWorld(const npc)
{
    Players_Is(SetPlayerWantedLevel(npc, 4), true, "players: SetPlayerWantedLevel works on an NPC");
    Players_Is(GetPlayerWantedLevel(npc), 4, "players: GetPlayerWantedLevel reads it back");
    SetPlayerWantedLevel(npc, 0);

    Players_Is(SetPlayerWeather(npc, 9), true, "players: SetPlayerWeather works on an NPC");
    Players_Is(GetPlayerWeather(npc), 9, "players: GetPlayerWeather reads it back");

    new hour, minute;
    Players_Is(SetPlayerTime(npc, 12, 30), true, "players: SetPlayerTime works on an NPC");
    Players_Is(GetPlayerTime(npc, hour, minute), true, "players: GetPlayerTime is true for an NPC");
    Players_Check(hour == 12 && minute == 30, "players: GetPlayerTime reads SetPlayerTime back");

    Players_Is(TogglePlayerClock(npc, true), true, "players: TogglePlayerClock works on an NPC");
    Players_Is(PlayerHasClockEnabled(npc), true, "players: PlayerHasClockEnabled reads it back");
    TogglePlayerClock(npc, false);
    Players_Is(PlayerHasClockEnabled(npc), false, "players: the clock can be turned off");

    Players_Is(SetPlayerShopName(npc, "FDPIZA"), true, "players: SetPlayerShopName works on an NPC");
    Players_Is(PlayAudioStreamForPlayer(npc, "http://example.com/a.mp3", 1.0, 2.0, 3.0, 50.0, true), true, "players: PlayAudioStreamForPlayer works on an NPC");
    Players_Is(StopAudioStreamForPlayer(npc), true, "players: StopAudioStreamForPlayer works on an NPC");
    Players_Is(CreateExplosionForPlayer(npc, 100.0, 200.0, 10.0, 12, 5.0), true, "players: CreateExplosionForPlayer works on an NPC");
    Players_Is(PlayerPlaySound(npc, 1057), true, "players: PlayerPlaySound works on an NPC");
    Players_Is(EnableStuntBonusForPlayer(npc, false), true, "players: EnableStuntBonusForPlayer works on an NPC");
    Players_Is(PlayCrimeReportForPlayer(npc, npc, 16), true, "players: PlayCrimeReportForPlayer works on an NPC");
    Players_Is(PlayCrimeReportForPlayer(npc, INVALID_PLAYER_ID, 16), false, "players: PlayCrimeReportForPlayer fails for a suspect who doesn't exist");
    Players_Is(DisableRemoteVehicleCollisions(npc, true), true, "players: DisableRemoteVehicleCollisions works on an NPC");
    DisableRemoteVehicleCollisions(npc, false);

    new Float:max_x, Float:min_x, Float:max_y, Float:min_y;
    Players_Is(SetPlayerWorldBounds(npc, 150.0, 50.0, 250.0, 150.0), true, "players: SetPlayerWorldBounds works on an NPC");
    Players_Is(GetPlayerWorldBounds(npc, max_x, min_x, max_y, min_y), true, "players: GetPlayerWorldBounds is true for an NPC");
    Players_Check(max_x == 150.0 && min_x == 50.0 && max_y == 250.0 && min_y == 150.0, "players: GetPlayerWorldBounds reads SetPlayerWorldBounds back");
    Players_Is(ClearPlayerWorldBounds(npc), true, "players: ClearPlayerWorldBounds works on an NPC");
    GetPlayerWorldBounds(npc, max_x, min_x, max_y, min_y);
    // docs: the defaults are 20000.0, -20000.0, 20000.0, -20000.0.
    Players_Check(max_x == 20000.0 && min_x == -20000.0 && max_y == 20000.0 && min_y == -20000.0, "players: ClearPlayerWorldBounds puts back the +-20000 defaults");

    Players_Is(GetPlayerBuildingsRemoved(npc), 0, "players: no buildings removed to begin with");
    Players_Is(RemoveBuildingForPlayer(npc, 615, 100.0, 200.0, 10.0, 5.0), true, "players: RemoveBuildingForPlayer works on an NPC");
    Players_Is(GetPlayerBuildingsRemoved(npc), 1, "players: GetPlayerBuildingsRemoved counts it");
    Players_Is(RemoveBuildingForPlayer(npc, -1, 100.0, 200.0, 10.0, 5.0), true, "players: RemoveBuildingForPlayer takes model -1 (all models)");
    Players_Is(GetPlayerBuildingsRemoved(npc), 2, "players: ...and counts that too");

    Players_Is(SetPlayerMapIcon(npc, 50, 100.0, 200.0, 10.0, 5, 0, MAPICON_GLOBAL), true, "players: SetPlayerMapIcon works on an NPC");
    Players_Is(RemovePlayerMapIcon(npc, 50), true, "players: RemovePlayerMapIcon removes it");
    // docs: icon IDs are 0 to 99, and false only means the player isn't
    // connected. open.mp 1.6.7 returns true for icons 100 and -1 too.
    Players_Is(SetPlayerMapIcon(npc, 100, 100.0, 200.0, 10.0, 5, 0), true, "players: SetPlayerMapIcon is true for icon 100");
    Players_Is(SetPlayerMapIcon(npc, -1, 100.0, 200.0, 10.0, 5, 0), true, "players: SetPlayerMapIcon is true for icon -1");
    Players_Is(RemovePlayerMapIcon(npc, 100), true, "players: RemovePlayerMapIcon is true for icon 100");
}

// ==============================================================================================================================================================
// Messages and players
// ==============================================================================================================================================================
static stock Players_TestClient(const npc, const other)
{
    Players_Is(SendClientMessage(npc, -1, "Hello %s, %d", "NPC", 5), true, "players: SendClientMessage works on an NPC (with format arguments)");
    new long_text[200];
    for (new i; i < sizeof(long_text) - 1; i++) long_text[i] = 'a';
    // docs: success is reported for a message over 144 characters (it isn't sent).
    Players_Is(SendClientMessage(npc, -1, long_text), true, "players: SendClientMessage is true for 199 characters (docs)");

    // open.mp keeps no game text for an NPC: HasGameText and GetGameText
    // never see what GameTextForPlayer showed it (it has no client).
    new text[64] = "unchanged", time, remaining;
    Players_Is(HasGameText(npc, 3), false, "players: no game text to begin with");
    Players_Is(GameTextForPlayer(npc, "Hello", 5000, 3), true, "players: GameTextForPlayer works on an NPC");
    Players_Is(GameTextForPlayer(npc, "Number %d", 2000, 4, 42), true, "players: GameTextForPlayer takes format arguments");
    Players_Is(HasGameText(npc, 3), false, "players: HasGameText doesn't see game text on an NPC");
    Players_Is(GetGameText(npc, 3, text, sizeof(text), time, remaining), false, "players: GetGameText fails for an NPC's game text");
    Players_Is(HideGameTextForPlayer(npc, 3), true, "players: HideGameTextForPlayer works on an NPC");
    // docs: false if the string is null.
    Players_Is(GameTextForPlayer(npc, "", 1000, 3), false, "players: GameTextForPlayer fails for an empty string (docs)");
    Players_Is(HasGameText(npc, 99), false, "players: HasGameText is false for style 99");
    Players_Is(GetGameText(npc, 99, text, sizeof(text), time, remaining), false, "players: GetGameText fails for style 99 (docs)");

    Players_Is(SendDeathMessageToPlayer(npc, other, npc, 24), true, "players: SendDeathMessageToPlayer works on an NPC");
    Players_Is(SendPlayerMessageToPlayer(npc, other, "hi"), true, "players: SendPlayerMessageToPlayer works on an NPC");
    Players_Is(SendPlayerMessageToPlayer(npc, INVALID_PLAYER_ID, "hi"), false, "players: SendPlayerMessageToPlayer fails for a sender who doesn't exist");

    // docs: 255 (NO_TEAM) is the default; 0 is a valid team.
    Players_Is(GetPlayerTeam(npc), NO_TEAM, "players: the default team is NO_TEAM");
    Players_Is(SetPlayerTeam(npc, 0), true, "players: SetPlayerTeam works on an NPC");
    Players_Is(GetPlayerTeam(npc), 0, "players: team 0 is a valid team");
    SetPlayerTeam(npc, 5);
    Players_Is(GetPlayerTeam(npc), 5, "players: GetPlayerTeam reads SetPlayerTeam back");
    SetPlayerTeam(npc, NO_TEAM);

    Players_Is(SetPlayerScore(npc, 1234), true, "players: SetPlayerScore works on an NPC");
    Players_Is(GetPlayerScore(npc), 1234, "players: GetPlayerScore reads it back");
    SetPlayerScore(npc, cellmin);
    Players_Is(GetPlayerScore(npc), cellmin, "players: the score is a full 32-bit number");
    SetPlayerScore(npc, 0);

    // docs: GetPlayerColor is 0 until SetPlayerColor is used; open.mp 1.6.7
    // gives the default colour (GetDefaultPlayerColour) instead.
    Players_Is(GetPlayerColor(npc), GetDefaultPlayerColour(npc), "players: GetPlayerColor is the default colour before SetPlayerColor (docs say 0)");
    if (GetPlayerColor(npc) != 0)
    {
        printf("[TEST] note: GetPlayerColor before SetPlayerColor is 0x%08x (docs: 0)", GetPlayerColor(npc));
    }
    Players_Check(GetDefaultPlayerColour(npc) != 0, "players: GetDefaultPlayerColour gives a colour");
    Players_Check(GetDefaultPlayerColour(5) == GetDefaultPlayerColour(5) && GetDefaultPlayerColour(5) != 0, "players: GetDefaultPlayerColour works for an ID nobody has (docs)");
    Players_Is(SetPlayerColor(npc, 0x11223344), true, "players: SetPlayerColor works on an NPC");
    Players_Is(GetPlayerColor(npc), 0x11223344, "players: GetPlayerColor reads it back");

    new name[MAX_PLAYER_NAME + 1];
    Players_Is(GetPlayerName(npc, name), strlen("PgPlayerA"), "players: GetPlayerName returns the name's length");
    Players_Is(strcmp(name, "PgPlayerA"), 0, "players: GetPlayerName gives the NPC's name");
    Players_Is(SetPlayerName(npc, "PgRenamed_1"), 1, "players: SetPlayerName works on an NPC");
    GetPlayerName(npc, name);
    Players_Is(strcmp(name, "PgRenamed_1"), 0, "players: GetPlayerName reads the new name");
    Players_Is(SetPlayerName(npc, "PgPlayerB"), 0, "players: SetPlayerName is 0 for a name in use");
    // docs: changing only the case of the name doesn't work; open.mp 1.6.7 does it.
    Players_Is(SetPlayerName(npc, "PGRENAMED_1"), 1, "players: SetPlayerName changes only the case (docs say it doesn't work)");
    GetPlayerName(npc, name);
    Players_Is(strcmp(name, "PGRENAMED_1"), 0, "players: ...and GetPlayerName reads the new case");
    print("[TEST] note: SetPlayerName changes only the case of a name (docs: doesn't work)");
    Players_Is(SetPlayerName(npc, "ab"), -1, "players: SetPlayerName is -1 for 2 characters");
    Players_Is(SetPlayerName(npc, "has space"), -1, "players: SetPlayerName is -1 for invalid characters");
    Players_Is(SetPlayerName(npc, "abcdefghijklmnopqrstuvwxy"), -1, "players: SetPlayerName is -1 for 25 characters");
    Players_Is(SetPlayerName(npc, "abcdefghijklmnopqrstuvwx"), 1, "players: SetPlayerName takes 24 characters (MAX_PLAYER_NAME)");
    // It returns the name's length, even when the buffer is shorter.
    Players_Is(GetPlayerName(npc, name, 5), 24, "players: GetPlayerName returns the name's length");
    Players_Is(strcmp(name, "abcd"), 0, "players: GetPlayerName cuts the name to the buffer size");
    SetPlayerName(npc, "PgPlayerA");

    // NPCs have no client, so nothing streams in for them; open.mp counts a
    // player as streamed in for themselves.
    Players_Is(IsPlayerStreamedIn(other, npc), false, "players: an NPC isn't streamed in for another NPC");
    Players_Is(IsPlayerStreamedIn(npc, npc), true, "players: a player is streamed in for themselves");
    Players_Is(SetPlayerChatBubble(npc, "Hello", 0xFFFFFFFF, 20.0, 5000), true, "players: SetPlayerChatBubble works on an NPC");
    Players_Is(ShowPlayerNameTagForPlayer(npc, other, false), true, "players: ShowPlayerNameTagForPlayer works on an NPC");
    Players_Is(ShowPlayerNameTagForPlayer(npc, INVALID_PLAYER_ID, false), false, "players: ShowPlayerNameTagForPlayer fails for a target who doesn't exist");

    Players_Is(IsPlayerControllable(npc), true, "players: a player starts controllable");
    Players_Is(TogglePlayerControllable(npc, false), true, "players: TogglePlayerControllable works on an NPC");
    Players_Is(IsPlayerControllable(npc), false, "players: IsPlayerControllable reads it back");
    TogglePlayerControllable(npc, true);
    Players_Is(IsPlayerControllable(npc), true, "players: TogglePlayerControllable undoes it");

    Players_Is(SetPlayerMarkerForPlayer(npc, other, 0x00FF00FF), true, "players: SetPlayerMarkerForPlayer works on an NPC");
    Players_Is(GetPlayerMarkerForPlayer(npc, other), 0x00FF00FF, "players: GetPlayerMarkerForPlayer reads it back");
    Players_Is(SetPlayerMarkerForPlayer(npc, INVALID_PLAYER_ID, 0x00FF00FF), false, "players: SetPlayerMarkerForPlayer fails for a target who doesn't exist");

    Players_Is(StartRecordingPlayerData(npc, PLAYER_RECORDING_TYPE_ONFOOT, "playground_test"), true, "players: StartRecordingPlayerData works on an NPC");
    Players_Is(StopRecordingPlayerData(npc), true, "players: StopRecordingPlayerData works on an NPC");

    Players_Is(GetPlayerGhostMode(npc), false, "players: ghost mode starts off");
    Players_Is(TogglePlayerGhostMode(npc, true), true, "players: TogglePlayerGhostMode works on an NPC");
    Players_Is(GetPlayerGhostMode(npc), true, "players: GetPlayerGhostMode reads it back");
    TogglePlayerGhostMode(npc, false);

    Players_Is(AllowPlayerTeleport(npc, true), true, "players: AllowPlayerTeleport works on an NPC");
    Players_Is(IsPlayerTeleportAllowed(npc), true, "players: IsPlayerTeleportAllowed reads it back");
    AllowPlayerTeleport(npc, false);
    Players_Is(IsPlayerTeleportAllowed(npc), false, "players: teleport can be disallowed again");

    Players_Is(ArePlayerWeaponsAllowed(npc), true, "players: weapons start allowed");
    Players_Is(AllowPlayerWeapons(npc, false), true, "players: AllowPlayerWeapons works on an NPC");
    Players_Is(ArePlayerWeaponsAllowed(npc), false, "players: ArePlayerWeaponsAllowed reads it back");
    AllowPlayerWeapons(npc, true);

    new players[MAX_PLAYERS], bool:found_npc, bool:found_other;
    new const count = GetPlayers(players);
    for (new i; i < count; i++)
    {
        if (players[i] == npc) found_npc = true;
        if (players[i] == other) found_other = true;
    }
    Players_Check(count >= 2 && found_npc && found_other, "players: GetPlayers lists both NPCs");
    // docs: returns the number of players stored in the array. open.mp 1.6.7
    // stores only what fits, but then returns one more than it stored.
    new small[3] = { -5, -5, -5 };
    Players_Is(GetPlayers(small, 1), 2, "players: GetPlayers(array, 1) returns 2 with more players than that (docs: the number stored, 1)");
    Players_Check(small[0] != -5 && small[1] == -5, "players: GetPlayers stores no more than the size it's given");
    Players_Is(GetPlayers(small, 2), 3, "players: GetPlayers(array, 2) returns 3");
    Players_Check(small[2] == -5, "players: GetPlayers(array, 2) stores 2");
    new all[MAX_PLAYERS];
    Players_Is(GetPlayers(all, count + 1), count, "players: GetPlayers returns the player count when the array is big enough");
    printf("[TEST] note: GetPlayers(array, 1) returned %d with %d players (docs: the number stored, 1)", GetPlayers(small, 1), count);
}

// ==============================================================================================================================================================
// Money, weapons, vehicles
// ==============================================================================================================================================================
static stock Players_TestEquipment(const npc)
{
    Players_Is(ResetPlayerMoney(npc), true, "players: ResetPlayerMoney works on an NPC");
    Players_Is(GetPlayerMoney(npc), 0, "players: ResetPlayerMoney sets it to 0");
    Players_Is(GivePlayerMoney(npc, 500), true, "players: GivePlayerMoney works on an NPC");
    Players_Is(GetPlayerMoney(npc), 500, "players: GetPlayerMoney reads it back");
    GivePlayerMoney(npc, -800);
    Players_Is(GetPlayerMoney(npc), -300, "players: GivePlayerMoney takes negative amounts");
    ResetPlayerMoney(npc);

    // Weapons are client-reported too: on an NPC the weapon slots stay empty
    // and GetPlayerWeapon is the NPC's own weapon (Players_TestSynced).
    new WEAPON:weapon, ammo;
    Players_Is(ResetPlayerWeapons(npc), true, "players: ResetPlayerWeapons works on an NPC");
    Players_Is(GivePlayerWeapon(npc, WEAPON_DEAGLE, 50), true, "players: GivePlayerWeapon works on an NPC");
    Players_Is(GetPlayerWeapon(npc), WEAPON_FIST, "players: GetPlayerWeapon keeps the NPC's own weapon (fists)");
    Players_Is(GetPlayerAmmo(npc), 0, "players: GetPlayerAmmo is 0 for an unarmed NPC");
    Players_Is(GetPlayerWeaponData(npc, WEAPON_SLOT_PISTOL, weapon, ammo), true, "players: GetPlayerWeaponData works on an NPC");
    Players_Check(weapon == WEAPON_FIST && ammo == 0, "players: an NPC's weapon slots stay empty (nothing syncs them)");
    Players_Is(SetPlayerAmmo(npc, WEAPON_DEAGLE, 20), true, "players: SetPlayerAmmo works on an NPC");
    Players_Is(GivePlayerWeapon(npc, WEAPON_M4, 100), true, "players: GivePlayerWeapon gives a second weapon");
    Players_Is(SetPlayerArmedWeapon(npc, WEAPON_DEAGLE), true, "players: SetPlayerArmedWeapon works on an NPC");
    // docs: success even when the player doesn't have the weapon (nothing happens).
    Players_Is(SetPlayerArmedWeapon(npc, WEAPON_MP5), true, "players: SetPlayerArmedWeapon is true for a weapon the player doesn't have (docs)");
    Players_Is(RemovePlayerWeapon(npc, WEAPON_M4), true, "players: RemovePlayerWeapon works on an NPC");
    // docs: valid slots are 0-12; SetPlayerAmmo reports success for an invalid slot.
    Players_Is(GetPlayerWeaponData(npc, WEAPON_SLOT:13, weapon, ammo), false, "players: GetPlayerWeaponData fails for slot 13");
    Players_Is(GetPlayerWeaponData(npc, WEAPON_SLOT:-1, weapon, ammo), false, "players: GetPlayerWeaponData fails for slot -1");
    Players_Is(SetPlayerAmmo(npc, WEAPON:100, 10), true, "players: SetPlayerAmmo is true for an invalid weapon (docs)");
    new const WEAPONSTATE:weapon_state = GetPlayerWeaponState(npc);
    Players_Check(UNKNOWN_WEAPONSTATE <= weapon_state <= WEAPONSTATE_RELOADING, "players: GetPlayerWeaponState is a weapon state");
    Players_Is(ResetPlayerWeapons(npc), true, "players: ResetPlayerWeapons clears them");
    GetPlayerWeaponData(npc, WEAPON_SLOT_PISTOL, weapon, ammo);
    Players_Check(weapon == WEAPON_FIST && ammo == 0, "players: ResetPlayerWeapons empties slot 2");

    // Vehicles: a car next to the NPC.
    new Float:x, Float:y, Float:z;
    GetPlayerPos(npc, x, y, z);
    new const vehicleid = CreateVehicle(411, x + 3.0, y, z, 0.0, -1, -1, -1);
    Players_Check(IsValidVehicle(vehicleid), "players: test car created");
    Players_Is(GetPlayerVehicleID(npc), 0, "players: GetPlayerVehicleID is 0 on foot");
    Players_Is(GetPlayerVehicleSeat(npc), -1, "players: GetPlayerVehicleSeat is -1 on foot");
    Players_Is(IsPlayerInAnyVehicle(npc), false, "players: IsPlayerInAnyVehicle is false on foot");
    Players_Is(PutPlayerInVehicle(npc, vehicleid, 0), true, "players: PutPlayerInVehicle works on an NPC");
    Players_Is(GetPlayerVehicleID(npc), vehicleid, "players: GetPlayerVehicleID is the car");
    Players_Is(GetPlayerVehicleSeat(npc), 0, "players: GetPlayerVehicleSeat is 0 (driver)");
    Players_Is(IsPlayerInVehicle(npc, vehicleid), true, "players: IsPlayerInVehicle is true for the car");
    Players_Is(IsPlayerInVehicle(npc, vehicleid + 1), false, "players: IsPlayerInVehicle is false for another vehicle");
    Players_Is(IsPlayerInAnyVehicle(npc), true, "players: IsPlayerInAnyVehicle is true in the car");
    Players_Is(RemovePlayerFromVehicle(npc, true), true, "players: RemovePlayerFromVehicle works on an NPC");
    Players_Is(PutPlayerInVehicle(npc, INVALID_VEHICLE_ID, 0), false, "players: PutPlayerInVehicle fails for a vehicle that doesn't exist");
    SetPlayerPos(npc, x, y, z);
    DestroyVehicle(vehicleid);

    Players_Is(GetPlayerSurfingVehicleID(npc), INVALID_VEHICLE_ID, "players: GetPlayerSurfingVehicleID is INVALID_VEHICLE_ID when not surfing");
    Players_Is(GetPlayerSurfingObjectID(npc), INVALID_OBJECT_ID, "players: GetPlayerSurfingObjectID is INVALID_OBJECT_ID when not surfing");
    Players_Is(GetPlayerSurfingOffsets(npc, x, y, z), true, "players: GetPlayerSurfingOffsets works on an NPC");
    // Not surfing, open.mp 1.6.7 gives the player's position as the offsets
    // (NPC_GetSurfingOffsets says 0, 0, 0; the docs don't say).
    new Float:px, Float:py, Float:pz;
    GetPlayerPos(npc, px, py, pz);
    Players_Check(x == px && y == py && z == pz, "players: GetPlayerSurfingOffsets is the player's position when not surfing");
    if (x != 0.0 || y != 0.0 || z != 0.0)
    {
        printf("[TEST] note: GetPlayerSurfingOffsets when not surfing is the position (%.1f, %.1f, %.1f), not 0, 0, 0", x, y, z);
    }
}

// ==============================================================================================================================================================
// Camera and spectating
// ==============================================================================================================================================================
static stock Players_TestCamera(const npc, const other)
{
    new Float:x, Float:y, Float:z;
    Players_Is(SetPlayerCameraPos(npc, 100.0, 200.0, 30.0), true, "players: SetPlayerCameraPos works on an NPC");
    Players_Is(SetPlayerCameraLookAt(npc, 100.0, 200.0, 10.0, CAMERA_MOVE), true, "players: SetPlayerCameraLookAt works on an NPC");
    Players_Is(GetPlayerCameraPos(npc, x, y, z), true, "players: GetPlayerCameraPos works on an NPC");
    Players_Is(GetPlayerCameraFrontVector(npc, x, y, z), true, "players: GetPlayerCameraFrontVector works on an NPC");
    Players_Is(InterpolateCameraPos(npc, 0.0, 0.0, 30.0, 10.0, 10.0, 30.0, 1000, CAMERA_MOVE), true, "players: InterpolateCameraPos works on an NPC");
    Players_Is(InterpolateCameraLookAt(npc, 0.0, 0.0, 0.0, 10.0, 10.0, 0.0, 1000, CAMERA_MOVE), true, "players: InterpolateCameraLookAt works on an NPC");
    Players_Is(SetCameraBehindPlayer(npc), true, "players: SetCameraBehindPlayer works on an NPC");

    new const objectid = CreateObject(1220, 100.0, 200.0, 10.0, 0.0, 0.0, 0.0);
    Players_Is(AttachCameraToObject(npc, objectid), true, "players: AttachCameraToObject works on an NPC");
    Players_Is(AttachCameraToObject(npc, INVALID_OBJECT_ID), false, "players: AttachCameraToObject fails for an object that doesn't exist");
    DestroyObject(objectid);
    new const player_object = CreatePlayerObject(npc, 1220, 100.0, 200.0, 10.0, 0.0, 0.0, 0.0);
    Players_Is(AttachCameraToPlayerObject(npc, player_object), true, "players: AttachCameraToPlayerObject works on an NPC");
    Players_Is(AttachCameraToPlayerObject(npc, INVALID_OBJECT_ID), false, "players: AttachCameraToPlayerObject fails for an object that doesn't exist");
    DestroyPlayerObject(npc, player_object);
    SetCameraBehindPlayer(npc);


    Players_Is(IsPlayerCameraTargetEnabled(npc), false, "players: camera targets start disabled");
    Players_Is(EnablePlayerCameraTarget(npc, true), true, "players: EnablePlayerCameraTarget works on an NPC");
    Players_Is(IsPlayerCameraTargetEnabled(npc), true, "players: IsPlayerCameraTargetEnabled reads it back");
    Players_Is(GetPlayerCameraTargetPlayer(npc), INVALID_PLAYER_ID, "players: GetPlayerCameraTargetPlayer is INVALID_PLAYER_ID when looking at nobody");
    Players_Is(GetPlayerCameraTargetActor(npc), INVALID_ACTOR_ID, "players: GetPlayerCameraTargetActor is INVALID_ACTOR_ID when looking at no actor");
    Players_Is(GetPlayerCameraTargetObject(npc), INVALID_OBJECT_ID, "players: GetPlayerCameraTargetObject is INVALID_OBJECT_ID when looking at no object");
    Players_Is(GetPlayerCameraTargetVehicle(npc), INVALID_VEHICLE_ID, "players: GetPlayerCameraTargetVehicle is INVALID_VEHICLE_ID when looking at no vehicle");
    EnablePlayerCameraTarget(npc, false);
    Players_Is(GetPlayerTargetPlayer(npc), INVALID_PLAYER_ID, "players: GetPlayerTargetPlayer is INVALID_PLAYER_ID when aiming at nobody");
    Players_Is(GetPlayerTargetActor(npc), INVALID_ACTOR_ID, "players: GetPlayerTargetActor is INVALID_ACTOR_ID when aiming at no actor");

    Players_Is(IsPlayerWidescreenToggled(npc), false, "players: widescreen starts off");
    Players_Is(TogglePlayerWidescreen(npc, true), true, "players: TogglePlayerWidescreen works on an NPC");
    Players_Is(IsPlayerWidescreenToggled(npc), true, "players: IsPlayerWidescreenToggled reads it back");
    TogglePlayerWidescreen(npc, false);

    new Float:ox, Float:oy, Float:oz;
    Players_Is(GetPlayerLastShotVectors(npc, ox, oy, oz, x, y, z), true, "players: GetPlayerLastShotVectors works on an NPC");
    Players_Check(x == 0.0 && y == 0.0 && z == 0.0, "players: no hit position before the first shot");

    // Spectating: another NPC, then a vehicle, then back.
    Players_Is(GetPlayerSpectateType(npc), 0, "players: GetPlayerSpectateType is 0 (none) when not spectating");
    Players_Is(TogglePlayerSpectating(npc, true), true, "players: TogglePlayerSpectating works on an NPC");
    Players_Is(PlayerSpectatePlayer(npc, other, SPECTATE_MODE_NORMAL), true, "players: PlayerSpectatePlayer works on an NPC");
    Players_Is(GetPlayerSpectateType(npc), 2, "players: GetPlayerSpectateType is 2 (player)");
    Players_Is(GetPlayerSpectateID(npc), other, "players: GetPlayerSpectateID is the spectated player");
    Players_Is(PlayerSpectatePlayer(npc, INVALID_PLAYER_ID), false, "players: PlayerSpectatePlayer fails for a target who doesn't exist");
    GetPlayerPos(npc, x, y, z);
    new const vehicleid = CreateVehicle(411, x + 3.0, y, z, 0.0, -1, -1, -1);
    Players_Is(PlayerSpectateVehicle(npc, vehicleid, SPECTATE_MODE_SIDE), true, "players: PlayerSpectateVehicle works on an NPC");
    Players_Is(GetPlayerSpectateType(npc), 1, "players: GetPlayerSpectateType is 1 (vehicle)");
    Players_Is(GetPlayerSpectateID(npc), vehicleid, "players: GetPlayerSpectateID is the spectated vehicle");
    Players_Is(PlayerSpectateVehicle(npc, INVALID_VEHICLE_ID), false, "players: PlayerSpectateVehicle fails for a vehicle that doesn't exist");
    DestroyVehicle(vehicleid);
    Players_Is(TogglePlayerSpectating(npc, false), true, "players: TogglePlayerSpectating turns it off");
    Players_Is(GetPlayerSpectateType(npc), 0, "players: no spectate type after spectating");
}

// ==============================================================================================================================================================
// Classes and spawning
// ==============================================================================================================================================================
static stock Players_TestClassNatives(const npc)
{
    new team, skin, Float:x, Float:y, Float:z, Float:angle, WEAPON:w1, a1, WEAPON:w2, a2, WEAPON:w3, a3;
    Players_Is(SetSpawnInfo(npc, 3, 100, 1.0, 2.0, 3.0, 90.0, WEAPON_DEAGLE, 10, WEAPON_M4, 20, WEAPON_MP5, 30), true, "players: SetSpawnInfo works on an NPC");
    Players_Is(GetSpawnInfo(npc, team, skin, x, y, z, angle, w1, a1, w2, a2, w3, a3), true, "players: GetSpawnInfo works on an NPC");
    Players_Check(team == 3 && skin == 100 && x == 1.0 && y == 2.0 && z == 3.0 && angle == 90.0, "players: GetSpawnInfo reads back team, skin and position");
    Players_Check(w1 == WEAPON_DEAGLE && a1 == 10 && w2 == WEAPON_M4 && a2 == 20 && w3 == WEAPON_MP5 && a3 == 30, "players: GetSpawnInfo reads back the weapons");
    Players_Is(SpawnPlayer(npc), true, "players: SpawnPlayer works on an NPC");
    Players_Is(ForceClassSelection(npc), true, "players: ForceClassSelection works on an NPC");
    SetSpawnInfo(npc, NO_TEAM, 0, 1000.0, -1000.0, 20.0, 0.0);
    SetPlayerTeam(npc, NO_TEAM);

    // The class list belongs to player/spawns: read it, edit one class, put it back.
    new const count = GetAvailableClasses();
    Players_Check(count > 0 && count <= PLAYERS_MAX_CLASSES, "players: GetAvailableClasses counts the classes");
    Players_Is(GetPlayerClass(0, team, skin, x, y, z, angle, w1, a1, w2, a2, w3, a3), true, "players: GetPlayerClass reads class 0");
    Players_Is(GetPlayerClass(count, team, skin), false, "players: GetPlayerClass fails after the last class");
    Players_Is(GetPlayerClass(-1, team, skin), false, "players: GetPlayerClass fails for class -1");

    Players_Is(EditPlayerClass(0, 7, 120, 5.0, 6.0, 7.0, 45.0, WEAPON_COLT45, 15), true, "players: EditPlayerClass works on class 0");
    new team2, skin2, Float:x2, Float:y2, Float:z2, Float:angle2, WEAPON:v1, b1, WEAPON:v2, b2, WEAPON:v3, b3;
    GetPlayerClass(0, team2, skin2, x2, y2, z2, angle2, v1, b1, v2, b2, v3, b3);
    Players_Check(team2 == 7 && skin2 == 120 && x2 == 5.0 && y2 == 6.0 && z2 == 7.0 && angle2 == 45.0 && v1 == WEAPON_COLT45 && b1 == 15 && v2 == WEAPON_FIST && b2 == 0, "players: GetPlayerClass reads EditPlayerClass back");
    Players_Is(EditPlayerClass(count, 0, 0, 0.0, 0.0, 0.0, 0.0), false, "players: EditPlayerClass fails after the last class");
    Players_Is(EditPlayerClass(-1, 0, 0, 0.0, 0.0, 0.0, 0.0), false, "players: EditPlayerClass fails for class -1");
    Players_Is(GetAvailableClasses(), count, "players: EditPlayerClass doesn't add classes");
    EditPlayerClass(0, team, skin, x, y, z, angle, w1, a1, w2, a2, w3, a3);
    Players_Check(Players_TestClassesUnchanged(), "players: class 0 is back the way it was");

    // The /editclass API: edit, then put every class back.
    Players_Check(Players_EditClassSkin(0, 101), "players: Players_EditClassSkin edits class 0");
    Players_Check(Players_AreClassesEdited(), "players: ...and remembers a class was edited");
    GetPlayerClass(0, team2, skin2);
    Players_Is(skin2, 101, "players: class 0 has the new skin");
    Players_Check(!Players_EditClassSkin(count, 101) && !Players_EditClassSkin(-1, 101) && !Players_EditClassSkin(0, 312) && !Players_EditClassSkin(0, -1), "players: Players_EditClassSkin refuses bad classes and skins");
    Players_RestoreClasses();
    Players_Check(Players_TestClassesUnchanged() && !Players_AreClassesEdited(), "players: Players_RestoreClasses puts every class back");
}

// ==============================================================================================================================================================
// Dialogs (the omp_dialog natives directly, not tdialogs)
// ==============================================================================================================================================================
static stock Players_TestDialogs(const npc)
{
    new DIALOG_STYLE:style, title[32], body[64], button1[16], button2[16];
    Players_Is(GetPlayerDialogID(npc), INVALID_DIALOG_ID, "players: no dialog to begin with");
    Players_Is(GetPlayerDialogData(npc, style, title, sizeof(title), body, sizeof(body), button1, sizeof(button1), button2, sizeof(button2)), false, "players: GetPlayerDialogData fails without a dialog");
    Players_Is(HidePlayerDialog(npc), false, "players: HidePlayerDialog fails without a dialog");

    // The format arguments go into the body (not the title).
    Players_Is(ShowPlayerDialog(npc, PLAYERS_DIALOG_ID, DIALOG_STYLE_LIST, "Title %d", "a%d\nb", "OK", "Cancel", 7), true, "players: ShowPlayerDialog works on an NPC");
    Players_Is(GetPlayerDialogID(npc), PLAYERS_DIALOG_ID, "players: GetPlayerDialogID is the shown dialog");
    Players_Is(GetPlayerDialogData(npc, style, title, sizeof(title), body, sizeof(body), button1, sizeof(button1), button2, sizeof(button2)), true, "players: GetPlayerDialogData works with a dialog open");
    Players_Is(style, DIALOG_STYLE_LIST, "players: GetPlayerDialogData gives the style");
    Players_Is(strcmp(title, "Title %d"), 0, "players: GetPlayerDialogData gives the title, unformatted");
    Players_Is(strcmp(body, "a7\nb"), 0, "players: GetPlayerDialogData gives the formatted body");
    Players_Check(!strcmp(button1, "OK") && !strcmp(button2, "Cancel"), "players: GetPlayerDialogData gives the buttons");
    Players_Is(HidePlayerDialog(npc), true, "players: HidePlayerDialog works with a dialog open");
    Players_Is(GetPlayerDialogID(npc), INVALID_DIALOG_ID, "players: no dialog after HidePlayerDialog");

    // docs: dialog ID -1 closes the dialog. It still does, but open.mp 1.6.7
    // also logs "Invalid dialog ID -1 used. Use `HidePlayerDialog()`."
    ShowPlayerDialog(npc, PLAYERS_DIALOG_ID, DIALOG_STYLE_MSGBOX, "t", "b", "OK", "");
    Players_Is(ShowPlayerDialog(npc, -1, DIALOG_STYLE_MSGBOX, "", "", "", ""), true, "players: ShowPlayerDialog takes dialog ID -1");
    Players_Is(GetPlayerDialogID(npc), INVALID_DIALOG_ID, "players: dialog ID -1 closes the dialog (docs)");
}

// ==============================================================================================================================================================
// The module's own API and cleanup
// ==============================================================================================================================================================
static stock Players_TestModule(const npc)
{
    static const bad_ids[] = { -1, MAX_PLAYERS, INVALID_PLAYER_ID, cellmin, cellmax };
    for (new i; i < sizeof(bad_ids); i++)
    {
        Players_Check(!Players_SetMapIcon(bad_ids[i], 0, 0.0, 0.0, 0.0, 5, 0) && !Players_RemoveMapIcon(bad_ids[i], 0) && !Players_HasMapIcon(bad_ids[i], 0), "players: map icon API refuses bad player IDs");
        Players_Check(Players_GetMapIconCount(bad_ids[i]) == 0 && !Players_IsRecording(bad_ids[i]) && !Players_StartRecording(bad_ids[i], PLAYER_RECORDING_TYPE_ONFOOT), "players: API refuses bad player IDs");
        Players_Check(Players_Rename(bad_ids[i], "x") == 0 && !Players_RestoreName(bad_ids[i]) && Players_ResetPlayer(bad_ids[i]) == 0 && Players_ForgetPlayer(bad_ids[i]) == 0, "players: rename/reset API refuses bad player IDs");
    }
    Players_Check(!Players_SetMapIcon(npc, PLAYERS_MAX_MAP_ICONS, 0.0, 0.0, 0.0, 5, 0) && !Players_SetMapIcon(npc, -1, 0.0, 0.0, 0.0, 5, 0), "players: map icon slots are capped");

    // What /playerreset and /cleanup undo.
    Players_Check(Players_SetMapIcon(npc, 0, 1.0, 2.0, 3.0, 5, 0) && Players_SetMapIcon(npc, 3, 1.0, 2.0, 3.0, 5, 0), "players: Players_SetMapIcon sets icons");
    Players_Is(Players_GetMapIconCount(npc), 2, "players: two map icons tracked");
    Players_Check(Players_StartRecording(npc, PLAYER_RECORDING_TYPE_ONFOOT) && Players_IsRecording(npc), "players: Players_StartRecording records");
    Players_Check(!Players_StartRecording(npc, PLAYER_RECORDING_TYPE_ONFOOT), "players: can't start a second recording");
    Players_Is(Players_Rename(npc, "PgCleanupName"), 1, "players: Players_Rename renames");
    Players_Check(Players_HasOriginalName(npc), "players: ...and remembers the old name");
    SetPlayerWorldBounds(npc, 10.0, -10.0, 10.0, -10.0);
    TogglePlayerControllable(npc, false);
    TogglePlayerWidescreen(npc, true);
    SetPlayerDrunkLevel(npc, 5000);
    SetPlayerGravity(npc, 0.05);
    ShowPlayerDialog(npc, PLAYERS_DIALOG_ID, DIALOG_STYLE_MSGBOX, "t", "b", "OK", "");
    pawn_call_public("OnPlaygroundCleanup", "d", npc);
    Players_Is(Players_GetMapIconCount(npc), 0, "players: /cleanup removes the map icons");
    Players_Check(!Players_IsRecording(npc), "players: /cleanup stops the recording");
    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(npc, name);
    // The rename remembered the gamemode's GetPlayerName, which the test build fakes.
    Players_Check(strcmp(name, "PgCleanupName") != 0 && !Players_HasOriginalName(npc), "players: /cleanup gives the name back");
    SetPlayerName(npc, "PgPlayerA");
    new Float:max_x, Float:min_x, Float:max_y, Float:min_y;
    GetPlayerWorldBounds(npc, max_x, min_x, max_y, min_y);
    Players_Check(max_x == 20000.0 && min_x == -20000.0, "players: /cleanup clears the world bounds");
    Players_Check(IsPlayerControllable(npc) && !IsPlayerWidescreenToggled(npc), "players: /cleanup unfreezes and turns widescreen off");
    Players_Is(GetPlayerDrunkLevel(npc), 0, "players: /cleanup sobers up");
    Players_Near(GetPlayerGravity(npc), GetGravity(), "players: /cleanup puts the server's gravity back", 0.0001);
    Players_Is(GetPlayerDialogID(npc), INVALID_DIALOG_ID, "players: /cleanup hides the /mydialog dialog");

    // Leaving stops a recording and forgets everything.
    Players_SetMapIcon(npc, 1, 1.0, 2.0, 3.0, 5, 0);
    Players_StartRecording(npc, PLAYER_RECORDING_TYPE_ONFOOT);
    pawn_call_public("OnPlayerDisconnect", "dd", npc, 1);
    Players_Check(!Players_IsRecording(npc) && Players_GetMapIconCount(npc) == 0, "players: leaving stops the recording and forgets the icons");
    RemovePlayerMapIcon(npc, 1);
}

// ==============================================================================================================================================================
// Commands on a real NPC (the natives do something there)
// ==============================================================================================================================================================
static stock Players_TestCommandsOn(const npc)
{
    Test_Command("mywanted", "5", npc);
    Players_Is(GetPlayerWantedLevel(npc), 5, "players: /mywanted sets the wanted level");
    Test_Command("mywanted", "7", npc);
    Test_Command("mywanted", "abc", npc);
    Players_Is(GetPlayerWantedLevel(npc), 5, "players: /mywanted refuses bad values");
    Test_Command("mywanted", "0", npc);

    Test_Command("myskin", "120", npc);
    Players_Is(GetPlayerSkin(npc), 120, "players: /myskin sets the skin");
    Test_Command("myskin", "312", npc);
    Players_Is(GetPlayerSkin(npc), 120, "players: /myskin refuses skin 312");

    Test_Command("myworld", "12", npc);
    Players_Is(GetPlayerVirtualWorld(npc), 12, "players: /myworld sets the virtual world");
    Test_Command("myworld", "-1", npc);
    Players_Is(GetPlayerVirtualWorld(npc), 12, "players: /myworld refuses -1");
    Test_Command("myworld", "0", npc);

    Test_Command("myteam", "9", npc);
    Players_Is(GetPlayerTeam(npc), 9, "players: /myteam sets the team");
    Test_Command("myteam", "256", npc);
    Players_Is(GetPlayerTeam(npc), 9, "players: /myteam refuses 256");
    Test_Command("myteam", "255", npc);

    Test_Command("myfightstyle", "8", npc);
    Players_Is(GetPlayerFightingStyle(npc), FIGHT_STYLE_NORMAL, "players: /myfightstyle refuses style 8");
    Test_Command("myfightstyle", "16", npc);
    Players_Is(GetPlayerFightingStyle(npc), FIGHT_STYLE_ELBOW, "players: /myfightstyle sets style 16");

    Test_Command("mygravity", "0.2", npc);
    Players_Near(GetPlayerGravity(npc), 0.008, "players: /mygravity refuses 0.2", 0.0001);
    Test_Command("mygravity", "0.05", npc);
    Players_Near(GetPlayerGravity(npc), 0.05, "players: /mygravity sets gravity", 0.0001);

    Test_Command("mytime", "7 45", npc);
    new hour, minute;
    GetPlayerTime(npc, hour, minute);
    Players_Check(hour == 7 && minute == 45, "players: /mytime sets the time");
    Test_Command("mytime", "24 0", npc);
    GetPlayerTime(npc, hour, minute);
    Players_Check(hour == 7 && minute == 45, "players: /mytime refuses hour 24");

    Test_Command("mymapicon", "4 5", npc);
    Players_Check(Players_HasMapIcon(npc, 4), "players: /mymapicon sets a tracked icon");
    Test_Command("mymapicon", "10 5", npc);
    Players_Check(!Players_HasMapIcon(npc, 10) && Players_GetMapIconCount(npc) == 1, "players: /mymapicon refuses slot 10");
    Test_Command("myremovemapicon", "4", npc);
    Players_Check(!Players_HasMapIcon(npc, 4), "players: /myremovemapicon removes it");

    Test_Command("mybounds", "50", npc);
    new Float:max_x, Float:min_x, Float:max_y, Float:min_y;
    GetPlayerWorldBounds(npc, max_x, min_x, max_y, min_y);
    Players_Near(max_x - min_x, 100.0, "players: /mybounds 50 makes a 100 m box");
    Test_Command("mybounds", "clear", npc);
    GetPlayerWorldBounds(npc, max_x, min_x, max_y, min_y);
    Players_Check(max_x == 20000.0, "players: /mybounds clear clears it");

    Test_Command("myrecord", "2", npc);
    Players_Check(Players_IsRecording(npc), "players: /myrecord 2 records");
    Test_Command("myrecord", "stop", npc);
    Players_Check(!Players_IsRecording(npc), "players: /myrecord stop stops");

    Test_Command("myname", "PgByCommand", npc);
    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(npc, name);
    Players_Is(strcmp(name, "PgByCommand"), 0, "players: /myname renames");
    Test_Command("playerreset", "", npc);
    Players_Check(!Players_HasOriginalName(npc), "players: /playerreset gives the name back");
    SetPlayerName(npc, "PgPlayerA");

    Test_Command("mydialog", "2", npc);
    Players_Is(GetPlayerDialogID(npc), PLAYERS_DIALOG_ID, "players: /mydialog shows its dialog");
    Test_Command("myhidedialog", "", npc);
    Players_Is(GetPlayerDialogID(npc), INVALID_DIALOG_ID, "players: /myhidedialog hides it");
    Test_Command("mydialog", "6", npc);
    Players_Is(GetPlayerDialogID(npc), INVALID_DIALOG_ID, "players: /mydialog refuses style 6");

    Test_Command("mymoney", "reset", npc);
    Test_Command("mymoney", "give 250", npc);
    Players_Is(GetPlayerMoney(npc), 250, "players: /mymoney give gives money");
    Test_Command("mymoney", "give abc", npc);
    Test_Command("mymoney", "take 5", npc);
    Players_Is(GetPlayerMoney(npc), 250, "players: /mymoney refuses bad input");
    Test_Command("mymoney", "reset", npc);
    Players_Is(GetPlayerMoney(npc), 0, "players: /mymoney reset resets it");

    // /editclass changes the real class list; reset puts it back.
    Test_Command("editclass", "0 150", npc);
    new team, skin;
    GetPlayerClass(0, team, skin);
    Players_Is(skin, 150, "players: /editclass changes a class's skin");
    Test_Command("editclass", "0 312", npc);
    GetPlayerClass(0, team, skin);
    Players_Is(skin, 150, "players: /editclass refuses skin 312");
    Test_Command("editclass", "reset", npc);
    Players_Check(Players_TestClassesUnchanged(), "players: /editclass reset puts the class back");

    // Help: every page exists, no page 0 or 7.
    Players_Check(PlayersHelp_GetPageCount() == 6, "players: /playerhelp has six pages");
    for (new page = 1; page <= PlayersHelp_GetPageCount(); page++)
    {
        Players_Check(PlayersHelp_Show(0, page), "players: every /playerhelp page shows");
    }
    Players_Check(!PlayersHelp_Show(0, 0) && !PlayersHelp_Show(0, 7), "players: /playerhelp refuses pages 0 and 7");
}

// ==============================================================================================================================================================
// Client-reported values, read from an NPC's own sync (waits about 200 ms)
// ==============================================================================================================================================================
forward Players_TestSynced();
public Players_TestSynced()
{
    // The NPCs above are destroyed a tick after NPC_Destroy: stay within 3 NPCs.
    wait_ms(50);
    new const npc = Players_TestCreateNpc("PgSyncedA");
    new const driver = Players_TestCreateNpc("PgSyncedB");
    Players_Check(npc != INVALID_PLAYER_ID && driver != INVALID_PLAYER_ID, "players: two NPCs for the synced tests");
    if (npc == INVALID_PLAYER_ID || driver == INVALID_PLAYER_ID)
    {
        if (npc != INVALID_PLAYER_ID) NPC_Destroy(npc);
        if (driver != INVALID_PLAYER_ID) NPC_Destroy(driver);
        Test_EndAsync();
        return 0;
    }
    wait_ms(50);
    Players_Is(GetPlayerState(npc), PLAYER_STATE_ONFOOT, "players: after its first sync an NPC is PLAYER_STATE_ONFOOT");

    NPC_SetHealth(npc, 33.0);
    NPC_SetArmour(npc, 44.0);
    NPC_SetFacingAngle(npc, 123.0);
    NPC_SetWeapon(npc, WEAPON_M4);
    NPC_SetAmmo(npc, 77);
    NPC_SetSpecialAction(npc, SPECIAL_ACTION_CUFFED);
    NPC_SetSkin(npc, 99);
    NPC_SetInterior(npc, 3);
    NPC_SetKeys(npc, 128, -128, _:KEY_FIRE);
    // The NPC's own sync overrides these.
    SetPlayerHealth(npc, 11.0);
    SetPlayerSpecialAction(npc, SPECIAL_ACTION_NONE);
    SetPlayerFacingAngle(npc, 10.0);

    new Float:x, Float:y, Float:z;
    GetPlayerPos(driver, x, y, z);
    new const vehicleid = CreateVehicle(411, x + 3.0, y, z, 0.0, -1, -1, -1);
    Players_Check(NPC_PutInVehicle(driver, vehicleid, 0), "players: NPC put in the test car");
    wait_ms(100);

    new Float:value;
    GetPlayerHealth(npc, value);
    Players_Near(value, 33.0, "players: GetPlayerHealth reads the NPC's health");
    GetPlayerArmour(npc, value);
    Players_Near(value, 44.0, "players: GetPlayerArmour reads the NPC's armour");
    GetPlayerFacingAngle(npc, value);
    Players_Near(value, 123.0, "players: GetPlayerFacingAngle reads the NPC's angle");
    Players_Is(GetPlayerWeapon(npc), WEAPON_M4, "players: GetPlayerWeapon reads the NPC's weapon");
    // The NPC's ammo isn't in its weapon slots, which is where GetPlayerAmmo looks.
    Players_Is(GetPlayerAmmo(npc), 0, "players: GetPlayerAmmo is 0 for an NPC (no weapon slot sync)");
    // The weapon state comes with the NPC's aim sync, which may not have been sent yet.
    new const WEAPONSTATE:weapon_state = GetPlayerWeaponState(npc);
    Players_Check(weapon_state == WEAPONSTATE_MORE_BULLETS || weapon_state == WEAPONSTATE_NO_BULLETS, "players: GetPlayerWeaponState is MORE_BULLETS for an armed NPC (or 0 before its aim sync)");
    Players_Is(GetPlayerSpecialAction(npc), SPECIAL_ACTION_CUFFED, "players: GetPlayerSpecialAction reads the NPC's special action");
    Players_Is(IsPlayerCuffed(npc), true, "players: IsPlayerCuffed is true with SPECIAL_ACTION_CUFFED");
    Players_Is(GetPlayerSkin(npc), 99, "players: GetPlayerSkin reads the NPC's skin");
    // docs: "Always returns interior 0 for NPCs"; open.mp 1.6.7 returns the NPC's interior.
    Players_Is(GetPlayerInterior(npc), 3, "players: GetPlayerInterior reads the NPC's interior (docs say always 0 for NPCs)");
    if (GetPlayerInterior(npc) != 0)
    {
        printf("[TEST] note: GetPlayerInterior is %d for an NPC in interior 3 (docs: always 0 for NPCs)", GetPlayerInterior(npc));
    }
    new KEY:keys, updown, leftright;
    GetPlayerKeys(npc, keys, updown, leftright);
    Players_Check(keys == KEY_FIRE && updown == 128 && leftright == -128, "players: GetPlayerKeys reads the NPC's keys (signed up/down and left/right)");

    Players_Is(GetPlayerState(driver), PLAYER_STATE_DRIVER, "players: GetPlayerState is PLAYER_STATE_DRIVER in a car");
    Players_Is(GetPlayerVehicleID(driver), vehicleid, "players: GetPlayerVehicleID is the NPC's car");
    Players_Is(GetPlayerVehicleSeat(driver), 0, "players: GetPlayerVehicleSeat is 0 for the driver");
    Players_Is(IsPlayerInDriveByMode(driver), false, "players: IsPlayerInDriveByMode is false while driving");
    // An NPC's aim data: the camera mode is 0, but the aspect ratio, zoom and
    // Z aim aren't set by anything and come back different on every run
    // (seen: 0.0, 1.0, 1.37, 1.64; Z aim once -8.9e33), so they're only
    // checked for invalid IDs. docs: the ratio is one of 1.3333334,
    // 1.2470589 or 1.7764707 (the client's settings).
    Players_Is(GetPlayerCameraMode(npc), CAM_MODE_NONE, "players: GetPlayerCameraMode is 0 for an NPC");
    Players_Is(GetPlayerAnimFlags(driver), 0, "players: GetPlayerAnimFlags is 0 when not on foot (docs)");

    DestroyVehicle(vehicleid);
    NPC_Destroy(npc);
    NPC_Destroy(driver);
    Test_EndAsync();
    return 1;
}

#define IsPlayerConnected Test_IsConnected
#define GetPlayerPos Test_GetPos
#define GetPlayerName Test_GetName
#define SendClientMessage Test_Message
