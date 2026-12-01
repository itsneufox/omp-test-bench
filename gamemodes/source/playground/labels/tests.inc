/*
    !        neufox's OMP Test Bench: Labels Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every 3D text label native against its open.mp docs
             page. Global labels are real in the test server; player labels
             need a real player, so they go on an NPC. Simulated player 31
             runs the commands (other modules use the low IDs).
*/

// The deprecated spellings are the same natives, but calling them by name is
// warning 234 (an error with -E). This calls them straight through SYSREQ.
#define LABELS_LEGACY1:%0(%1) __emit(push.s %1, push.c 4, sysreq.c %0, stack 8)
#define LABELS_LEGACY2:%0(%1,%2) __emit(push.s %2, push.s %1, push.c 8, sysreq.c %0, stack 12)
#define LABELS_LEGACY3:%0(%1,%2,%3) __emit(push.s %3, push.s %2, push.s %1, push.c 12, sysreq.c %0, stack 16)
#define LABELS_LEGACY4:%0(%1,%2,%3,%4) __emit(push.s %4, push.s %3, push.s %2, push.s %1, push.c 16, sysreq.c %0, stack 20)

static stock LabelsTest_Color(Text3D:labelid)
{
    return LABELS_LEGACY1:Get3DTextLabelColor(labelid);
}

static stock LabelsTest_PlayerColor(playerid, PlayerText3D:labelid)
{
    return LABELS_LEGACY2:GetPlayer3DTextLabelColor(playerid, labelid);
}

static stock Float:LabelsTest_PlayerDrawDist(playerid, PlayerText3D:labelid)
{
    return Float:LABELS_LEGACY2:GetPlayer3DTextLabelDrawDist(playerid, labelid);
}

static stock bool:LabelsTest_SetPlayerDrawDist(playerid, PlayerText3D:labelid, Float:distance)
{
    return bool:LABELS_LEGACY3:SetPlayer3DTextLabelDrawDist(playerid, labelid, distance);
}

static stock LabelsTest_PlayerVirtualW(playerid, PlayerText3D:labelid)
{
    return LABELS_LEGACY2:GetPlayer3DTextLabelVirtualW(playerid, labelid);
}

static stock bool:LabelsTest_PlayerAttached(playerid, PlayerText3D:labelid, &parent_player, &parent_vehicle)
{
    return bool:LABELS_LEGACY4:GetPlayer3DTextLabelAttached(playerid, labelid, parent_player, parent_vehicle);
}

static stock bool:LabelsTest_Near(const Float:a, const Float:b)
{
    return floatabs(a - b) < 0.001;
}

static stock LabelsTest_Global(const npcid, const vehicleid)
{
    // Create3DTextLabel formats its text like format().
    new const Text3D:labelid = Create3DTextLabel("Hello %d", 0x11223344, 1.0, 2.0, 3.0, 25.0, 7, true, 42);
    Test_Check(labelid != INVALID_3DTEXT_ID, "labels: Create3DTextLabel returns an ID");
    Test_Check(IsValid3DTextLabel(labelid), "labels: IsValid3DTextLabel is true for a new label");

    new text[64], Float:x, Float:y, Float:z, parent_player = -1, parent_vehicle = -1;
    Test_Check(Get3DTextLabelText(labelid, text) && !strcmp(text, "Hello 42"), "labels: Get3DTextLabelText gives the formatted text");
    Test_Check(Get3DTextLabelColour(labelid) == 0x11223344, "labels: Get3DTextLabelColour gives the RGBA colour");
    Test_Check(LabelsTest_Color(labelid) == 0x11223344, "labels: Get3DTextLabelColor (deprecated) gives the same colour");
    Test_Check(Get3DTextLabelPos(labelid, x, y, z) && x == 1.0 && y == 2.0 && z == 3.0, "labels: Get3DTextLabelPos gives the position");
    Test_Check(Get3DTextLabelDrawDistance(labelid) == 25.0, "labels: Get3DTextLabelDrawDistance gives the draw distance");
    Test_Check(Get3DTextLabelLOS(labelid), "labels: Get3DTextLabelLOS gives testLOS");
    Test_Check(Get3DTextLabelVirtualWorld(labelid) == 7, "labels: Get3DTextLabelVirtualWorld gives the world");
    Test_Check(Get3DTextLabelAttachedData(labelid, parent_player, parent_vehicle) && parent_player == INVALID_PLAYER_ID && parent_vehicle == INVALID_VEHICLE_ID,
        "labels: Get3DTextLabelAttachedData is INVALID_PLAYER_ID/INVALID_VEHICLE_ID when not attached");

    // Setters, then the getters again.
    Test_Check(Update3DTextLabelText(labelid, 0xAABBCCDD, "New %s", "text"), "labels: Update3DTextLabelText succeeds");
    Test_Check(Get3DTextLabelText(labelid, text) && !strcmp(text, "New text") && Get3DTextLabelColour(labelid) == 0xAABBCCDD, "labels: Update3DTextLabelText changes text and colour");
    Test_Check(Set3DTextLabelDrawDistance(labelid, 50.5), "labels: Set3DTextLabelDrawDistance returns true");
    Test_Check(Get3DTextLabelDrawDistance(labelid) == 50.5, "labels: Set3DTextLabelDrawDistance round trip");
    Test_Check(Set3DTextLabelLOS(labelid, false) && !Get3DTextLabelLOS(labelid), "labels: Set3DTextLabelLOS round trip");
    Test_Check(Set3DTextLabelVirtualWorld(labelid, 3) && Get3DTextLabelVirtualWorld(labelid) == 3, "labels: Set3DTextLabelVirtualWorld round trip");
    Test_Check(Set3DTextLabelVirtualWorld(labelid, -1) && Get3DTextLabelVirtualWorld(labelid) == -1, "labels: virtual world -1 (all worlds) round trip");

    // Nothing has had a tick to stream it in, and players outside the pool never see it.
    Test_Check(!Is3DTextLabelStreamedIn(INVALID_PLAYER_ID, labelid), "labels: Is3DTextLabelStreamedIn is false for an invalid player");
    Test_Check(!Is3DTextLabelStreamedIn(0, labelid), "labels: Is3DTextLabelStreamedIn is false for a simulated player");
    Test_Check(!Is3DTextLabelStreamedIn(npcid, INVALID_3DTEXT_ID), "labels: Is3DTextLabelStreamedIn is false for an invalid label");

    // Attaching to a player, then a vehicle.
    Test_Check(Attach3DTextLabelToPlayer(labelid, npcid, 0.0, 0.0, 1.0), "labels: Attach3DTextLabelToPlayer succeeds on an NPC");
    Get3DTextLabelAttachedData(labelid, parent_player, parent_vehicle);
    Test_Check(parent_player == npcid && parent_vehicle == INVALID_VEHICLE_ID, "labels: attached data names the player");
    Test_Check(Get3DTextLabelPos(labelid, x, y, z) && LabelsTest_Near(z, 1.0), "labels: an attached label's position is the offset");
    Test_Check(!Attach3DTextLabelToPlayer(labelid, INVALID_PLAYER_ID, 0.0, 0.0, 1.0), "labels: Attach3DTextLabelToPlayer is false for an invalid player");
    Test_Check(!Attach3DTextLabelToPlayer(labelid, 0, 0.0, 0.0, 1.0), "labels: Attach3DTextLabelToPlayer is false for a simulated player");
    Test_Check(!Attach3DTextLabelToPlayer(INVALID_3DTEXT_ID, npcid, 0.0, 0.0, 1.0), "labels: Attach3DTextLabelToPlayer is false for an invalid label");
    if (vehicleid != INVALID_VEHICLE_ID)
    {
        // docs: "does not return any specific values"; open.mp returns true.
        Test_Check(Attach3DTextLabelToVehicle(labelid, vehicleid, 0.0, 0.0, 2.0), "labels: Attach3DTextLabelToVehicle succeeds");
        Get3DTextLabelAttachedData(labelid, parent_player, parent_vehicle);
        // docs don't say; open.mp 1.6.7 keeps the old player in the attached data too.
        Test_Check(parent_vehicle == vehicleid && parent_player == npcid, "labels: attached data names the vehicle (the player stays)");
    }
    Test_Check(!Attach3DTextLabelToVehicle(labelid, INVALID_VEHICLE_ID, 0.0, 0.0, 2.0), "labels: Attach3DTextLabelToVehicle is false for an invalid vehicle");
    Test_Check(!Attach3DTextLabelToVehicle(INVALID_3DTEXT_ID, vehicleid, 0.0, 0.0, 2.0), "labels: Attach3DTextLabelToVehicle is false for an invalid label");

    // Deleting.
    Test_Check(Delete3DTextLabel(labelid), "labels: Delete3DTextLabel is true for a label");
    Test_Check(!IsValid3DTextLabel(labelid), "labels: IsValid3DTextLabel is false after deleting");
    Test_Check(!Delete3DTextLabel(labelid), "labels: Delete3DTextLabel is false the second time");

    // Every function on invalid IDs (deleted, INVALID_3DTEXT_ID, out of range).
    // The docs don't give failure values for the getters: these are open.mp's.
    new const Text3D:bad_ids[] = { INVALID_3DTEXT_ID, Text3D:-1, Text3D:1024, Text3D:cellmax };
    for (new i; i < sizeof(bad_ids); i++)
    {
        new const Text3D:bad = bad_ids[i];
        text = "unchanged";
        Test_Check(!IsValid3DTextLabel(bad), "labels: IsValid3DTextLabel is false for a bad ID");
        Test_Check(!Delete3DTextLabel(bad), "labels: Delete3DTextLabel is false for a bad ID");
        Test_Check(!Get3DTextLabelText(bad, text) && !strcmp(text, "unchanged"), "labels: Get3DTextLabelText is false (text untouched) for a bad ID");
        Test_Check(Get3DTextLabelColour(bad) == 0, "labels: Get3DTextLabelColour is 0 for a bad ID");
        Test_Check(!Get3DTextLabelPos(bad, x, y, z), "labels: Get3DTextLabelPos is false for a bad ID");
        Test_Check(Get3DTextLabelDrawDistance(bad) == 0.0, "labels: Get3DTextLabelDrawDistance is 0.0 for a bad ID");
        Test_Check(!Set3DTextLabelDrawDistance(bad, 10.0), "labels: Set3DTextLabelDrawDistance is false for a bad ID");
        Test_Check(!Get3DTextLabelLOS(bad) && !Set3DTextLabelLOS(bad, true), "labels: Get/Set3DTextLabelLOS are false for a bad ID");
        Test_Check(Get3DTextLabelVirtualWorld(bad) == 0 && !Set3DTextLabelVirtualWorld(bad, 1), "labels: Get/Set3DTextLabelVirtualWorld fail for a bad ID");
        Test_Check(!Get3DTextLabelAttachedData(bad, parent_player, parent_vehicle), "labels: Get3DTextLabelAttachedData is false for a bad ID");
        Test_Check(!Update3DTextLabelText(bad, -1, "x"), "labels: Update3DTextLabelText is false for a bad ID");
    }

    // docs: INVALID_3DTEXT_ID once MAX_3DTEXT_GLOBAL labels exist.
    new Text3D:made[_:MAX_3DTEXT_GLOBAL + 1], count;
    for (; count < sizeof(made); count++)
    {
        made[count] = Create3DTextLabel("fill", -1, 0.0, 0.0, 0.0, 1.0, 0);
        if (made[count] == INVALID_3DTEXT_ID)
        {
            break;
        }
    }
    Test_Check(0 < count <= _:MAX_3DTEXT_GLOBAL && count < sizeof(made) && made[count] == INVALID_3DTEXT_ID, "labels: Create3DTextLabel returns INVALID_3DTEXT_ID when the pool is full");
    for (new i; i < count; i++)
    {
        Delete3DTextLabel(made[i]);
    }
    Test_Check(count == 0 || !IsValid3DTextLabel(made[0]), "labels: the filler labels are gone");
    return 1;
}

static stock LabelsTest_Player(const npcid, const vehicleid)
{
    new const PlayerText3D:labelid = CreatePlayer3DTextLabel(npcid, "P %d", 0x10203040, 4.0, 5.0, 6.0, 40.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, true, 5);
    Test_Check(labelid != INVALID_PLAYER_3DTEXT_ID, "labels: CreatePlayer3DTextLabel returns an ID for an NPC");
    Test_Check(IsValidPlayer3DTextLabel(npcid, labelid), "labels: IsValidPlayer3DTextLabel is true for it");
    Test_Check(!IsValidPlayer3DTextLabel(0, labelid) && !IsValidPlayer3DTextLabel(INVALID_PLAYER_ID, labelid), "labels: IsValidPlayer3DTextLabel is false for other players");

    new text[64], Float:x, Float:y, Float:z, parent_player = -1, parent_vehicle = -1;
    Test_Check(GetPlayer3DTextLabelText(npcid, labelid, text) && !strcmp(text, "P 5"), "labels: GetPlayer3DTextLabelText gives the formatted text");
    Test_Check(GetPlayer3DTextLabelColour(npcid, labelid) == 0x10203040, "labels: GetPlayer3DTextLabelColour gives the colour");
    Test_Check(LabelsTest_PlayerColor(npcid, labelid) == 0x10203040, "labels: GetPlayer3DTextLabelColor (deprecated) gives the same colour");
    Test_Check(GetPlayer3DTextLabelPos(npcid, labelid, x, y, z) && x == 4.0 && y == 5.0 && z == 6.0, "labels: GetPlayer3DTextLabelPos gives the position");
    Test_Check(GetPlayer3DTextLabelDrawDistance(npcid, labelid) == 40.0, "labels: GetPlayer3DTextLabelDrawDistance gives the draw distance");
    Test_Check(LabelsTest_PlayerDrawDist(npcid, labelid) == 40.0, "labels: GetPlayer3DTextLabelDrawDist (deprecated) gives the same");
    Test_Check(GetPlayer3DTextLabelLOS(npcid, labelid), "labels: GetPlayer3DTextLabelLOS gives testLOS");
    Test_Check(GetPlayer3DTextLabelAttachedData(npcid, labelid, parent_player, parent_vehicle) && parent_player == INVALID_PLAYER_ID && parent_vehicle == INVALID_VEHICLE_ID,
        "labels: GetPlayer3DTextLabelAttachedData is invalid/invalid when not attached");

    // docs: "the player's 3D text label virtual world id"; open.mp 1.6.7 has
    // no world for player labels and returns the player's world instead.
    NPC_SetVirtualWorld(npcid, 9);
    Test_Check(GetPlayer3DTextLabelVirtualWorld(npcid, labelid) == 9, "labels: GetPlayer3DTextLabelVirtualWorld gives the player's world");
    Test_Check(LabelsTest_PlayerVirtualW(npcid, labelid) == 9, "labels: GetPlayer3DTextLabelVirtualW (deprecated) gives the same");
    NPC_SetVirtualWorld(npcid, 0);
    Test_Check(GetPlayer3DTextLabelVirtualWorld(npcid, labelid) == 0, "labels: ... and follows the player's world back to 0");

    Test_Check(UpdatePlayer3DTextLabelText(npcid, labelid, 0x55667788, "Q %s", "r"), "labels: UpdatePlayer3DTextLabelText succeeds");
    Test_Check(GetPlayer3DTextLabelText(npcid, labelid, text) && !strcmp(text, "Q r") && GetPlayer3DTextLabelColour(npcid, labelid) == 0x55667788, "labels: UpdatePlayer3DTextLabelText changes text and colour");
    Test_Check(SetPlayer3DTextLabelDrawDistance(npcid, labelid, 12.5) && GetPlayer3DTextLabelDrawDistance(npcid, labelid) == 12.5, "labels: SetPlayer3DTextLabelDrawDistance round trip");
    Test_Check(LabelsTest_SetPlayerDrawDist(npcid, labelid, 13.5) && GetPlayer3DTextLabelDrawDistance(npcid, labelid) == 13.5, "labels: SetPlayer3DTextLabelDrawDist (deprecated) round trip");
    Test_Check(SetPlayer3DTextLabelLOS(npcid, labelid, false) && !GetPlayer3DTextLabelLOS(npcid, labelid), "labels: SetPlayer3DTextLabelLOS round trip");

    // Attached at creation: to a player, then to a vehicle.
    new const PlayerText3D:on_player = CreatePlayer3DTextLabel(npcid, "on player", -1, 0.0, 0.0, 1.0, 10.0, npcid);
    Test_Check(on_player != INVALID_PLAYER_3DTEXT_ID, "labels: CreatePlayer3DTextLabel attached to a player");
    Test_Check(GetPlayer3DTextLabelAttachedData(npcid, on_player, parent_player, parent_vehicle) && parent_player == npcid && parent_vehicle == INVALID_VEHICLE_ID, "labels: its attached data names the player");
    parent_player = -1;
    Test_Check(LabelsTest_PlayerAttached(npcid, on_player, parent_player, parent_vehicle) && parent_player == npcid, "labels: GetPlayer3DTextLabelAttached (deprecated) gives the same");
    Test_Check(DeletePlayer3DTextLabel(npcid, on_player), "labels: DeletePlayer3DTextLabel deletes it");
    if (vehicleid != INVALID_VEHICLE_ID)
    {
        new const PlayerText3D:on_vehicle = CreatePlayer3DTextLabel(npcid, "on vehicle", -1, 0.0, 0.0, 1.0, 10.0, INVALID_PLAYER_ID, vehicleid);
        Test_Check(on_vehicle != INVALID_PLAYER_3DTEXT_ID, "labels: CreatePlayer3DTextLabel attached to a vehicle");
        Test_Check(GetPlayer3DTextLabelAttachedData(npcid, on_vehicle, parent_player, parent_vehicle) && parent_vehicle == vehicleid && parent_player == INVALID_PLAYER_ID, "labels: its attached data names the vehicle");
        DeletePlayer3DTextLabel(npcid, on_vehicle);
    }

    Test_Check(!DeletePlayer3DTextLabel(0, labelid), "labels: DeletePlayer3DTextLabel is false for another player");
    Test_Check(DeletePlayer3DTextLabel(npcid, labelid), "labels: DeletePlayer3DTextLabel is true for the label");
    Test_Check(!IsValidPlayer3DTextLabel(npcid, labelid), "labels: IsValidPlayer3DTextLabel is false after deleting");
    Test_Check(!DeletePlayer3DTextLabel(npcid, labelid), "labels: DeletePlayer3DTextLabel is false the second time");

    // docs: INVALID_3DTEXT_ID when it can't be made. A simulated player isn't in the pool.
    Test_Check(CreatePlayer3DTextLabel(0, "x", -1, 0.0, 0.0, 0.0, 10.0) == PlayerText3D:INVALID_3DTEXT_ID, "labels: CreatePlayer3DTextLabel fails for a player outside the pool");
    Test_Check(CreatePlayer3DTextLabel(INVALID_PLAYER_ID, "x", -1, 0.0, 0.0, 0.0, 10.0) == PlayerText3D:INVALID_3DTEXT_ID, "labels: CreatePlayer3DTextLabel fails for INVALID_PLAYER_ID");

    new PlayerText3D:bad_ids[] = { INVALID_PLAYER_3DTEXT_ID, PlayerText3D:-1, PlayerText3D:1024, INVALID_PLAYER_3DTEXT_ID };
    bad_ids[3] = labelid; // deleted above
    for (new i; i < sizeof(bad_ids); i++)
    {
        new const PlayerText3D:bad = bad_ids[i];
        text = "unchanged";
        Test_Check(!IsValidPlayer3DTextLabel(npcid, bad), "labels: IsValidPlayer3DTextLabel is false for a bad ID");
        Test_Check(!GetPlayer3DTextLabelText(npcid, bad, text) && !strcmp(text, "unchanged"), "labels: GetPlayer3DTextLabelText is false for a bad ID");
        Test_Check(GetPlayer3DTextLabelColour(npcid, bad) == 0, "labels: GetPlayer3DTextLabelColour is 0 for a bad ID");
        Test_Check(!GetPlayer3DTextLabelPos(npcid, bad, x, y, z), "labels: GetPlayer3DTextLabelPos is false for a bad ID");
        Test_Check(GetPlayer3DTextLabelDrawDistance(npcid, bad) == 0.0 && !SetPlayer3DTextLabelDrawDistance(npcid, bad, 1.0), "labels: player label draw distance fails for a bad ID");
        Test_Check(!GetPlayer3DTextLabelLOS(npcid, bad) && !SetPlayer3DTextLabelLOS(npcid, bad, true), "labels: player label LOS fails for a bad ID");
        Test_Check(GetPlayer3DTextLabelVirtualWorld(npcid, bad) == 0, "labels: GetPlayer3DTextLabelVirtualWorld is 0 for a bad ID");
        Test_Check(!GetPlayer3DTextLabelAttachedData(npcid, bad, parent_player, parent_vehicle), "labels: GetPlayer3DTextLabelAttachedData is false for a bad ID");
        Test_Check(!UpdatePlayer3DTextLabelText(npcid, bad, -1, "x"), "labels: UpdatePlayer3DTextLabelText is false for a bad ID");
        Test_Check(!DeletePlayer3DTextLabel(npcid, bad), "labels: DeletePlayer3DTextLabel is false for a bad ID");
    }
    return 1;
}

static stock LabelsTest_Api(const player, const npcid)
{
    Test_Check(Labels_CountGlobal(player) == 0 && Labels_CountPlayer(player) == 0, "labels: a player starts with no labels");
    for (new i; i < LABELS_MAX_PER_PLAYER; i++)
    {
        Test_Check(Labels_CreateGlobal(player, "api", -1, 0.0, 0.0, 0.0, 10.0, 0, false) == i, "labels: Labels_CreateGlobal fills the next slot");
    }
    Test_Check(Labels_CreateGlobal(player, "api", -1, 0.0, 0.0, 0.0, 10.0, 0, false) == -1, "labels: no more than LABELS_MAX_PER_PLAYER global labels");
    new const Text3D:first = Labels_GetGlobal(player, 0);
    Test_Check(Labels_DestroyGlobal(player, 0) && !IsValid3DTextLabel(first) && Labels_CountGlobal(player) == LABELS_MAX_PER_PLAYER - 1, "labels: Labels_DestroyGlobal deletes one");
    Test_Check(!Labels_DestroyGlobal(player, 0), "labels: an empty slot can't be destroyed");
    Test_Check(Labels_CreateGlobal(player, "again", -1, 0.0, 0.0, 0.0, 10.0, 0, false) == 0, "labels: the freed slot is reused");

    // Player labels need a real player: the NPC owns them here.
    Test_Check(Labels_CreatePlayer(player, "x", -1, 0.0, 0.0, 0.0, 10.0) == -1 && Labels_CountPlayer(player) == 0, "labels: no player label for a player outside the pool");
    Test_Check(Labels_CreatePlayer(npcid, "npc", -1, 0.0, 0.0, 0.0, 10.0) == 0, "labels: Labels_CreatePlayer for the NPC");
    new const PlayerText3D:npc_label = Labels_GetPlayer(npcid, 0);
    Test_Check(IsValidPlayer3DTextLabel(npcid, npc_label), "labels: the NPC's player label is real");

    // Bad IDs and slots never index out of bounds.
    new const bad_players[] = { -1, MAX_PLAYERS, cellmin, cellmax };
    for (new i; i < sizeof(bad_players); i++)
    {
        Test_Check(Labels_CreateGlobal(bad_players[i], "x", -1, 0.0, 0.0, 0.0, 1.0, 0, false) == -1, "labels: bad player ID can't create");
        Test_Check(Labels_CreatePlayer(bad_players[i], "x", -1, 0.0, 0.0, 0.0, 1.0) == -1, "labels: bad player ID can't create a player label");
        Test_Check(Labels_GetGlobal(bad_players[i], 0) == INVALID_3DTEXT_ID && Labels_GetPlayer(bad_players[i], 0) == INVALID_PLAYER_3DTEXT_ID, "labels: bad player ID has no labels");
        Test_Check(Labels_ReleaseAll(bad_players[i]) == 0 && Labels_ResetPlayer(bad_players[i]) == 0, "labels: bad player ID releases nothing");
    }
    Test_Check(Labels_GetGlobal(player, -1) == INVALID_3DTEXT_ID && Labels_GetGlobal(player, LABELS_MAX_PER_PLAYER) == INVALID_3DTEXT_ID, "labels: bad slot has no label");
    Test_Check(!Labels_DestroyGlobal(player, -1) && !Labels_DestroyPlayer(player, LABELS_MAX_PER_PLAYER), "labels: bad slot can't be destroyed");

    // /cleanup and leaving delete everything (OnPlaygroundCleanup).
    new const Text3D:last = Labels_GetGlobal(player, LABELS_MAX_PER_PLAYER - 1);
    pawn_call_public("OnPlaygroundCleanup", "d", player);
    Test_Check(Labels_CountGlobal(player) == 0 && !IsValid3DTextLabel(last), "labels: OnPlaygroundCleanup deletes the player's labels");
    Test_Check(Labels_ReleaseAll(npcid) == 1 && !IsValidPlayer3DTextLabel(npcid, npc_label), "labels: Labels_ReleaseAll deletes player labels");
    return 1;
}

static stock LabelsTest_Commands(const player, const npcid)
{
    new text[LABELS_MAX_TEXT];
    // The text is never used as a format string.
    Test_Command("labelcreate", "50%% off %s %d", player);
    new const Text3D:labelid = Labels_GetGlobal(player, 0);
    Test_Check(IsValid3DTextLabel(labelid), "labels: /labelcreate makes a label");
    Get3DTextLabelText(labelid, text);
    Test_Check(!strcmp(text, "50%% off %s %d"), "labels: /labelcreate keeps % in the text");
    Test_Check(Get3DTextLabelColour(labelid) == LABELS_DEFAULT_COLOUR && Get3DTextLabelDrawDistance(labelid) == LABELS_DEFAULT_DRAW_DIST, "labels: /labelcreate uses the default colour and distance");
    new Float:x, Float:y, Float:z;
    Get3DTextLabelPos(labelid, x, y, z);
    Test_Check(x == 1642.0 && y == -2335.0 && LabelsTest_Near(z, 14.0), "labels: /labelcreate puts it above the player");

    Test_Command("labeltext", "1 FF0000FF red %s", player);
    Get3DTextLabelText(labelid, text);
    Test_Check(!strcmp(text, "red %s") && Get3DTextLabelColour(labelid) == 0xFF0000FF, "labels: /labeltext changes text and colour");
    Test_Command("labeltext", "2 FF0000FF nothing there", player);
    Test_Check(Labels_GetGlobal(player, 1) == INVALID_3DTEXT_ID, "labels: /labeltext on an empty slot does nothing");
    Test_Command("labeldrawdist", "1 75.5", player);
    Test_Check(Get3DTextLabelDrawDistance(labelid) == 75.5, "labels: /labeldrawdist sets it");
    Test_Command("labeldrawdist", "1 301", player);
    Test_Check(Get3DTextLabelDrawDistance(labelid) == 75.5, "labels: /labeldrawdist refuses over the maximum");
    Test_Command("labellos", "1 1", player);
    Test_Check(Get3DTextLabelLOS(labelid), "labels: /labellos 1 turns it on");
    Test_Command("labellos", "1 2", player);
    Test_Check(Get3DTextLabelLOS(labelid), "labels: /labellos refuses 2");
    Test_Command("labelworld", "1 4", player);
    Test_Check(Get3DTextLabelVirtualWorld(labelid) == 4, "labels: /labelworld sets it");

    // /labelattach npc uses the player's tracked NPC from the NPC module.
    new parent_player, parent_vehicle;
    Test_Command("labelattach", "1 me", player);
    Get3DTextLabelAttachedData(labelid, parent_player, parent_vehicle);
    Test_Check(parent_player == INVALID_PLAYER_ID, "labels: /labelattach me fails for a player outside the pool");
    Npc_SetTracked(player, npcid);
    Test_Command("labelattach", "1 npc 1.5", player);
    Npc_SetTracked(player, INVALID_NPC_ID);
    Get3DTextLabelAttachedData(labelid, parent_player, parent_vehicle);
    Test_Check(parent_player == npcid, "labels: /labelattach npc attaches to the player's NPC");
    Test_Check(Get3DTextLabelPos(labelid, x, y, z) && LabelsTest_Near(z, 1.5), "labels: /labelattach uses the z offset");
    Test_Command("labelattach", "1 npc 11", player);
    Test_Check(Get3DTextLabelPos(labelid, x, y, z) && LabelsTest_Near(z, 1.5), "labels: /labelattach refuses an offset over 10");

    Test_Command("labeldelete", "1", player);
    Test_Check(!IsValid3DTextLabel(labelid) && Labels_CountGlobal(player) == 0, "labels: /labeldelete deletes it");

    for (new i; i <= LABELS_MAX_PER_PLAYER; i++)
    {
        Test_Command("labelcreate", "many", player);
    }
    Test_Check(Labels_CountGlobal(player) == LABELS_MAX_PER_PLAYER, "labels: /labelcreate stops at the limit");
    Test_Command("labelcleanup", "", player);
    Test_Check(Labels_CountGlobal(player) == 0, "labels: /labelcleanup deletes them all");

    // Player labels can't be made for a simulated player.
    Test_Command("plabelcreate", "here hi", player);
    Test_Check(Labels_CountPlayer(player) == 0, "labels: /plabelcreate fails for a player outside the pool");
    Test_Command("plabelcreate", "nowhere hi", player);
    Test_Check(Labels_CountPlayer(player) == 0, "labels: /plabelcreate refuses an unknown place");
    return 1;
}

static const Labels_TestCommands[][] =
{
    "labelhelp", "labelcreate", "labeldelete", "labeltext", "labelinfo", "labeldrawdist",
    "labellos", "labelworld", "labelattach", "labellist", "labelcleanup", "plabelcreate",
    "plabeldelete", "plabeltext", "plabelinfo", "plabeldrawdist", "plabellos"
};

#include <pp_hooks>
hook OnTestBench()
{
    new const player = Test_FreePlayerId(11);
    Test_ResetPlayer(player);
    pawn_call_public("OnPlayerConnect", "d", player);

    new const npcid = NPC_Create("LabelsTestNPC");
    Test_Check(NPC_IsValid(npcid) && NPC_Spawn(npcid), "labels: test NPC created");
    new const vehicleid = CreateVehicle(411, 10.0, 10.0, 3.0, 0.0, -1, -1, -1);
    Test_Check(vehicleid != INVALID_VEHICLE_ID, "labels: test vehicle created");

    if (NPC_IsValid(npcid))
    {
        LabelsTest_Global(npcid, vehicleid);
        LabelsTest_Player(npcid, vehicleid);
        LabelsTest_Api(player, npcid);
        LabelsTest_Commands(player, npcid);
    }

    for (new i; i < sizeof(Labels_TestCommands); i++)
    {
        Test_CheckCommand(Labels_TestCommands[i], ADMIN_LEVEL_NONE);
        Test_FuzzCommand(Labels_TestCommands[i]);
    }
    // The fuzzing ran as player 0 and may have made labels.
    Labels_ReleaseAll(0);
    Test_Check(Labels_CountGlobal(0) == 0, "labels: fuzzing left nothing behind");

    DestroyVehicle(vehicleid);
    NPC_Destroy(npcid);
    pawn_call_public("OnPlayerDisconnect", "dd", player, 1);
    Test_ResetPlayer(player);
    Test_Connected[player] = false;
    return 0;
}
