/*
    !        neufox's OMP Test Bench: Labels Commands (player labels)
    *        Created by itsneufox

    ?        Description:
             Player 3D text labels (CreatePlayer3DTextLabel): only you see
             them. Each command takes the slot (1-5) of one of your player
             labels; /labellist shows them.
*/

static stock PlayerText3D:Labels_RequirePlayer(const playerid, const slot_number)
{
    new const PlayerText3D:labelid = Labels_GetPlayer(playerid, slot_number - 1);
    if (labelid == INVALID_PLAYER_3DTEXT_ID)
    {
        SendErrorMessage(playerid, "You have no player label in slot %d (slots 1-%d, see /labellist).", slot_number, LABELS_MAX_PER_PLAYER);
    }
    return labelid;
}

CMD:plabelcreate(playerid, params[])
{
    new where[8], text[LABELS_MAX_TEXT];
    if (sscanf(params, "s[8]s[128]", where, text))
    {
        return SendUsageMessage(playerid, "/plabelcreate [here, me, npc or vehicle] [text]");
    }
    new attached_player = INVALID_PLAYER_ID, attached_vehicle = INVALID_VEHICLE_ID;
    new Float:x, Float:y, Float:z = 0.5;
    if (!strcmp(where, "here", true))
    {
        GetPlayerPos(playerid, x, y, z);
        z += 0.5;
    }
    else if (!strcmp(where, "me", true))
    {
        attached_player = playerid;
    }
    else if (!strcmp(where, "npc", true))
    {
        attached_player = Npc_RequireTracked(playerid);
        if (attached_player == INVALID_NPC_ID)
        {
            return 1;
        }
    }
    else if (!strcmp(where, "vehicle", true))
    {
        attached_vehicle = GetPlayerVehicleID(playerid);
        if (attached_vehicle == 0)
        {
            return SendErrorMessage(playerid, "Get in a vehicle first.");
        }
    }
    else
    {
        return SendUsageMessage(playerid, "/plabelcreate [here, me, npc or vehicle] [text]");
    }

    new const slot = Labels_CreatePlayer(playerid, text, LABELS_DEFAULT_COLOUR, x, y, z, LABELS_DEFAULT_DRAW_DIST, attached_player, attached_vehicle);
    if (slot == -1)
    {
        return SendErrorMessage(playerid, "Couldn't create the player label: you have %d of %d. /plabeldelete one.", Labels_CountPlayer(playerid), LABELS_MAX_PER_PLAYER);
    }
    SendSuccessMessage(playerid, "Player label %d (ID %d) created, only you see it. /plabelinfo %d", slot + 1, _:Labels_GetPlayer(playerid, slot), slot + 1);
    return 1;
}

CMD:plabeldelete(playerid, params[])
{
    new slot_number;
    if (sscanf(params, "d", slot_number))
    {
        return SendUsageMessage(playerid, "/plabeldelete [slot 1-%d]", LABELS_MAX_PER_PLAYER);
    }
    new const PlayerText3D:labelid = Labels_RequirePlayer(playerid, slot_number);
    if (labelid == INVALID_PLAYER_3DTEXT_ID)
    {
        return 1;
    }
    Labels_DestroyPlayer(playerid, slot_number - 1);
    SendSuccessMessage(playerid, "Player label %d (ID %d) deleted. IsValidPlayer3DTextLabel now says %d.", slot_number, _:labelid, IsValidPlayer3DTextLabel(playerid, labelid));
    return 1;
}

CMD:plabeltext(playerid, params[])
{
    new slot_number, colour, text[LABELS_MAX_TEXT];
    if (sscanf(params, "dxs[128]", slot_number, colour, text))
    {
        return SendUsageMessage(playerid, "/plabeltext [slot] [colour RRGGBBAA] [text]");
    }
    new const PlayerText3D:labelid = Labels_RequirePlayer(playerid, slot_number);
    if (labelid == INVALID_PLAYER_3DTEXT_ID)
    {
        return 1;
    }
    UpdatePlayer3DTextLabelText(playerid, labelid, colour, "%s", text);
    SendSuccessMessage(playerid, "Player label %d: colour %08x, text \"%s\".", slot_number, GetPlayer3DTextLabelColour(playerid, labelid), text);
    return 1;
}

CMD:plabelinfo(playerid, params[])
{
    new slot_number;
    if (sscanf(params, "d", slot_number))
    {
        return SendUsageMessage(playerid, "/plabelinfo [slot 1-%d]", LABELS_MAX_PER_PLAYER);
    }
    new const PlayerText3D:labelid = Labels_RequirePlayer(playerid, slot_number);
    if (labelid == INVALID_PLAYER_3DTEXT_ID)
    {
        return 1;
    }
    new text[LABELS_MAX_TEXT], Float:x, Float:y, Float:z, parent_player, parent_vehicle;
    GetPlayer3DTextLabelText(playerid, labelid, text);
    GetPlayer3DTextLabelPos(playerid, labelid, x, y, z);
    GetPlayer3DTextLabelAttachedData(playerid, labelid, parent_player, parent_vehicle);
    SendInfoMessage(playerid, "Player label %d (ID %d): valid %d", slot_number, _:labelid, IsValidPlayer3DTextLabel(playerid, labelid));
    SendInfoMessage(playerid, "Text \"%s\", colour %08x", text, GetPlayer3DTextLabelColour(playerid, labelid));
    SendInfoMessage(playerid, "Position (or offset) %.2f, %.2f, %.2f, draw distance %.1f, LOS %d", x, y, z, GetPlayer3DTextLabelDrawDistance(playerid, labelid), GetPlayer3DTextLabelLOS(playerid, labelid));
    SendInfoMessage(playerid, "World %d (player labels have none: this is your world), attached to player %d, vehicle %d", GetPlayer3DTextLabelVirtualWorld(playerid, labelid), parent_player, parent_vehicle);
    return 1;
}

CMD:plabeldrawdist(playerid, params[])
{
    new slot_number, Float:distance;
    if (sscanf(params, "df", slot_number, distance) || !(0.0 <= distance <= LABELS_MAX_DRAW_DIST))
    {
        return SendUsageMessage(playerid, "/plabeldrawdist [slot] [metres 0-%.0f]", LABELS_MAX_DRAW_DIST);
    }
    new const PlayerText3D:labelid = Labels_RequirePlayer(playerid, slot_number);
    if (labelid == INVALID_PLAYER_3DTEXT_ID)
    {
        return 1;
    }
    SetPlayer3DTextLabelDrawDistance(playerid, labelid, distance);
    SendSuccessMessage(playerid, "Player label %d draw distance: %.1f m.", slot_number, GetPlayer3DTextLabelDrawDistance(playerid, labelid));
    return 1;
}

CMD:plabellos(playerid, params[])
{
    new slot_number, enable;
    if (sscanf(params, "dd", slot_number, enable) || !(0 <= enable <= 1))
    {
        return SendUsageMessage(playerid, "/plabellos [slot] [1: hidden behind walls, 0: seen through them]");
    }
    new const PlayerText3D:labelid = Labels_RequirePlayer(playerid, slot_number);
    if (labelid == INVALID_PLAYER_3DTEXT_ID)
    {
        return 1;
    }
    SetPlayer3DTextLabelLOS(playerid, labelid, bool:enable);
    SendSuccessMessage(playerid, "Player label %d line-of-sight test: %d.", slot_number, GetPlayer3DTextLabelLOS(playerid, labelid));
    return 1;
}
