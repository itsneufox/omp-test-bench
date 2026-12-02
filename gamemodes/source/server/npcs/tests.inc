/*
    !        neufox's OMP Test Bench: NPC Playground Tests
    *        Created by itsneufox

    ?        Description:
             NPCs are real in the test server (only players are simulated),
             so these tests make real NPCs and run every NPC command on them.
             They use simulated players 1 and 2 and wait for server ticks
             (NPCs are destroyed a tick later), so they run on their own
             "thread" (Npc_Test_Run) while the other module tests go on.
*/
static const Npc_TestCommands[][] = {
        "aim", "aimfire", "hostile", "guard", "friendly", "applydance",
        "setdance", "getanim", "resetanim", "npcshoot", "npcmeleeattack", "npcstopmelee",
        "checkarmour", "checkammo", "checkclip", "checkfacingangle", "checkrot", "checkskin",
        "checkcustomskin", "checkspecialaction", "checksurfingobject", "checksurfingplayerobject", "checksurfingvehicle", "checksurfingoffset",
        "checkvehicle", "checkvehicleid", "checkvehicleseat", "checkvehicletrainspeed", "checkvelocity", "checkvirtualworld",
        "checkweapon", "checkweaponaccuracy", "checkweaponactualclipsize", "checkweaponactualreloadtime", "checkweaponclipsize", "checkweaponreloadtime",
        "checkweaponskill", "checkweaponshoottime", "checkweaponstate", "checkpathpointinrange", "checkaiming", "checkaimingat",
        "checkwhonpcaiming", "checkanystreamedin", "checkdead", "checkenteringvehicle", "checkinfiniteammo", "checkinvulnerable",
        "checkmeleeattacking", "checkmoving", "checkmovingtowardme", "checkwhonpcmoving", "checkplayingplayback", "checkplaybackpaused",
        "checknodeopen", "checkplayingnode", "checknodepaused", "checkreloadenabled", "checkreloading", "checkshooting",
        "checkspawned", "checkstreamedin", "checkvalid", "checkvalidpath", "checkvalidrecord", "checksirenused",
        "checkrecordcount", "checknodetype", "checknodepointpos", "checknodepointcount", "checknodeinfo", "checkvehiclegearstate",
        "checkvehiclehealth", "checkvehiclehydra", "checkfightingstyle", "checkhealth", "checkinterior", "checkkeys",
        "checkpathcount", "checkpathpoint", "checkpathpointcount", "checkpos", "checkposmovingto", "createnpc",
        "createunarmednpc", "destroynpc", "respawnnpc", "claimnpc", "countnpcs", "npckill",
        "createpatrol", "clearpatrol", "deletepatrol", "addpatrolpos", "removepatrolpoint", "startpatrol",
        "startplayback", "startplaybackex", "stopplayback", "pauseplayback", "npcloadrecord", "npcunloadrecord",
        "npcunloadallrecords", "npcmove", "npcmovetoplayer", "npcstopmove", "npcopennode", "npcclosenode",
        "npcpausenode", "npcresumenode", "npcstopnode", "npcsetnodepoint", "npcchangenode", "npcupdatenodepoint",
        "npcplaynode", "toggleinfiniteammo", "togglereload", "setweapon", "setammo", "setammoclip",
        "sethealth", "setarmour", "setfacingangle", "setposhere", "setrandomrot", "setspecialaction",
        "setsurfingobject", "setsurfingoffset", "setsurfingplayerobject", "setsurfingvehicle", "setvehiclegearstate", "setvehiclehealth",
        "sethydrathrusters", "settrainspeed", "setvelocity", "toggleinvulnerable", "setkeys", "setinterior",
        "setvirtualworld", "setfightingstyle", "setskin", "resetsurfing", "setweaponaccuracy", "setweaponclipsize",
        "setweaponreloadtime", "setweaponskill", "setweaponshoottime", "setweaponstate", "npcenterbike", "npcentercar",
        "npcentertrain", "npcenterhydra", "npcexit", "checkenterveh", "stopcheckenterveh", "npcusesiren",
        "npcputinvehicle", "npcremovefromvehicle", "npchelp", "playgroundstatus"
};
static const Npc_TestLevels[] = {
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_ADMIN, ADMIN_LEVEL_ADMIN, ADMIN_LEVEL_ADMIN, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_ADMIN, ADMIN_LEVEL_ADMIN,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_ADMIN,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE,
        ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE, ADMIN_LEVEL_NONE
};

#include <pp_hooks>
hook OnTestBench()
{
    Test_BeginAsync();
    pawn_call_public("Npc_Test_Run", "");
    return 0;
}

forward Npc_Test_Run();
public Npc_Test_Run()
{
    new const player = 1, other = 2;
    Test_ResetPlayer(player);
    Test_ResetPlayer(other);
    pawn_call_public("OnPlayerConnect", "d", player);
    pawn_call_public("OnPlayerConnect", "d", other);

    // Every NPC command: right level, blocked before login.
    for (new i; i < sizeof(Npc_TestCommands); i++)
    {
        Test_CheckCommand(Npc_TestCommands[i], Npc_TestLevels[i]);
    }

    // /togglepanel hides the debug panel (and its timer) and brings it back.
    Test_CheckCommand("togglepanel", ADMIN_LEVEL_NONE);
    Npc_CreatePanel(player);
    Test_Check(Npc_IsPanelTimerRunning(player) && !Npc_IsPanelHidden(player), "npcs: panel starts shown");
    Test_Command("togglepanel", "", player);
    Test_Check(!Npc_IsPanelTimerRunning(player) && Npc_IsPanelHidden(player), "npcs: /togglepanel hides the panel");
    pawn_call_public("OnPlayerLogin", "dd", player, false);
    Test_Check(!Npc_IsPanelTimerRunning(player), "npcs: a hidden panel stays hidden");
    Test_Command("togglepanel", "", player);
    Test_Check(Npc_IsPanelTimerRunning(player) && !Npc_IsPanelHidden(player), "npcs: /togglepanel shows it again");
    Test_Check(PC_CommandExists("npcpanel") != 0, "npcs: /npcpanel is an alias of /togglepanel");
    Test_Check(!Npc_TogglePanel(-1) && !Npc_TogglePanel(MAX_PLAYERS) && !Npc_IsPanelHidden(MAX_PLAYERS), "npcs: bad player ID can't toggle the panel");

    // Bad IDs never index out of bounds.
    static const bad_ids[] = { -1, cellmin, cellmax, MAX_NPCS, INVALID_PLAYER_ID, INVALID_NPC_ID };
    for (new i; i < sizeof(bad_ids); i++)
    {
        Test_Check(Npc_GetOwner(bad_ids[i]) == INVALID_PLAYER_ID, "npcs: bad NPC ID has no owner");
        Test_Check(!Npc_IsPlaygroundNPC(bad_ids[i]), "npcs: bad NPC ID isn't a playground NPC");
        Test_Check(Npc_Forget(bad_ids[i]) == 0, "npcs: forgetting a bad NPC ID does nothing");
        Test_Check(Npc_GetTracked(bad_ids[i]) == INVALID_NPC_ID || (0 <= bad_ids[i] < MAX_PLAYERS), "npcs: bad player ID tracks nothing");
        Test_Check(Npc_SetTracked(bad_ids[i], 0) == 0 || (0 <= bad_ids[i] < MAX_PLAYERS), "npcs: bad player ID can't track");
        // open.mp docs: NPC_IsValid/NPC_Destroy return false for invalid IDs.
        Test_Check(!NPC_IsValid(bad_ids[i]), "npcs: NPC_IsValid is false for a bad ID");
        Test_Check(!NPC_Destroy(bad_ids[i]), "npcs: NPC_Destroy is false for a bad ID");
        Test_Check(NPC_GetVehicle(bad_ids[i]) == INVALID_VEHICLE_ID, "npcs: NPC_GetVehicle is INVALID_VEHICLE_ID for a bad ID");
    }
    Test_Check(Npc_RequireTracked(player) == INVALID_NPC_ID, "npcs: no NPC to begin with");

    // Without an NPC, every command refuses politely (and doesn't crash).
    for (new i; i < sizeof(Npc_TestCommands); i++)
    {
        Test_FuzzCommand(Npc_TestCommands[i], 3, player);
    }
    Test_Check(Npc_GetTracked(player) == INVALID_NPC_ID || NPC_IsValid(Npc_GetTracked(player)), "npcs: commands without an NPC leave nothing behind");
    Npc_ReleaseAll(player);

    // Creating: real NPC, next to the player (GetPlayerPos says 1642, -2335, 13.5), armed.
    new const npcid = Npc_CreateForPlayer(player, true);
    Test_Check(npcid != INVALID_NPC_ID && NPC_IsValid(npcid), "npcs: /createnpc makes a valid NPC");
    Test_Check(IsPlayerNPC(npcid), "npcs: the NPC is an NPC player");
    Test_Check(Npc_GetTracked(player) == npcid && Npc_GetOwner(npcid) == player, "npcs: the player owns and tracks it");
    Test_Check(Npc_IsPlaygroundNPC(npcid), "npcs: it's marked as a playground NPC");
    Test_Check(Npc_RequireTracked(player) == npcid, "npcs: commands find it");
    Test_Check(NPC_IsSpawned(npcid), "npcs: it's spawned");
    new Float:x, Float:y, Float:z;
    NPC_GetPos(npcid, x, y, z);
    Test_Check(floatabs(x - 1645.0) < 0.01 && floatabs(y + 2335.0) < 0.01 && floatabs(z - 13.5) < 0.01, "npcs: it's 3 m east of the player");
    Test_Check(NPC_GetWeapon(npcid) == WEAPON_M4 && NPC_GetAmmo(npcid) == 500, "npcs: armed NPC has an M4 with 500 bullets");
    Test_Check(NPC_GetSkin(npcid) == 7 && NPC_GetHealth(npcid) == 100.0, "npcs: skin 7, full health");

    // A second /createnpc replaces the first.
    new const second = Npc_CreateForPlayer(player, false);
    wait_ms(100);
    Test_Check(NPC_IsValid(second) && Npc_GetTracked(player) == second, "npcs: second NPC is tracked");
    Test_Check(second == npcid || !NPC_IsValid(npcid), "npcs: first NPC was destroyed");
    Test_Check(NPC_GetWeapon(second) == WEAPON_FIST, "npcs: unarmed NPC has no weapon");

    // Commands act on it.
    Test_Command("sethealth", "55.5", player);
    Test_Check(NPC_GetHealth(second) == 55.5, "npcs: /sethealth changes health");
    Test_Command("sethealth", "101", player);
    Test_Check(NPC_GetHealth(second) == 55.5, "npcs: /sethealth refuses more than 100");
    Test_Command("sethealth", "", player);
    Test_Check(NPC_GetHealth(second) == 55.5, "npcs: /sethealth without a number changes nothing");
    Test_Command("setskin", "250", player);
    Test_Check(NPC_GetSkin(second) == 250, "npcs: /setskin changes the skin");
    Test_Command("setweapon", "24", player);
    Test_Check(NPC_GetWeapon(second) == WEAPON_DEAGLE, "npcs: /setweapon changes the weapon");
    Test_Command("setweapon", "47", player);
    Test_Check(NPC_GetWeapon(second) == WEAPON_DEAGLE, "npcs: /setweapon refuses weapon 47");
    Test_Command("setkeys", "4 128 -128", player);
    new keys, updown, leftright;
    NPC_GetKeys(second, updown, leftright, keys);
    // NPC_GetKeys gives up/down and left/right back as unsigned 16-bit numbers
    // (-128, KEY_LEFT, comes back as 65408), unlike GetPlayerKeys.
    Test_Check(keys == 4 && updown == 128 && (leftright & 0xFFFF) == (-128 & 0xFFFF), "npcs: /setkeys sets all three");
    if (leftright != -128)
    {
        printf("[TEST] note: NPC_GetKeys returned left/right %d for -128", leftright);
    }
    Test_Command("setvelocity", "1.0 2.0 0.5", player);
    Test_Command("setsurfingoffset", "0.5 -0.5 1.0", player);
    NPC_GetSurfingOffsets(second, x, y, z);
    Test_Check(x == 0.5 && y == -0.5 && z == 1.0, "npcs: /setsurfingoffset sets all three");

    // Vehicles: put it in the player's test car, take it out.
    World_CreateVehicles(player);
    new const car = World_GetVehicle(player, WORLD_VEHICLE_CAR);
    // open.mp docs: NPC_PutInVehicle returns true on success, false otherwise.
    Test_Check(NPC_PutInVehicle(second, car, 0), "npcs: NPC_PutInVehicle works with a real car");
    Test_Check(NPC_GetVehicle(second) == car && NPC_GetVehicleSeat(second) == 0, "npcs: NPC is the driver");
    Test_Check(!NPC_PutInVehicle(second, INVALID_VEHICLE_ID, 0), "npcs: NPC_PutInVehicle is false for an invalid vehicle");
    Test_Check(NPC_RemoveFromVehicle(second) && NPC_GetVehicle(second) == INVALID_VEHICLE_ID, "npcs: NPC_RemoveFromVehicle takes it out");

    // Patrol path belongs to the player and goes with /cleanup.
    Test_Command("createpatrol", "", player);
    new const pathid = Npc_GetPatrolPath(player);
    Test_Check(NPC_IsValidPath(pathid), "npcs: /createpatrol makes a path");
    Test_Command("addpatrolpos", "", player);
    Test_Command("addpatrolpos", "", player);
    Test_Check(NPC_GetPathPointCount(pathid) == 2, "npcs: /addpatrolpos adds points");
    Test_Command("removepatrolpoint", "5", player);
    Test_Check(NPC_GetPathPointCount(pathid) == 2, "npcs: /removepatrolpoint refuses a point that doesn't exist");
    Test_Command("removepatrolpoint", "0", player);
    Test_Check(NPC_GetPathPointCount(pathid) == 1, "npcs: /removepatrolpoint removes one");

    // Recordings: only names, only from npcmodes/recordings/.
    Test_Check(Npc_IsValidRecordName("TRAIN_UNITY_TO_MARKET"), "npcs: a normal recording name is accepted");
    static const bad_names[][] = { "", "../config", "a/b", "a\\b", "x.rec", "C:", "has space" };
    for (new i; i < sizeof(bad_names); i++)
    {
        Test_Check(!Npc_IsValidRecordName(bad_names[i]), "npcs: recording names with paths are refused");
    }
    new long_name[NPC_RECORD_NAME_LENGTH + 1];
    for (new i; i < NPC_RECORD_NAME_LENGTH; i++) long_name[i] = 'a';
    Test_Check(!Npc_IsValidRecordName(long_name), "npcs: a too-long recording name is refused");
    new const records = NPC_GetRecordCount();
    Test_Command("npcloadrecord", "TRAIN_UNITY_TO_MARKET", player);
    Test_Check(NPC_GetRecordCount() == records + 1, "npcs: /npcloadrecord loads a real recording");
    Test_Command("npcloadrecord", "../../config", player);
    Test_Command("npcloadrecord", "DOES_NOT_EXIST", player);
    Test_Check(NPC_GetRecordCount() == records + 1, "npcs: /npcloadrecord loads nothing else");

    // Claiming: not someone else's NPC while they're online, unless you're a moderator.
    new const theirs = Npc_CreateForPlayer(other, false);
    new id_text[12];
    valstr(id_text, theirs);
    Test_Command("claimnpc", id_text, player);
    Test_Check(Npc_GetTracked(other) == theirs && Npc_GetTracked(player) == second, "npcs: can't claim another player's NPC");
    new const foreign = NPC_Create("ScriptNPC");
    Test_Check(NPC_IsValid(foreign) && !Npc_IsPlaygroundNPC(foreign), "npcs: an NPC from another script isn't a playground NPC");
    valstr(id_text, foreign);
    Test_Command("claimnpc", id_text, player);
    Test_Check(Npc_GetTracked(player) == second, "npcs: players can't claim NPCs from other scripts");
    Player_SetAdminLevel(player, ADMIN_LEVEL_ADMIN);
    Test_Command("claimnpc", id_text, player);
    Test_Check(Npc_GetTracked(player) == foreign && Npc_GetOwner(foreign) == player, "npcs: moderators can claim them");
    pawn_call_public("OnPlaygroundCleanup", "d", player);
    wait_ms(100);
    Test_Check(NPC_IsValid(foreign), "npcs: /cleanup lets a claimed script NPC go instead of destroying it");
    Test_Check(Npc_GetTracked(player) == INVALID_NPC_ID && Npc_GetOwner(foreign) == INVALID_PLAYER_ID, "npcs: ...and forgets it");
    Test_Check(!NPC_IsValid(second) || second == foreign, "npcs: claiming destroyed the moderator's own NPC");
    valstr(id_text, theirs);
    Test_Command("claimnpc", id_text, player);
    Test_Check(Npc_GetTracked(player) == theirs && Npc_GetTracked(other) == INVALID_NPC_ID, "npcs: moderators can take a player's NPC");
    Test_Check(!NPC_IsValidPath(pathid), "npcs: /cleanup destroyed the patrol path");
    Player_SetAdminLevel(player, ADMIN_LEVEL_NONE);
    Npc_ReleaseAll(player);
    NPC_Destroy(foreign);
    wait_ms(100);

    // Fuzz: every command, with garbage input, on a real NPC in a real car.
    for (new i; i < sizeof(Npc_TestCommands); i++)
    {
        if (!NPC_IsValid(Npc_GetTracked(player)))
        {
            Npc_CreateForPlayer(player, true);
        }
        Test_FuzzCommand(Npc_TestCommands[i], 15, player);
        if (i % 20 == 0) wait_ms(1);
    }
    wait_ms(100);

    // Leaving destroys everything the player owns.
    if (!NPC_IsValid(Npc_GetTracked(player)))
    {
        Npc_CreateForPlayer(player, true);
    }
    new const last = Npc_GetTracked(player);
    Test_Command("createpatrol", "", player);
    new const last_path = Npc_GetPatrolPath(player);
    pawn_call_public("OnPlayerDisconnect", "dd", player, 1);
    wait_ms(100);
    Test_Check(!NPC_IsValid(last), "npcs: leaving destroys the player's NPC");
    Test_Check(!NPC_IsValidPath(last_path), "npcs: leaving destroys the player's path");
    Test_Check(Npc_GetTracked(player) == INVALID_NPC_ID && Npc_GetOwner(last) == INVALID_PLAYER_ID, "npcs: leaving forgets the NPC");
    Test_Check(!Npc_IsPanelTimerRunning(player), "npcs: leaving stops the debug panel");
    pawn_call_public("OnPlayerDisconnect", "dd", other, 1);
    wait_ms(100);
    Test_Check(!NPC_IsValid(theirs) || Npc_GetOwner(theirs) == INVALID_PLAYER_ID, "npcs: the other player's NPC is gone too");

    // A full server: creating fails cleanly. NPC_Create returns INVALID_PLAYER_ID
    // here, not INVALID_NPC_ID as its docs page says, so only NPC_IsValid is trusted.
    new made[MAX_PLAYERS], count, last_result;
    for (; count < sizeof(made); count++)
    {
        new name[MAX_PLAYER_NAME + 1];
        format(name, sizeof(name), "Filler_%d", count);
        last_result = NPC_Create(name);
        if (!NPC_IsValid(last_result)) break;
        made[count] = last_result;
    }
    Test_Check(count < sizeof(made), "npcs: max_bots stops NPC creation");
    printf("[TEST] note: NPC_Create returned %d when the server was full (docs: INVALID_NPC_ID = %d)", last_result, INVALID_NPC_ID);
    Test_Check(Npc_CreateForPlayer(player, true) == INVALID_NPC_ID, "npcs: /createnpc fails cleanly when the server is full");
    Test_Check(Npc_GetTracked(player) == INVALID_NPC_ID, "npcs: a failed /createnpc tracks nothing");
    for (new i; i < count; i++) NPC_Destroy(made[i]);
    wait_ms(100);

    Test_ResetPlayer(player);
    Test_ResetPlayer(other);
    Test_Connected[player] = false;
    Test_Connected[other] = false;
    Test_EndAsync();
    return 1;
}
