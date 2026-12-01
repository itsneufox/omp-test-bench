/*
    !        neufox's OMP Test Bench: Labels Commands (global labels)
    *        Created by itsneufox

    ?        Description:
             Global 3D text labels (Create3DTextLabel): everyone near them
             sees them. Each command takes the slot (1-5) of one of your
             labels; /labellist shows them.
*/

// The player's global label in `slot_number` (1-5), or INVALID_3DTEXT_ID
// after telling them why not.
static stock Text3D:Labels_RequireGlobal(const playerid, const slot_number)
{
    new const Text3D:labelid = Labels_GetGlobal(playerid, slot_number - 1);
    if (labelid == INVALID_3DTEXT_ID)
    {
        SendErrorMessage(playerid, "You have no label in slot %d (slots 1-%d, see /labellist).", slot_number, LABELS_MAX_PER_PLAYER);
    }
    return labelid;
}

CMD:labelcreate(playerid, params[])
{
    new text[LABELS_MAX_TEXT];
    if (sscanf(params, "s[128]", text))
    {
        return SendUsageMessage(playerid, "/labelcreate [text]");
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    new const world = GetPlayerVirtualWorld(playerid);
    new const slot = Labels_CreateGlobal(playerid, text, LABELS_DEFAULT_COLOUR, x, y, z + 0.5, LABELS_DEFAULT_DRAW_DIST, world, false);
    if (slot == -1)
    {
        return SendErrorMessage(playerid, "Couldn't create the label: you have %d of %d, or the server is out of labels. /labeldelete one.", Labels_CountGlobal(playerid), LABELS_MAX_PER_PLAYER);
    }
    SendSuccessMessage(playerid, "Label %d (ID %d) created at your position, world %d. /labelinfo %d", slot + 1, _:Labels_GetGlobal(playerid, slot), world, slot + 1);
    return 1;
}

CMD:labeldelete(playerid, params[])
{
    new slot_number;
    if (sscanf(params, "d", slot_number))
    {
        return SendUsageMessage(playerid, "/labeldelete [slot 1-%d]", LABELS_MAX_PER_PLAYER);
    }
    new const Text3D:labelid = Labels_RequireGlobal(playerid, slot_number);
    if (labelid == INVALID_3DTEXT_ID)
    {
        return 1;
    }
    Labels_DestroyGlobal(playerid, slot_number - 1);
    SendSuccessMessage(playerid, "Label %d (ID %d) deleted. IsValid3DTextLabel now says %d.", slot_number, _:labelid, IsValid3DTextLabel(labelid));
    return 1;
}

CMD:labeltext(playerid, params[])
{
    new slot_number, colour, text[LABELS_MAX_TEXT];
    if (sscanf(params, "dxs[128]", slot_number, colour, text))
    {
        return SendUsageMessage(playerid, "/labeltext [slot] [colour RRGGBBAA] [text]");
    }
    new const Text3D:labelid = Labels_RequireGlobal(playerid, slot_number);
    if (labelid == INVALID_3DTEXT_ID)
    {
        return 1;
    }
    Update3DTextLabelText(labelid, colour, "%s", text);
    SendSuccessMessage(playerid, "Label %d: colour %08x, text \"%s\".", slot_number, Get3DTextLabelColour(labelid), text);
    return 1;
}

CMD:labelinfo(playerid, params[])
{
    new slot_number;
    if (sscanf(params, "d", slot_number))
    {
        return SendUsageMessage(playerid, "/labelinfo [slot 1-%d]", LABELS_MAX_PER_PLAYER);
    }
    new const Text3D:labelid = Labels_RequireGlobal(playerid, slot_number);
    if (labelid == INVALID_3DTEXT_ID)
    {
        return 1;
    }
    new text[LABELS_MAX_TEXT], Float:x, Float:y, Float:z, parent_player, parent_vehicle;
    Get3DTextLabelText(labelid, text);
    Get3DTextLabelPos(labelid, x, y, z);
    Get3DTextLabelAttachedData(labelid, parent_player, parent_vehicle);
    SendInfoMessage(playerid, "Label %d (ID %d): valid %d, streamed in for you %d", slot_number, _:labelid, IsValid3DTextLabel(labelid), Is3DTextLabelStreamedIn(playerid, labelid));
    SendInfoMessage(playerid, "Text \"%s\", colour %08x", text, Get3DTextLabelColour(labelid));
    SendInfoMessage(playerid, "Position %.2f, %.2f, %.2f, draw distance %.1f, LOS %d, world %d", x, y, z, Get3DTextLabelDrawDistance(labelid), Get3DTextLabelLOS(labelid), Get3DTextLabelVirtualWorld(labelid));
    SendInfoMessage(playerid, "Attached to player %d, vehicle %d", parent_player, parent_vehicle);
    return 1;
}

CMD:labeldrawdist(playerid, params[])
{
    new slot_number, Float:distance;
    if (sscanf(params, "df", slot_number, distance) || !(0.0 <= distance <= LABELS_MAX_DRAW_DIST))
    {
        return SendUsageMessage(playerid, "/labeldrawdist [slot] [metres 0-%.0f]", LABELS_MAX_DRAW_DIST);
    }
    new const Text3D:labelid = Labels_RequireGlobal(playerid, slot_number);
    if (labelid == INVALID_3DTEXT_ID)
    {
        return 1;
    }
    Set3DTextLabelDrawDistance(labelid, distance);
    SendSuccessMessage(playerid, "Label %d draw distance: %.1f m.", slot_number, Get3DTextLabelDrawDistance(labelid));
    return 1;
}

CMD:labellos(playerid, params[])
{
    new slot_number, enable;
    if (sscanf(params, "dd", slot_number, enable) || !(0 <= enable <= 1))
    {
        return SendUsageMessage(playerid, "/labellos [slot] [1: hidden behind walls, 0: seen through them]");
    }
    new const Text3D:labelid = Labels_RequireGlobal(playerid, slot_number);
    if (labelid == INVALID_3DTEXT_ID)
    {
        return 1;
    }
    Set3DTextLabelLOS(labelid, bool:enable);
    SendSuccessMessage(playerid, "Label %d line-of-sight test: %d.", slot_number, Get3DTextLabelLOS(labelid));
    return 1;
}

CMD:labelworld(playerid, params[])
{
    new slot_number, world;
    if (sscanf(params, "dd", slot_number, world))
    {
        return SendUsageMessage(playerid, "/labelworld [slot] [virtual world]");
    }
    new const Text3D:labelid = Labels_RequireGlobal(playerid, slot_number);
    if (labelid == INVALID_3DTEXT_ID)
    {
        return 1;
    }
    Set3DTextLabelVirtualWorld(labelid, world);
    SendSuccessMessage(playerid, "Label %d is in world %d (you're in %d).", slot_number, Get3DTextLabelVirtualWorld(labelid), GetPlayerVirtualWorld(playerid));
    return 1;
}

CMD:labelattach(playerid, params[])
{
    new slot_number, target[8], Float:offset_z;
    if (sscanf(params, "ds[8]F(0.5)", slot_number, target, offset_z) || !(-10.0 <= offset_z <= 10.0))
    {
        return SendUsageMessage(playerid, "/labelattach [slot] [me, npc or vehicle] [z offset -10 to 10, default 0.5]");
    }
    new const Text3D:labelid = Labels_RequireGlobal(playerid, slot_number);
    if (labelid == INVALID_3DTEXT_ID)
    {
        return 1;
    }
    new bool:attached;
    if (!strcmp(target, "me", true))
    {
        attached = Attach3DTextLabelToPlayer(labelid, playerid, 0.0, 0.0, offset_z);
    }
    else if (!strcmp(target, "npc", true))
    {
        new const npcid = Npc_RequireTracked(playerid);
        if (npcid == INVALID_NPC_ID)
        {
            return 1;
        }
        attached = Attach3DTextLabelToPlayer(labelid, npcid, 0.0, 0.0, offset_z);
    }
    else if (!strcmp(target, "vehicle", true))
    {
        new const vehicleid = GetPlayerVehicleID(playerid);
        if (vehicleid == 0)
        {
            return SendErrorMessage(playerid, "Get in a vehicle first.");
        }
        attached = Attach3DTextLabelToVehicle(labelid, vehicleid, 0.0, 0.0, offset_z);
    }
    else
    {
        return SendUsageMessage(playerid, "/labelattach [slot] [me, npc or vehicle] [z offset]");
    }
    new parent_player, parent_vehicle;
    Get3DTextLabelAttachedData(labelid, parent_player, parent_vehicle);
    if (!attached)
    {
        return SendErrorMessage(playerid, "Attaching label %d failed.", slot_number);
    }
    SendSuccessMessage(playerid, "Label %d attached: player %d, vehicle %d.", slot_number, parent_player, parent_vehicle);
    return 1;
}

CMD:labellist(playerid, params[])
{
    new text[LABELS_MAX_TEXT], shown;
    for (new slot; slot < LABELS_MAX_PER_PLAYER; slot++)
    {
        new const Text3D:labelid = Labels_GetGlobal(playerid, slot);
        if (labelid != INVALID_3DTEXT_ID)
        {
            Get3DTextLabelText(labelid, text);
            SendInfoMessage(playerid, "Label %d (ID %d): \"%s\"", slot + 1, _:labelid, text);
            shown++;
        }
        new const PlayerText3D:player_labelid = Labels_GetPlayer(playerid, slot);
        if (player_labelid != INVALID_PLAYER_3DTEXT_ID)
        {
            GetPlayer3DTextLabelText(playerid, player_labelid, text);
            SendInfoMessage(playerid, "Player label %d (ID %d): \"%s\"", slot + 1, _:player_labelid, text);
            shown++;
        }
    }
    if (!shown)
    {
        SendInfoMessage(playerid, "You have no labels. /labelcreate [text] or /plabelcreate [here] [text]");
    }
    return 1;
}

CMD:labelcleanup(playerid, params[])
{
    SendSuccessMessage(playerid, "Deleted %d of your labels.", Labels_ReleaseAll(playerid));
    return 1;
}
