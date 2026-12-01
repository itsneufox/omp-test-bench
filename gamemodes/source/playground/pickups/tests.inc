/*
    !        neufox's OMP Test Bench: Pickups Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every pickup natives against its open.mp docs page.

             Global pickups are real. Player pickups and the per-player
             hide/show/streamed natives run on a real NPC (simulated players
             aren't in open.mp's pool). Where open.mp 1.6.7 differs from the
             docs, the check follows the server and says so in a "docs:"
             comment (see README.md).
*/
static const PickupPg_TestCommands[][] = {
    "pickuphelp", "pickupcreate", "pickupstatic", "pickupdestroy", "pickuplist", "pickupinfo", "pickuppos",
    "pickupmodel", "pickuptype", "pickupworld", "pickuphide", "pickupshow",
    "ppickupcreate", "ppickupdestroy", "ppickuplist", "ppickupinfo", "ppickuppos", "ppickupmodel",
    "ppickuptype", "ppickupworld", "pickupcleanup"
};

static const PickupPg_TestBadIDs[] = { -1, MAX_PICKUPS, cellmin, cellmax };

#include <pp_hooks>
hook OnTestBench()
{
    for (new i; i < sizeof(PickupPg_TestCommands); i++)
    {
        Test_CheckCommand(PickupPg_TestCommands[i], ADMIN_LEVEL_NONE);
    }
    new const npc = NPC_Create("PickupPgTest");
    Test_Check(NPC_IsValid(npc) && NPC_Spawn(npc), "pickups: test NPC is created");

    PickupPg_TestGlobal(npc);
    PickupPg_TestGlobalBadIDs(npc);
    PickupPg_TestPlayer(npc);
    PickupPg_TestModule(npc);
    PickupPg_TestCommandsAll(npc);
    PickupPg_TestPoolFull();

    for (new i; i < sizeof(PickupPg_TestCommands); i++)
    {
        Test_FuzzCommand(PickupPg_TestCommands[i], 30, 0);
        Test_FuzzCommand(PickupPg_TestCommands[i], 10, npc);
    }
    PickupPg_ReleaseAll(0);
    PickupPg_ReleaseAll(npc);
    Test_Check(PickupPg_CountPickups(0) == 0 && PickupPg_CountPlayerPickups(npc) == 0, "pickups: fuzzed commands leave nothing behind");
    NPC_Destroy(npc);
    return 0;
}

static stock PickupPg_TestGlobal(const npc)
{
    new Float:x, Float:y, Float:z;
    // docs: CreatePickup returns the new pickup's ID.
    new const pickupid = CreatePickup(1240, 1, 5.0, 6.0, 7.0, 3);
    Test_Check(pickupid != INVALID_PICKUP && IsValidPickup(pickupid), "pickups: CreatePickup makes a valid pickup");
    Test_Check(GetPickupModel(pickupid) == 1240 && GetPickupType(pickupid) == 1 && GetPickupVirtualWorld(pickupid) == 3, "pickups: model, type and world are the creation ones");
    Test_Check(GetPickupPos(pickupid, x, y, z) && x == 5.0 && y == 6.0 && z == 7.0, "pickups: GetPickupPos is the creation position");
    // docs: the setters always return true.
    Test_Check(SetPickupPos(pickupid, -8.5, 9.25, 10.0) && GetPickupPos(pickupid, x, y, z) && x == -8.5 && y == 9.25 && z == 10.0, "pickups: SetPickupPos -> GetPickupPos");
    Test_Check(SetPickupPos(pickupid, 1.0, 2.0, 3.0, false) && GetPickupPos(pickupid, x, y, z) && x == 1.0, "pickups: SetPickupPos without update");
    Test_Check(SetPickupModel(pickupid, 1242) && GetPickupModel(pickupid) == 1242, "pickups: SetPickupModel -> GetPickupModel");
    Test_Check(SetPickupModel(pickupid, 1241, false) && GetPickupModel(pickupid) == 1241, "pickups: SetPickupModel without update");
    Test_Check(SetPickupType(pickupid, 2) && GetPickupType(pickupid) == 2, "pickups: SetPickupType -> GetPickupType");
    Test_Check(SetPickupType(pickupid, 23, false) && GetPickupType(pickupid) == 23, "pickups: SetPickupType without update");
    Test_Check(SetPickupVirtualWorld(pickupid, 4) && GetPickupVirtualWorld(pickupid) == 4, "pickups: SetPickupVirtualWorld -> GetPickupVirtualWorld");
    Test_Check(SetPickupVirtualWorld(pickupid, -1) && GetPickupVirtualWorld(pickupid) == -1, "pickups: world -1 (all worlds)");

    // Per player: docs: Hide/ShowPickupForPlayer always return true; IsPickupHiddenForPlayer says if it's hidden.
    Test_Check(!IsPickupHiddenForPlayer(npc, pickupid), "pickups: a pickup isn't hidden to begin with");
    Test_Check(HidePickupForPlayer(npc, pickupid) && IsPickupHiddenForPlayer(npc, pickupid), "pickups: HidePickupForPlayer hides it");
    Test_Check(ShowPickupForPlayer(npc, pickupid) && !IsPickupHiddenForPlayer(npc, pickupid), "pickups: ShowPickupForPlayer shows it again");
    // The NPC is far away in another world, so it isn't streamed in.
    Test_Check(!IsPickupStreamedIn(npc, pickupid), "pickups: IsPickupStreamedIn is false for a player far away");
    // docs: always true; open.mp 1.6.7 returns false for a player it doesn't have.
    Test_Check(!HidePickupForPlayer(0, pickupid) && !ShowPickupForPlayer(INVALID_PLAYER_ID, pickupid), "pickups: Hide/ShowPickupForPlayer are false for a player open.mp doesn't have");
    Test_Check(!IsPickupHiddenForPlayer(0, pickupid) && !IsPickupStreamedIn(0, pickupid), "pickups: per-player getters are false for a simulated player");

    // docs: DestroyPickup is true, then false (the pickup doesn't exist).
    Test_Check(DestroyPickup(pickupid) && !IsValidPickup(pickupid), "pickups: DestroyPickup destroys it");
    Test_Check(!DestroyPickup(pickupid), "pickups: DestroyPickup is false the second time");

    // docs: AddStaticPickup returns 1 (no ID).
    new const reserved = CreatePickup(1240, 1, 0.0, 0.0, 0.0);
    DestroyPickup(reserved);
    Test_Check(AddStaticPickup(1240, 1, 0.0, 0.0, 0.0) == 1, "pickups: AddStaticPickup returns 1");
    // A new pickup gets the lowest free ID (PickupPg_AddStatic depends on it).
    Test_Check(IsValidPickup(reserved) && GetPickupModel(reserved) == 1240, "pickups: AddStaticPickup took the lowest free ID");
    DestroyPickup(reserved);
    return 1;
}

static stock PickupPg_TestGlobalBadIDs(const npc)
{
    new Float:x, Float:y, Float:z;
    for (new i; i < sizeof(PickupPg_TestBadIDs); i++)
    {
        new const id = PickupPg_TestBadIDs[i];
        Test_Check(!IsValidPickup(id), "pickups: IsValidPickup is false for a bad ID");
        // docs: GetPickupType is -1 for an invalid pickup. GetPickupModel/VirtualWorld
        // name no failure value; open.mp 1.6.7 returns 0.
        Test_Check(GetPickupType(id) == -1, "pickups: GetPickupType is -1 for a bad ID");
        Test_Check(GetPickupModel(id) == 0 && GetPickupVirtualWorld(id) == 0, "pickups: GetPickupModel/VirtualWorld are 0 for a bad ID");
        // docs: GetPickupPos is false if the pickup doesn't exist.
        Test_Check(!GetPickupPos(id, x, y, z), "pickups: GetPickupPos is false for a bad ID");
        // docs: SetPickupPos/Model/Type/VirtualWorld always return true; open.mp 1.6.7
        // returns false for a pickup that doesn't exist.
        Test_Check(!SetPickupPos(id, 1.0, 1.0, 1.0) && !SetPickupModel(id, 1240) && !SetPickupType(id, 1) && !SetPickupVirtualWorld(id, 1), "pickups: pickup setters are false for a bad ID");
        // docs: Hide/ShowPickupForPlayer always return true; open.mp 1.6.7 returns false here too.
        Test_Check(!HidePickupForPlayer(npc, id) && !ShowPickupForPlayer(npc, id), "pickups: Hide/ShowPickupForPlayer are false for a bad ID");
        Test_Check(!IsPickupHiddenForPlayer(npc, id) && !IsPickupStreamedIn(npc, id), "pickups: per-player getters are false for a bad ID");
        Test_Check(!DestroyPickup(id), "pickups: DestroyPickup is false for a bad ID");
    }
    return 1;
}

static stock PickupPg_TestPlayer(const npc)
{
    new Float:x, Float:y, Float:z;
    // docs: CreatePlayerPickup returns -1 on failure; open.mp 1.6.7 returns 0 (which is
    // also a valid ID) for a player it doesn't have.
    Test_Check(CreatePlayerPickup(0, 1240, 1, 0.0, 0.0, 0.0) == 0 && CreatePlayerPickup(INVALID_PLAYER_ID, 1240, 1, 0.0, 0.0, 0.0) == 0, "pickups: CreatePlayerPickup is 0 for a player open.mp doesn't have");
    Test_Check(!IsValidPlayerPickup(0, 0), "pickups: and makes nothing");

    new const pickupid = CreatePlayerPickup(npc, 1240, 1, 1.0, 2.0, 3.0, 5);
    Test_Check(pickupid != INVALID_PICKUP && IsValidPlayerPickup(npc, pickupid), "pickups: CreatePlayerPickup makes a valid player pickup");
    Test_Check(!IsValidPlayerPickup(0, pickupid), "pickups: another player doesn't have it");
    Test_Check(GetPlayerPickupModel(npc, pickupid) == 1240 && GetPlayerPickupType(npc, pickupid) == 1 && GetPlayerPickupVirtualWorld(npc, pickupid) == 5, "pickups: player pickup model, type and world");
    Test_Check(GetPlayerPickupPos(npc, pickupid, x, y, z) && x == 1.0 && y == 2.0 && z == 3.0, "pickups: GetPlayerPickupPos is the creation position");
    // docs: the setters always return true.
    Test_Check(SetPlayerPickupPos(npc, pickupid, 4.0, 5.0, 6.0) && GetPlayerPickupPos(npc, pickupid, x, y, z) && x == 4.0 && y == 5.0 && z == 6.0, "pickups: SetPlayerPickupPos -> GetPlayerPickupPos");
    Test_Check(SetPlayerPickupPos(npc, pickupid, 7.0, 5.0, 6.0, false) && GetPlayerPickupPos(npc, pickupid, x, y, z) && x == 7.0, "pickups: SetPlayerPickupPos without update");
    Test_Check(SetPlayerPickupModel(npc, pickupid, 1242) && GetPlayerPickupModel(npc, pickupid) == 1242, "pickups: SetPlayerPickupModel -> GetPlayerPickupModel");
    Test_Check(SetPlayerPickupModel(npc, pickupid, 1241, false) && GetPlayerPickupModel(npc, pickupid) == 1241, "pickups: SetPlayerPickupModel without update");
    Test_Check(SetPlayerPickupType(npc, pickupid, 2) && GetPlayerPickupType(npc, pickupid) == 2, "pickups: SetPlayerPickupType -> GetPlayerPickupType");
    Test_Check(SetPlayerPickupType(npc, pickupid, 3, false) && GetPlayerPickupType(npc, pickupid) == 3, "pickups: SetPlayerPickupType without update");
    Test_Check(SetPlayerPickupVirtualWorld(npc, pickupid, 6) && GetPlayerPickupVirtualWorld(npc, pickupid) == 6, "pickups: SetPlayerPickupVirtualWorld -> GetPlayerPickupVirtualWorld");
    Test_Check(!IsPlayerPickupStreamedIn(npc, pickupid), "pickups: IsPlayerPickupStreamedIn is false for a pickup in another world");

    // Bad IDs (and the real one for players that don't have it).
    static const bad_players[] = { 0, INVALID_PLAYER_ID, -1, MAX_PLAYERS };
    for (new i; i < sizeof(PickupPg_TestBadIDs) + sizeof(bad_players); i++)
    {
        new playerid = npc, id = pickupid;
        if (i < sizeof(PickupPg_TestBadIDs)) id = PickupPg_TestBadIDs[i];
        else playerid = bad_players[i - sizeof(PickupPg_TestBadIDs)];
        Test_Check(!IsValidPlayerPickup(playerid, id), "pickups: IsValidPlayerPickup is false for a bad ID");
        // docs: GetPlayerPickupType is -1 for an invalid player pickup; model and world name no failure value (0).
        Test_Check(GetPlayerPickupType(playerid, id) == -1, "pickups: GetPlayerPickupType is -1 for a bad ID");
        Test_Check(GetPlayerPickupModel(playerid, id) == 0 && GetPlayerPickupVirtualWorld(playerid, id) == 0, "pickups: GetPlayerPickupModel/VirtualWorld are 0 for a bad ID");
        // docs: GetPlayerPickupPos has no specific return value; open.mp 1.6.7 returns false.
        Test_Check(!GetPlayerPickupPos(playerid, id, x, y, z), "pickups: GetPlayerPickupPos is false for a bad ID");
        // docs: the setters always return true; open.mp 1.6.7 returns false for a bad ID.
        Test_Check(!SetPlayerPickupPos(playerid, id, 1.0, 1.0, 1.0) && !SetPlayerPickupModel(playerid, id, 1240) && !SetPlayerPickupType(playerid, id, 1) && !SetPlayerPickupVirtualWorld(playerid, id, 1), "pickups: player pickup setters are false for a bad ID");
        Test_Check(!IsPlayerPickupStreamedIn(playerid, id), "pickups: IsPlayerPickupStreamedIn is false for a bad ID");
        // docs: DestroyPlayerPickup has no specific return value; open.mp 1.6.7 returns false here.
        Test_Check(!DestroyPlayerPickup(playerid, id), "pickups: DestroyPlayerPickup is false for a bad ID");
    }
    Test_Check(IsValidPlayerPickup(npc, pickupid), "pickups: bad calls left the player pickup alone");
    // docs: no specific return value; open.mp 1.6.7 returns true, then false.
    Test_Check(DestroyPlayerPickup(npc, pickupid) && !IsValidPlayerPickup(npc, pickupid), "pickups: DestroyPlayerPickup destroys it");
    Test_Check(!DestroyPlayerPickup(npc, pickupid), "pickups: DestroyPlayerPickup is false the second time");
    return 1;
}

static stock PickupPg_TestModule(const npc)
{
    static const bad_players[] = { -1, MAX_PLAYERS, cellmin, INVALID_PLAYER_ID };
    for (new i; i < sizeof(bad_players); i++)
    {
        new const playerid = bad_players[i];
        Test_Check(PickupPg_Create(playerid, 1240, 1, 0.0, 0.0, 0.0) == INVALID_PICKUP && PickupPg_AddStatic(playerid, 1240, 1, 0.0, 0.0, 0.0) == INVALID_PICKUP, "pickups: bad player ID can't create pickups");
        Test_Check(PickupPg_CreatePlayer(playerid, 1240, 1, 0.0, 0.0, 0.0) == INVALID_PICKUP, "pickups: bad player ID can't create player pickups");
        Test_Check(PickupPg_CountPickups(playerid) == 0 && PickupPg_ReleaseAll(playerid) == 0, "pickups: bad player ID owns nothing");
    }
    Test_Check(PickupPg_Create(npc, -1, 1, 0.0, 0.0, 0.0) == INVALID_PICKUP && PickupPg_Create(npc, 1240, 24, 0.0, 0.0, 0.0) == INVALID_PICKUP && PickupPg_Create(npc, 1240, 1, 0.0, 0.0, 0.0, -2) == INVALID_PICKUP, "pickups: bad model, type and world are refused");
    Test_Check(PickupPg_GetPickupOwner(INVALID_PICKUP) == INVALID_PLAYER_ID, "pickups: INVALID_PICKUP has no owner");

    new made[PICKUPPG_MAX_PICKUPS];
    for (new i; i < PICKUPPG_MAX_PICKUPS; i++)
    {
        made[i] = (i % 2) ? PickupPg_AddStatic(npc, 1240, 1, 0.0, 0.0, 0.0) : PickupPg_Create(npc, 1240, 1, 0.0, 0.0, 0.0);
        Test_Check(IsValidPickup(made[i]) && PickupPg_OwnsPickup(npc, made[i]) && PickupPg_GetPickupOwner(made[i]) == npc, "pickups: created and static pickups are owned");
    }
    Test_Check(PickupPg_Create(npc, 1240, 1, 0.0, 0.0, 0.0) == INVALID_PICKUP && PickupPg_AddStatic(npc, 1240, 1, 0.0, 0.0, 0.0) == INVALID_PICKUP, "pickups: pickups are capped");
    Test_Check(!PickupPg_Destroy(0, made[0]) && IsValidPickup(made[0]), "pickups: another player can't destroy them");

    new player_made[PICKUPPG_MAX_PLAYER_PICKUPS];
    for (new i; i < PICKUPPG_MAX_PLAYER_PICKUPS; i++)
    {
        player_made[i] = PickupPg_CreatePlayer(npc, 1240, 1, 0.0, 0.0, 0.0);
        Test_Check(IsValidPlayerPickup(npc, player_made[i]) && PickupPg_OwnsPlayerPickup(npc, player_made[i]), "pickups: player pickups are owned");
    }
    Test_Check(PickupPg_CreatePlayer(npc, 1240, 1, 0.0, 0.0, 0.0) == INVALID_PICKUP, "pickups: player pickups are capped");
    // CreatePlayerPickup's 0 for a player open.mp doesn't have isn't taken as a pickup.
    Test_Check(PickupPg_CreatePlayer(0, 1240, 1, 0.0, 0.0, 0.0) == INVALID_PICKUP && PickupPg_CountPlayerPickups(0) == 0, "pickups: a failed CreatePlayerPickup takes no slot");

    PickupPg_ReleaseAll(npc);
    for (new i; i < PICKUPPG_MAX_PICKUPS; i++)
    {
        Test_Check(!IsValidPickup(made[i]), "pickups: PickupPg_ReleaseAll destroys the pickups");
    }
    for (new i; i < PICKUPPG_MAX_PLAYER_PICKUPS; i++)
    {
        Test_Check(!IsValidPlayerPickup(npc, player_made[i]), "pickups: PickupPg_ReleaseAll destroys the player pickups");
    }
    Test_Check(PickupPg_CountPickups(npc) == 0 && PickupPg_CountPlayerPickups(npc) == 0, "pickups: PickupPg_ReleaseAll forgets them");
    return 1;
}

static stock PickupPg_TestCommandsAll(const npc)
{
    new Float:x, Float:y, Float:z, params[64];
    Test_ResetPlayer(0);
    PickupPg_ReleaseAll(0);

    Test_Command("pickupcreate", "", 0);
    new const pickupid = PickupPg_GetPickup(0, 0);
    Test_Check(IsValidPickup(pickupid) && GetPickupModel(pickupid) == PICKUPPG_DEFAULT_MODEL && GetPickupType(pickupid) == PICKUPPG_DEFAULT_TYPE, "pickups: /pickupcreate makes a pickup");
    GetPickupPos(pickupid, x, y, z);
    Test_Check(x == 1642.0 && y == -2335.0 + PICKUPPG_SPAWN_DISTANCE && z == 13.5, "pickups: /pickupcreate puts it next to the player");
    Test_Command("pickupstatic", "1242 2 7", 0);
    new const static_id = PickupPg_GetPickup(0, 1);
    Test_Check(IsValidPickup(static_id) && GetPickupModel(static_id) == 1242 && GetPickupType(static_id) == 2 && GetPickupVirtualWorld(static_id) == 7, "pickups: /pickupstatic adds a pickup it can track");
    Test_Command("pickupcreate", "20000", 0);
    Test_Command("pickupcreate", "1240 24", 0);
    Test_Command("pickupcreate", "1240 1 -2", 0);
    Test_Check(PickupPg_CountPickups(0) == 2, "pickups: /pickupcreate refuses bad models, types and worlds");
    for (new i; i < PICKUPPG_MAX_PICKUPS + 1; i++) Test_Command("pickupcreate", "", 0);
    Test_Command("pickupstatic", "", 0);
    Test_Check(PickupPg_CountPickups(0) == PICKUPPG_MAX_PICKUPS, "pickups: /pickupcreate and /pickupstatic stop at the cap");

    // Someone else's pickup isn't touched.
    new const foreign = CreatePickup(1240, 1, 5.0, 5.0, 5.0);
    format(params, sizeof(params), "%d 1 2 3", foreign);
    Test_Command("pickuppos", params, 0);
    format(params, sizeof(params), "%d 1242", foreign);
    Test_Command("pickupmodel", params, 0);
    format(params, sizeof(params), "%d", foreign);
    Test_Command("pickupdestroy", params, 0);
    GetPickupPos(foreign, x, y, z);
    Test_Check(IsValidPickup(foreign) && x == 5.0 && GetPickupModel(foreign) == 1240, "pickups: commands don't touch pickups the player didn't make");
    DestroyPickup(foreign);

    format(params, sizeof(params), "%d 1 2 3", pickupid);
    Test_Command("pickuppos", params, 0);
    GetPickupPos(pickupid, x, y, z);
    Test_Check(x == 1.0 && y == 2.0 && z == 3.0, "pickups: /pickuppos moves it");
    format(params, sizeof(params), "%d 99999 2 3", pickupid);
    Test_Command("pickuppos", params, 0);
    GetPickupPos(pickupid, x, y, z);
    Test_Check(x == 1.0, "pickups: /pickuppos refuses coordinates out of range");
    format(params, sizeof(params), "%d 1242", pickupid);
    Test_Command("pickupmodel", params, 0);
    format(params, sizeof(params), "%d 3", pickupid);
    Test_Command("pickuptype", params, 0);
    format(params, sizeof(params), "%d 9", pickupid);
    Test_Command("pickupworld", params, 0);
    Test_Check(GetPickupModel(pickupid) == 1242 && GetPickupType(pickupid) == 3 && GetPickupVirtualWorld(pickupid) == 9, "pickups: /pickupmodel, /pickuptype, /pickupworld");
    format(params, sizeof(params), "%d 99", pickupid);
    Test_Command("pickuptype", params, 0);
    format(params, sizeof(params), "%d -5", pickupid);
    Test_Command("pickupworld", params, 0);
    Test_Check(GetPickupType(pickupid) == 3 && GetPickupVirtualWorld(pickupid) == 9, "pickups: bad types and worlds are refused");
    format(params, sizeof(params), "%d", pickupid);
    Test_Command("pickupinfo", params, 0);
    Test_Command("pickuphide", params, 0);
    Test_Command("pickupshow", params, 0);
    Test_Command("pickuplist", "", 0);
    Test_Command("pickuphelp", "2", 0);
    Test_Command("pickupdestroy", params, 0);
    Test_Check(!IsValidPickup(pickupid) && PickupPg_CountPickups(0) == PICKUPPG_MAX_PICKUPS - 1, "pickups: /pickupdestroy destroys it");

    // Hide/show on a real player.
    Test_Command("pickupcreate", "", npc);
    new const npc_pickup = PickupPg_GetPickup(npc, 0);
    format(params, sizeof(params), "%d", npc_pickup);
    Test_Command("pickuphide", params, npc);
    Test_Check(IsPickupHiddenForPlayer(npc, npc_pickup), "pickups: /pickuphide hides it for the player");
    Test_Command("pickupshow", params, npc);
    Test_Check(!IsPickupHiddenForPlayer(npc, npc_pickup), "pickups: /pickupshow shows it again");

    // Player pickups.
    Test_Command("ppickupcreate", "", 0);
    Test_Check(PickupPg_CountPlayerPickups(0) == 0, "pickups: /ppickupcreate fails for a simulated player");
    Test_Command("ppickupcreate", "1242 2 4", npc);
    new const player_pickup = PickupPg_GetPlayerPickup(npc, 0);
    Test_Check(IsValidPlayerPickup(npc, player_pickup) && GetPlayerPickupModel(npc, player_pickup) == 1242 && GetPlayerPickupVirtualWorld(npc, player_pickup) == 4, "pickups: /ppickupcreate makes a player pickup");
    for (new i; i < PICKUPPG_MAX_PLAYER_PICKUPS + 1; i++) Test_Command("ppickupcreate", "", npc);
    Test_Check(PickupPg_CountPlayerPickups(npc) == PICKUPPG_MAX_PLAYER_PICKUPS, "pickups: /ppickupcreate stops at the cap");
    new const foreign_player = CreatePlayerPickup(npc, 1240, 1, 5.0, 5.0, 5.0);
    format(params, sizeof(params), "%d 1 2 3", foreign_player);
    Test_Command("ppickuppos", params, npc);
    format(params, sizeof(params), "%d", foreign_player);
    Test_Command("ppickupdestroy", params, npc);
    GetPlayerPickupPos(npc, foreign_player, x, y, z);
    Test_Check(IsValidPlayerPickup(npc, foreign_player) && x == 5.0, "pickups: commands don't touch player pickups the player didn't make");
    DestroyPlayerPickup(npc, foreign_player);
    format(params, sizeof(params), "%d 1 2 3", player_pickup);
    Test_Command("ppickuppos", params, npc);
    GetPlayerPickupPos(npc, player_pickup, x, y, z);
    Test_Check(x == 1.0 && y == 2.0 && z == 3.0, "pickups: /ppickuppos moves it");
    format(params, sizeof(params), "%d 1240", player_pickup);
    Test_Command("ppickupmodel", params, npc);
    format(params, sizeof(params), "%d 1", player_pickup);
    Test_Command("ppickuptype", params, npc);
    format(params, sizeof(params), "%d 0", player_pickup);
    Test_Command("ppickupworld", params, npc);
    Test_Check(GetPlayerPickupModel(npc, player_pickup) == 1240 && GetPlayerPickupType(npc, player_pickup) == 1 && GetPlayerPickupVirtualWorld(npc, player_pickup) == 0, "pickups: /ppickupmodel, /ppickuptype, /ppickupworld");
    format(params, sizeof(params), "%d", player_pickup);
    Test_Command("ppickupinfo", params, npc);
    Test_Command("ppickuplist", "", npc);
    Test_Command("ppickupdestroy", params, npc);
    Test_Check(!IsValidPlayerPickup(npc, player_pickup), "pickups: /ppickupdestroy destroys it");
    new const other = PickupPg_GetPlayerPickup(npc, 1);
    Test_Command("pickupcleanup", "", npc);
    Test_Check(!IsValidPlayerPickup(npc, other) && !IsValidPickup(npc_pickup) && PickupPg_CountPlayerPickups(npc) == 0 && PickupPg_CountPickups(npc) == 0, "pickups: /pickupcleanup destroys everything");

    // /cleanup and leaving.
    new const left = PickupPg_GetPickup(0, 1);
    pawn_call_public("OnPlaygroundCleanup", "d", 0);
    Test_Check(!IsValidPickup(left) && PickupPg_CountPickups(0) == 0, "pickups: /cleanup destroys the pickups");
    Test_Command("pickupcreate", "", 0);
    new const leaving = PickupPg_GetPickup(0, 0);
    pawn_call_public("OnPlayerDisconnect", "dd", 0, 1);
    Test_Check(!IsValidPickup(leaving) && PickupPg_CountPickups(0) == 0, "pickups: leaving destroys the pickups");
    Test_ResetPlayer(0);
    return 1;
}

// docs: CreatePickup returns -1 when the pickup limit is reached.
static stock PickupPg_TestPoolFull()
{
    new List:made = list_new(), pickupid;
    for (new i; i <= MAX_PICKUPS; i++)
    {
        pickupid = CreatePickup(1240, 1, 0.0, 0.0, -50.0);
        if (pickupid == INVALID_PICKUP) break;
        list_add(made, pickupid);
    }
    Test_Check(pickupid == INVALID_PICKUP, "pickups: CreatePickup is -1 when the pool is full");
    Test_Check(list_size(made) == MAX_PICKUPS, "pickups: the pool holds MAX_PICKUPS pickups");
    // docs: AddStaticPickup returns 0 if it failed; open.mp 1.6.7 returns 1 with the pool full.
    Test_Check(AddStaticPickup(1240, 1, 0.0, 0.0, -50.0) == 1, "pickups: AddStaticPickup returns 1 even when the pool is full");
    Test_Check(PickupPg_Create(0, 1240, 1, 0.0, 0.0, 0.0) == INVALID_PICKUP && PickupPg_AddStatic(0, 1240, 1, 0.0, 0.0, 0.0) == INVALID_PICKUP && PickupPg_CountPickups(0) == 0, "pickups: a full pool takes no slot");
    for (new Iter:it = list_iter(made); iter_inside(it); iter_move_next(it))
    {
        DestroyPickup(iter_get(it));
    }
    list_delete(made);
    return 1;
}
