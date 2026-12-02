/*
    !        neufox's OMP Test Bench: Gangzones Commands
    *        Created by itsneufox

    ?        Description:
             /gzhelp and every gang zone command. Most act on your selected
             zone (see api.inc), global or player. The "all" commands only
             work on global zones and tell everyone who used them.
*/

// /gzcreate and /pgzcreate: a square of `size` around the player.
static stock GzCmd_Create(const playerid, const kind, const params[])
{
    new Float:size;
    if (sscanf(params, "F(100.0)", size) || !(GZ_MIN_SIZE <= size <= GZ_MAX_SIZE))
    {
        return SendUsageMessage(playerid, "/%s [size %.0f-%.0f, default %.0f] (a square around you)", kind == GZ_KIND_GLOBAL ? ("gzcreate") : ("pgzcreate"), GZ_MIN_SIZE, GZ_MAX_SIZE, GZ_DEFAULT_SIZE);
    }
    if (kind == GZ_KIND_GLOBAL && Gz_GetGlobalCount(playerid) >= GZ_MAX_GLOBAL_PER_PLAYER)
    {
        return SendErrorMessage(playerid, "You already have %d global gang zones. /gzdestroy or /gzcleanup first.", GZ_MAX_GLOBAL_PER_PLAYER);
    }
    if (kind == GZ_KIND_GLOBAL && Gz_GetGlobalTotal() >= GZ_MAX_GLOBAL_TOTAL)
    {
        return SendErrorMessage(playerid, "The playground already has %d global gang zones. Try again later.", GZ_MAX_GLOBAL_TOTAL);
    }
    if (kind == GZ_KIND_PLAYER && Gz_GetPlayerZoneCount(playerid) >= GZ_MAX_PLAYER_ZONES)
    {
        return SendErrorMessage(playerid, "You already have %d player gang zones. /gzdestroy or /gzcleanup first.", GZ_MAX_PLAYER_ZONES);
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    new const Float:half = size / 2.0;
    new const zoneid = Gz_Create(playerid, kind, x - half, y - half, x + half, y + half);
    if (zoneid == INVALID_GANG_ZONE)
    {
        return SendErrorMessage(playerid, "%s failed.", kind == GZ_KIND_GLOBAL ? ("GangZoneCreate") : ("CreatePlayerGangZone"));
    }
    SendSuccessMessage(playerid, "%s gang zone %d (%.0f x %.0f) created around you, shown and selected. /gzhelp lists the rest.", kind == GZ_KIND_GLOBAL ? ("Global") : ("Player"), zoneid, size, size);
    return 1;
}

// Reads an optional hex colour (default GZ_DEFAULT_COLOUR).
static stock bool:GzCmd_ParseColour(const params[], &colour)
{
    return !sscanf(params, "X(FF000088)", colour);
}

static stock GzCmd_KindName(const kind)
{
    new name[8];
    strcopy(name, kind == GZ_KIND_GLOBAL ? ("global") : ("player"));
    return name;
}

CMD:gzhelp(playerid, params[])
{
    ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, "Gang zone help",
        "/gzcreate [size]\tGlobal zone around you (shown and selected)\n\
/pgzcreate [size]\tPlayer zone around you\n\
/gzlist /gzselect [g/p] [id]\tYour zones / pick one\n\
/gzinfo\tEvery value of the selected zone\n\
/gzshow [colour] /gzhide\tShow to you (hex RRGGBBAA) / hide\n\
/gzflash [colour] /gzstopflash\tFlash for you / stop\n\
/gzcheck [1/0]\tEnter/leave messages (zone must be shown)\n\
/gzshowall [colour] /gzhideall\tGlobal zone: show / hide for everyone\n\
/gzflashall [colour] /gzstopflashall\tGlobal zone: flash for everyone / stop\n\
/gzdestroy\tDestroy the selected zone\n\
/gzcleanup\tDestroy all of yours\n\
/tdhelp /menuhelp\tTextdraws / menus",
        "Close"
    );
    return 1;
}

CMD:gzcreate(playerid, params[])
{
    return GzCmd_Create(playerid, GZ_KIND_GLOBAL, params);
}

CMD:pgzcreate(playerid, params[])
{
    return GzCmd_Create(playerid, GZ_KIND_PLAYER, params);
}

CMD:gzlist(playerid, params[])
{
    new const globals = Gz_GetGlobalCount(playerid), players = Gz_GetPlayerZoneCount(playerid);
    if (globals == 0 && players == 0)
    {
        return SendInfoMessage(playerid, "You have no gang zones. /gzcreate or /pgzcreate makes one.");
    }
    new const selected_kind = Gz_GetSelectedKind(playerid), selected = Gz_GetSelectedId(playerid);
    SendInfoMessage(playerid, "Your gang zones: %d global (of %d), %d player (of %d).", globals, GZ_MAX_GLOBAL_PER_PLAYER, players, GZ_MAX_PLAYER_ZONES);
    for (new i; i < MAX_GANG_ZONES; i++)
    {
        if (Gz_GetOwner(i) == playerid)
        {
            SendInfoMessage(playerid, "%sg %d (%s)", selected_kind == GZ_KIND_GLOBAL && selected == i ? ("> ") : (""), i, IsGangZoneVisibleForPlayer(playerid, i) ? ("shown") : ("hidden"));
        }
    }
    for (new i; i < players; i++)
    {
        new const zoneid = Gz_GetPlayerZone(playerid, i);
        SendInfoMessage(playerid, "%sp %d (%s)", selected_kind == GZ_KIND_PLAYER && selected == zoneid ? ("> ") : (""), zoneid, IsPlayerGangZoneVisible(playerid, zoneid) ? ("shown") : ("hidden"));
    }
    return 1;
}

CMD:gzselect(playerid, params[])
{
    new type, zoneid;
    if (sscanf(params, "ci", type, zoneid) || (type != 'g' && type != 'p'))
    {
        return SendUsageMessage(playerid, "/gzselect [g (global) or p (player)] [zone ID] (/gzlist shows yours)");
    }
    if (!Gz_Select(playerid, type == 'g' ? GZ_KIND_GLOBAL : GZ_KIND_PLAYER, zoneid))
    {
        return SendErrorMessage(playerid, "That gang zone isn't one of yours. /gzlist shows yours.");
    }
    SendSuccessMessage(playerid, "%s gang zone %d selected.", type == 'g' ? ("Global") : ("Player"), zoneid);
    return 1;
}

CMD:gzinfo(playerid, params[])
{
    new kind;
    new const zoneid = Gz_RequireSelected(playerid, kind);
    if (zoneid == INVALID_GANG_ZONE) return 1;
    new Float:min_x, Float:min_y, Float:max_x, Float:max_y, bool:valid, bool:visible, bool:flashing, bool:inside, colour, flash_colour;
    if (kind == GZ_KIND_GLOBAL)
    {
        valid = IsValidGangZone(zoneid);
        GangZoneGetPos(zoneid, min_x, min_y, max_x, max_y);
        visible = IsGangZoneVisibleForPlayer(playerid, zoneid);
        colour = GangZoneGetColourForPlayer(playerid, zoneid);
        flashing = IsGangZoneFlashingForPlayer(playerid, zoneid);
        flash_colour = GangZoneGetFlashColourForPlayer(playerid, zoneid);
        inside = IsPlayerInGangZone(playerid, zoneid);
    }
    else
    {
        valid = IsValidPlayerGangZone(playerid, zoneid);
        PlayerGangZoneGetPos(playerid, zoneid, min_x, min_y, max_x, max_y);
        visible = IsPlayerGangZoneVisible(playerid, zoneid);
        colour = PlayerGangZoneGetColour(playerid, zoneid);
        flashing = IsPlayerGangZoneFlashing(playerid, zoneid);
        flash_colour = PlayerGangZoneGetFlashColour(playerid, zoneid);
        inside = IsPlayerInPlayerGangZone(playerid, zoneid);
    }
    SendInfoMessage(playerid, "%s gang zone %d: valid %d | from %.1f, %.1f to %.1f, %.1f", GzCmd_KindName(kind), zoneid, valid, min_x, min_y, max_x, max_y);
    SendInfoMessage(playerid, "For you: shown %d, colour %08x | flashing %d, colour %08x | you're inside %d (needs /gzcheck 1 and the zone shown)", visible, colour, flashing, flash_colour, inside);
    return 1;
}

CMD:gzshow(playerid, params[])
{
    new kind, colour;
    new const zoneid = Gz_RequireSelected(playerid, kind);
    if (zoneid == INVALID_GANG_ZONE) return 1;
    if (!GzCmd_ParseColour(params, colour))
    {
        return SendUsageMessage(playerid, "/gzshow [colour, hex RRGGBBAA]");
    }
    new const bool:ok = kind == GZ_KIND_GLOBAL ? GangZoneShowForPlayer(playerid, zoneid, colour) : PlayerGangZoneShow(playerid, zoneid, colour);
    if (!ok)
    {
        return SendErrorMessage(playerid, "Showing gang zone %d failed.", zoneid);
    }
    SendSuccessMessage(playerid, "Gang zone %d shown to you in %08x.", zoneid, colour);
    return 1;
}

CMD:gzhide(playerid, params[])
{
    new kind;
    new const zoneid = Gz_RequireSelected(playerid, kind);
    if (zoneid == INVALID_GANG_ZONE) return 1;
    new const bool:ok = kind == GZ_KIND_GLOBAL ? GangZoneHideForPlayer(playerid, zoneid) : PlayerGangZoneHide(playerid, zoneid);
    if (!ok)
    {
        return SendErrorMessage(playerid, "Hiding gang zone %d failed.", zoneid);
    }
    SendSuccessMessage(playerid, "Gang zone %d hidden.", zoneid);
    return 1;
}

CMD:gzflash(playerid, params[])
{
    new kind, colour;
    new const zoneid = Gz_RequireSelected(playerid, kind);
    if (zoneid == INVALID_GANG_ZONE) return 1;
    if (!GzCmd_ParseColour(params, colour))
    {
        return SendUsageMessage(playerid, "/gzflash [colour, hex RRGGBBAA]");
    }
    new const bool:ok = kind == GZ_KIND_GLOBAL ? GangZoneFlashForPlayer(playerid, zoneid, colour) : PlayerGangZoneFlash(playerid, zoneid, colour);
    if (!ok)
    {
        return SendErrorMessage(playerid, "Flashing gang zone %d failed.", zoneid);
    }
    SendSuccessMessage(playerid, "Gang zone %d flashes %08x for you (it has to be shown).", zoneid, colour);
    return 1;
}

CMD:gzstopflash(playerid, params[])
{
    new kind;
    new const zoneid = Gz_RequireSelected(playerid, kind);
    if (zoneid == INVALID_GANG_ZONE) return 1;
    new const bool:ok = kind == GZ_KIND_GLOBAL ? GangZoneStopFlashForPlayer(playerid, zoneid) : PlayerGangZoneStopFlash(playerid, zoneid);
    if (!ok)
    {
        return SendErrorMessage(playerid, "Stopping gang zone %d flashing failed.", zoneid);
    }
    SendSuccessMessage(playerid, "Gang zone %d stopped flashing.", zoneid);
    return 1;
}

CMD:gzcheck(playerid, params[])
{
    new kind, enable;
    new const zoneid = Gz_RequireSelected(playerid, kind);
    if (zoneid == INVALID_GANG_ZONE) return 1;
    if (sscanf(params, "i", enable) || !(0 <= enable <= 1))
    {
        return SendUsageMessage(playerid, "/gzcheck [1 or 0] (enter/leave messages and /gzinfo's \"inside\")");
    }
    new const bool:ok = kind == GZ_KIND_GLOBAL ? UseGangZoneCheck(zoneid, enable != 0) : UsePlayerGangZoneCheck(playerid, zoneid, enable != 0);
    if (!ok)
    {
        return SendErrorMessage(playerid, "Changing gang zone %d checks failed.", zoneid);
    }
    SendSuccessMessage(playerid, "Enter/leave checks for gang zone %d %s.", zoneid, enable ? ("on") : ("off"));
    return 1;
}

// The selected zone, if it's global. INVALID_GANG_ZONE after telling the player otherwise.
static stock GzCmd_RequireGlobal(const playerid)
{
    new kind;
    new const zoneid = Gz_RequireSelected(playerid, kind);
    if (zoneid != INVALID_GANG_ZONE && kind != GZ_KIND_GLOBAL)
    {
        SendErrorMessage(playerid, "Player gang zones are only yours. Select a global one (/gzcreate) for the \"all\" commands.");
        return INVALID_GANG_ZONE;
    }
    return zoneid;
}

CMD:gzshowall(playerid, params[])
{
    new colour;
    new const zoneid = GzCmd_RequireGlobal(playerid);
    if (zoneid == INVALID_GANG_ZONE) return 1;
    if (!GzCmd_ParseColour(params, colour))
    {
        return SendUsageMessage(playerid, "/gzshowall [colour, hex RRGGBBAA]");
    }
    if (!GangZoneShowForAll(zoneid, colour))
    {
        return SendErrorMessage(playerid, "GangZoneShowForAll failed.");
    }
    SendClientMessageToAll(COLOUR_YELLOW, "%s showed gang zone %d to everyone.", ReturnPlayerName(playerid), zoneid);
    return 1;
}

CMD:gzhideall(playerid, params[])
{
    new const zoneid = GzCmd_RequireGlobal(playerid);
    if (zoneid == INVALID_GANG_ZONE) return 1;
    if (!GangZoneHideForAll(zoneid))
    {
        return SendErrorMessage(playerid, "GangZoneHideForAll failed.");
    }
    SendClientMessageToAll(COLOUR_YELLOW, "%s hid gang zone %d for everyone.", ReturnPlayerName(playerid), zoneid);
    return 1;
}

CMD:gzflashall(playerid, params[])
{
    new colour;
    new const zoneid = GzCmd_RequireGlobal(playerid);
    if (zoneid == INVALID_GANG_ZONE) return 1;
    if (!GzCmd_ParseColour(params, colour))
    {
        return SendUsageMessage(playerid, "/gzflashall [colour, hex RRGGBBAA]");
    }
    if (!GangZoneFlashForAll(zoneid, colour))
    {
        return SendErrorMessage(playerid, "GangZoneFlashForAll failed.");
    }
    SendClientMessageToAll(COLOUR_YELLOW, "%s made gang zone %d flash for everyone.", ReturnPlayerName(playerid), zoneid);
    return 1;
}

CMD:gzstopflashall(playerid, params[])
{
    new const zoneid = GzCmd_RequireGlobal(playerid);
    if (zoneid == INVALID_GANG_ZONE) return 1;
    if (!GangZoneStopFlashForAll(zoneid))
    {
        return SendErrorMessage(playerid, "GangZoneStopFlashForAll failed.");
    }
    SendClientMessageToAll(COLOUR_YELLOW, "%s stopped gang zone %d flashing for everyone.", ReturnPlayerName(playerid), zoneid);
    return 1;
}

CMD:gzdestroy(playerid, params[])
{
    new kind;
    new const zoneid = Gz_RequireSelected(playerid, kind);
    if (zoneid == INVALID_GANG_ZONE) return 1;
    Gz_Destroy(playerid, kind, zoneid);
    SendSuccessMessage(playerid, "%s gang zone %d destroyed.", GzCmd_KindName(kind), zoneid);
    return 1;
}

CMD:gzcleanup(playerid, params[])
{
    new const count = Gz_GetGlobalCount(playerid) + Gz_GetPlayerZoneCount(playerid);
    Gz_ReleaseAll(playerid);
    SendSuccessMessage(playerid, "Your %d gang zones were destroyed.", count);
    return 1;
}
