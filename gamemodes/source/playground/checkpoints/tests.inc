/*
    !        neufox's OMP Test Bench: Checkpoints Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every checkpoint and race checkpoint natives against its
             open.mp docs page. Checkpoints are per player, so they run on a
             real NPC; simulated players aren't in open.mp's pool and give
             the documented "player not connected" failures. Where open.mp
             1.6.7 differs from the docs, the check follows the server and
             says so in a "docs:" comment (see README.md).
*/
static const CpPg_TestCommands[][] = {
    "cphelp", "cpset", "cpdisable", "cpinfo", "racecpset", "racecpdisable", "racecpinfo", "cpcleanup"
};

#include <pp_hooks>
hook OnTestBench()
{
    for (new i; i < sizeof(CpPg_TestCommands); i++)
    {
        Test_CheckCommand(CpPg_TestCommands[i], ADMIN_LEVEL_NONE);
    }
    new const npc = NPC_Create("CpPgTest");
    Test_Check(NPC_IsValid(npc) && NPC_Spawn(npc), "checkpoints: test NPC is created");

    CpPg_TestCheckpoint(npc);
    CpPg_TestRaceCheckpoint(npc);
    CpPg_TestBadPlayers();
    CpPg_TestModule(npc);
    CpPg_TestCommandsAll(npc);

    for (new i; i < sizeof(CpPg_TestCommands); i++)
    {
        Test_FuzzCommand(CpPg_TestCommands[i], 30, 0);
        Test_FuzzCommand(CpPg_TestCommands[i], 20, npc);
    }
    CpPg_ReleaseAll(npc);
    Test_Check(!IsPlayerCheckpointActive(npc) && !IsPlayerRaceCheckpointActive(npc), "checkpoints: fuzzed commands leave nothing behind");
    NPC_Destroy(npc);
    return 0;
}

static stock CpPg_TestCheckpoint(const npc)
{
    new Float:x, Float:y, Float:z, Float:radius;
    // docs: IsPlayerCheckpointActive is false when no checkpoint is shown.
    Test_Check(!IsPlayerCheckpointActive(npc), "checkpoints: no checkpoint to begin with");
    // docs: SetPlayerCheckpoint is true on success.
    Test_Check(SetPlayerCheckpoint(npc, 1.0, 2.0, 3.0, 4.0), "checkpoints: SetPlayerCheckpoint returns true");
    Test_Check(IsPlayerCheckpointActive(npc), "checkpoints: IsPlayerCheckpointActive after SetPlayerCheckpoint");
    // docs: GetPlayerCheckpoint has no specific return value; open.mp 1.6.7 returns true.
    Test_Check(GetPlayerCheckpoint(npc, x, y, z, radius) && x == 1.0 && y == 2.0 && z == 3.0 && radius == 4.0, "checkpoints: SetPlayerCheckpoint -> GetPlayerCheckpoint");
    // The NPC isn't anywhere near it (and open.mp only knows from the client).
    Test_Check(!IsPlayerInCheckpoint(npc), "checkpoints: IsPlayerInCheckpoint is false away from it");
    // A new one replaces the old one.
    Test_Check(SetPlayerCheckpoint(npc, -10.0, 20.5, 30.0, 0.5) && GetPlayerCheckpoint(npc, x, y, z, radius) && x == -10.0 && y == 20.5 && radius == 0.5, "checkpoints: a new checkpoint replaces the old one");
    // Not in the docs: a negative radius is accepted.
    Test_Check(SetPlayerCheckpoint(npc, 1.0, 2.0, 3.0, -4.0), "checkpoints: SetPlayerCheckpoint accepts a negative radius");
    // docs: DisablePlayerCheckpoint is true, also when no checkpoint is shown.
    Test_Check(DisablePlayerCheckpoint(npc) && !IsPlayerCheckpointActive(npc), "checkpoints: DisablePlayerCheckpoint hides it");
    Test_Check(DisablePlayerCheckpoint(npc), "checkpoints: DisablePlayerCheckpoint is true without a checkpoint");
    // Not in the docs: GetPlayerCheckpoint still gives the last checkpoint after it's disabled.
    Test_Check(GetPlayerCheckpoint(npc, x, y, z, radius) && x == 1.0 && radius == -4.0, "checkpoints: GetPlayerCheckpoint keeps the last checkpoint");
    return 1;
}

static stock CpPg_TestRaceCheckpoint(const npc)
{
    new Float:x, Float:y, Float:z, Float:next_x, Float:next_y, Float:next_z, Float:radius;
    Test_Check(!IsPlayerRaceCheckpointActive(npc), "checkpoints: no race checkpoint to begin with");
    // docs: SetPlayerRaceCheckpoint is true on success.
    Test_Check(SetPlayerRaceCheckpoint(npc, CP_TYPE_GROUND_NORMAL, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0), "checkpoints: SetPlayerRaceCheckpoint returns true");
    Test_Check(IsPlayerRaceCheckpointActive(npc) && !IsPlayerInRaceCheckpoint(npc), "checkpoints: the race checkpoint is active, the NPC isn't in it");
    Test_Check(GetPlayerRaceCheckpoint(npc, x, y, z, next_x, next_y, next_z, radius) && x == 1.0 && y == 2.0 && z == 3.0 && next_x == 4.0 && next_y == 5.0 && next_z == 6.0 && radius == 7.0, "checkpoints: SetPlayerRaceCheckpoint -> GetPlayerRaceCheckpoint");
    for (new type = _:CP_TYPE_GROUND_NORMAL; type <= _:CP_TYPE_AIR_BOBBING; type++)
    {
        Test_Check(SetPlayerRaceCheckpoint(npc, CP_TYPE:type, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0), "checkpoints: every race checkpoint type 0-8 works");
    }
    // Not in the docs: a type outside 0-8 is refused (false) and the old one stays.
    Test_Check(!SetPlayerRaceCheckpoint(npc, CP_TYPE:9, 9.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0) && !SetPlayerRaceCheckpoint(npc, UNKNOWN_CP_TYPE, 9.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0), "checkpoints: SetPlayerRaceCheckpoint is false for a type outside 0-8");
    GetPlayerRaceCheckpoint(npc, x, y, z, next_x, next_y, next_z, radius);
    Test_Check(x == 1.0 && IsPlayerRaceCheckpointActive(npc), "checkpoints: a refused type leaves the old race checkpoint");
    // A race checkpoint and a checkpoint are separate.
    Test_Check(SetPlayerCheckpoint(npc, 0.0, 0.0, 0.0, 1.0) && DisablePlayerCheckpoint(npc) && IsPlayerRaceCheckpointActive(npc), "checkpoints: disabling the checkpoint leaves the race checkpoint");
    // docs: DisablePlayerRaceCheckpoint has no specific return value; open.mp 1.6.7 returns true.
    Test_Check(DisablePlayerRaceCheckpoint(npc) && !IsPlayerRaceCheckpointActive(npc), "checkpoints: DisablePlayerRaceCheckpoint hides it");
    Test_Check(DisablePlayerRaceCheckpoint(npc), "checkpoints: DisablePlayerRaceCheckpoint is true without one");
    return 1;
}

// docs: the setters and DisablePlayerCheckpoint are false if the player isn't connected.
static stock CpPg_TestBadPlayers()
{
    static const bad_players[] = { 0, INVALID_PLAYER_ID, -1, MAX_PLAYERS, cellmin, cellmax };
    new Float:x, Float:y, Float:z, Float:radius;
    for (new i; i < sizeof(bad_players); i++)
    {
        new const playerid = bad_players[i];
        Test_Check(!SetPlayerCheckpoint(playerid, 1.0, 2.0, 3.0, 4.0) && !DisablePlayerCheckpoint(playerid), "checkpoints: Set/DisablePlayerCheckpoint are false for a player open.mp doesn't have");
        Test_Check(!IsPlayerCheckpointActive(playerid) && !IsPlayerInCheckpoint(playerid), "checkpoints: checkpoint getters are false for a player open.mp doesn't have");
        Test_Check(!GetPlayerCheckpoint(playerid, x, y, z, radius), "checkpoints: GetPlayerCheckpoint is false for a player open.mp doesn't have");
        Test_Check(!SetPlayerRaceCheckpoint(playerid, CP_TYPE_GROUND_NORMAL, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0) && !DisablePlayerRaceCheckpoint(playerid), "checkpoints: Set/DisablePlayerRaceCheckpoint are false for a player open.mp doesn't have");
        Test_Check(!IsPlayerRaceCheckpointActive(playerid) && !IsPlayerInRaceCheckpoint(playerid), "checkpoints: race checkpoint getters are false for a player open.mp doesn't have");
        Test_Check(!GetPlayerRaceCheckpoint(playerid, x, y, z, x, y, z, radius), "checkpoints: GetPlayerRaceCheckpoint is false for a player open.mp doesn't have");
        Test_Check(!CpPg_Set(playerid, 1.0, 2.0, 3.0, 4.0) && !CpPg_OwnsCheckpoint(playerid), "checkpoints: CpPg_Set fails for a player open.mp doesn't have");
        Test_Check(!CpPg_SetRace(playerid, 0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0) && !CpPg_OwnsRaceCheckpoint(playerid), "checkpoints: CpPg_SetRace fails for a player open.mp doesn't have");
    }
    return 1;
}

static stock CpPg_TestModule(const npc)
{
    Test_Check(!CpPg_Set(npc, 1.0, 2.0, 3.0, CPPG_MAX_RADIUS + 1.0) && !CpPg_Set(npc, 1.0, 2.0, 3.0, 0.0), "checkpoints: CpPg_Set refuses bad radii");
    Test_Check(!CpPg_SetRace(npc, 9, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0) && !CpPg_SetRace(npc, -1, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0), "checkpoints: CpPg_SetRace refuses bad types");
    // A checkpoint another module set is left alone.
    SetPlayerCheckpoint(npc, 1.0, 2.0, 3.0, 4.0);
    SetPlayerRaceCheckpoint(npc, CP_TYPE_GROUND_NORMAL, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0);
    Test_Check(!CpPg_Disable(npc) && !CpPg_DisableRace(npc) && IsPlayerCheckpointActive(npc) && IsPlayerRaceCheckpointActive(npc), "checkpoints: another module's checkpoints aren't disabled");
    CpPg_ReleaseAll(npc);
    Test_Check(IsPlayerCheckpointActive(npc) && IsPlayerRaceCheckpointActive(npc), "checkpoints: CpPg_ReleaseAll leaves another module's checkpoints");
    DisablePlayerCheckpoint(npc);
    DisablePlayerRaceCheckpoint(npc);

    Test_Check(CpPg_Set(npc, 1.0, 2.0, 3.0, 4.0) && CpPg_OwnsCheckpoint(npc) && IsPlayerCheckpointActive(npc), "checkpoints: CpPg_Set sets and owns it");
    Test_Check(CpPg_SetRace(npc, 3, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0) && CpPg_OwnsRaceCheckpoint(npc) && IsPlayerRaceCheckpointActive(npc), "checkpoints: CpPg_SetRace sets and owns it");
    CpPg_ReleaseAll(npc);
    Test_Check(!IsPlayerCheckpointActive(npc) && !IsPlayerRaceCheckpointActive(npc) && !CpPg_OwnsCheckpoint(npc) && !CpPg_OwnsRaceCheckpoint(npc), "checkpoints: CpPg_ReleaseAll disables its own");
    Test_Check(CpPg_ResetPlayer(-1) == 0 && CpPg_ResetPlayer(MAX_PLAYERS) == 0, "checkpoints: bad player IDs can't be reset");
    return 1;
}

static stock CpPg_TestCommandsAll(const npc)
{
    new Float:x, Float:y, Float:z, Float:next_x, Float:next_y, Float:next_z, Float:radius;
    Test_Command("cpset", "", 0);
    Test_Check(!CpPg_OwnsCheckpoint(0), "checkpoints: /cpset fails for a simulated player");

    // The NPC is where open.mp says; the commands use GetPlayerPos (in the tests: 1642, -2335, 13.5).
    Test_Command("cpset", "", npc);
    GetPlayerCheckpoint(npc, x, y, z, radius);
    Test_Check(CpPg_OwnsCheckpoint(npc) && IsPlayerCheckpointActive(npc) && x == 1642.0 + CPPG_DISTANCE && y == -2335.0 && radius == CPPG_DEFAULT_RADIUS, "checkpoints: /cpset puts it 10 m east with the default radius");
    Test_Command("cpset", "5 100 200 10", npc);
    GetPlayerCheckpoint(npc, x, y, z, radius);
    Test_Check(x == 100.0 && y == 200.0 && z == 10.0 && radius == 5.0, "checkpoints: /cpset with a position");
    Test_Command("cpset", "51", npc);
    Test_Command("cpset", "0.1", npc);
    Test_Command("cpset", "5 99999 0 0", npc);
    GetPlayerCheckpoint(npc, x, y, z, radius);
    Test_Check(x == 100.0 && radius == 5.0, "checkpoints: /cpset refuses bad radii and positions");
    Test_Command("cpinfo", "", npc);
    Test_Command("cpdisable", "", npc);
    Test_Check(!CpPg_OwnsCheckpoint(npc) && !IsPlayerCheckpointActive(npc), "checkpoints: /cpdisable disables it");
    SetPlayerCheckpoint(npc, 1.0, 1.0, 1.0, 1.0);  // as if another module set it
    Test_Command("cpdisable", "", npc);
    Test_Check(IsPlayerCheckpointActive(npc), "checkpoints: /cpdisable leaves another module's checkpoint");
    DisablePlayerCheckpoint(npc);

    Test_Command("racecpset", "4 8", npc);
    GetPlayerRaceCheckpoint(npc, x, y, z, next_x, next_y, next_z, radius);
    Test_Check(CpPg_OwnsRaceCheckpoint(npc) && x == 1642.0 + CPPG_DISTANCE && next_x == 1642.0 + CPPG_NEXT_DISTANCE && radius == 8.0, "checkpoints: /racecpset sets it east of the player");
    Test_Command("racecpset", "9", npc);
    Test_Command("racecpset", "0 100", npc);
    GetPlayerRaceCheckpoint(npc, x, y, z, next_x, next_y, next_z, radius);
    Test_Check(radius == 8.0, "checkpoints: /racecpset refuses bad types and radii");
    Test_Command("racecpinfo", "", npc);
    Test_Command("racecpdisable", "", npc);
    Test_Check(!CpPg_OwnsRaceCheckpoint(npc) && !IsPlayerRaceCheckpointActive(npc), "checkpoints: /racecpdisable disables it");
    Test_Command("cphelp", "", npc);

    Test_Command("cpset", "", npc);
    Test_Command("racecpset", "", npc);
    Test_Command("cpcleanup", "", npc);
    Test_Check(!IsPlayerCheckpointActive(npc) && !IsPlayerRaceCheckpointActive(npc), "checkpoints: /cpcleanup disables both");
    Test_Command("cpset", "", npc);
    pawn_call_public("OnPlaygroundCleanup", "d", npc);
    Test_Check(!IsPlayerCheckpointActive(npc) && !CpPg_OwnsCheckpoint(npc), "checkpoints: /cleanup disables it");
    return 1;
}
