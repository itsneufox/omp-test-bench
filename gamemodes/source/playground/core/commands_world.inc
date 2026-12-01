/*
    !        neufox's OMP Test Bench: Core Commands (world settings)
    *        Created by itsneufox

    ?        Description:
             Settings every player shares: weather, world time, gravity, game
             mode text, name tags, markers, chat radius and the on/off
             settings. Each change tells everyone who made it. /coredefaults
             puts them all back.
*/

CMD:weather(playerid, params[])
{
    new weatherid;
    if (sscanf(params, "i", weatherid))
    {
        return SendInfoMessage(playerid, "GetWeather() = %d. /weather [id 0-255] to change it.", GetWeather());
    }
    if (!(0 <= weatherid <= 255))
    {
        // The game has 21 real weathers (0-20) and no range check of its own.
        return SendErrorMessage(playerid, "Use a weather ID from 0 to 255 (0-20 are the real ones).");
    }
    SetWeather(weatherid);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s set the weather to %d.", ReturnPlayerName(playerid), GetWeather());
    return 1;
}

CMD:worldtime(playerid, params[])
{
    new hour;
    if (sscanf(params, "i", hour))
    {
        return SendInfoMessage(playerid, "GetWorldTime() = %d. /worldtime [hour 0-23] to change it.", GetWorldTime());
    }
    // The shared clock (server/clock) owns the time: set it there so it keeps going from the new hour.
    if (!Clock_SetTime(hour))
    {
        return SendErrorMessage(playerid, "Use an hour from 0 to 23.");
    }
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s set the world time to %02d:00 (GetWorldTime %d).", ReturnPlayerName(playerid), hour, GetWorldTime());
    return 1;
}

CMD:gravity(playerid, params[])
{
    new Float:gravity;
    if (sscanf(params, "f", gravity))
    {
        return SendInfoMessage(playerid, "GetGravity() = %f (default 0.008). /gravity [value] to change it.", GetGravity());
    }
    if (!(-50.0 <= gravity <= 50.0))
    {
        // The documented limits; open.mp itself takes any value.
        return SendErrorMessage(playerid, "Use a gravity from -50.0 to 50.0.");
    }
    SetGravity(gravity);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s set the gravity to %f.", ReturnPlayerName(playerid), GetGravity());
    return 1;
}

CMD:gamemodetext(playerid, params[])
{
    new text[64];
    if (isnull(params))
    {
        GetConsoleVarAsString("game.mode", text);
        return SendInfoMessage(playerid, "Game mode text: \"%s\". /gamemodetext [text or reset] to change it.", text);
    }
    if (!strcmp(params, "reset", true))
    {
        Core_GetDefaultModeText(text);
    }
    else
    {
        strcopy(text, params);
    }
    SetGameModeText("%s", text);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s set the game mode text to \"%s\".", ReturnPlayerName(playerid), text);
    return 1;
}

CMD:nametagdistance(playerid, params[])
{
    new Float:distance;
    if (sscanf(params, "f", distance) || !(0.0 <= distance <= 1000.0))
    {
        return SendUsageMessage(playerid, "/nametagdistance [0-1000] (now %.1f, default 70)", GetConsoleVarAsFloat("game.nametag_draw_radius"));
    }
    SetNameTagDrawDistance(distance);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s set the name tag distance to %.1f.", ReturnPlayerName(playerid), distance);
    return 1;
}

CMD:chatradius(playerid, params[])
{
    new Float:radius;
    if (!strcmp(params, "off", true) && params[0])
    {
        Core_SetConsoleBool("game.use_chat_radius", false);
        SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s turned the chat radius off.", ReturnPlayerName(playerid));
        return 1;
    }
    if (sscanf(params, "f", radius) || !(0.0 < radius <= 10000.0))
    {
        return SendUsageMessage(playerid, "/chatradius [radius or off] (now %s, %.1f)", GetConsoleVarAsBool("game.use_chat_radius") ? "on" : "off", GetConsoleVarAsFloat("game.chat_radius"));
    }
    LimitGlobalChatRadius(radius);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s limited the chat radius to %.1f.", ReturnPlayerName(playerid), radius);
    return 1;
}

CMD:markerradius(playerid, params[])
{
    new Float:radius;
    if (!strcmp(params, "off", true) && params[0])
    {
        Core_SetConsoleBool("game.use_player_marker_draw_radius", false);
        SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s turned the player marker radius off.", ReturnPlayerName(playerid));
        return 1;
    }
    if (sscanf(params, "f", radius) || !(0.0 < radius <= 10000.0))
    {
        return SendUsageMessage(playerid, "/markerradius [radius or off] (now %s, %.1f)", GetConsoleVarAsBool("game.use_player_marker_draw_radius") ? "on" : "off", GetConsoleVarAsFloat("game.player_marker_draw_radius"));
    }
    LimitPlayerMarkerRadius(radius);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s limited the player marker radius to %.1f.", ReturnPlayerName(playerid), radius);
    return 1;
}

CMD:playermarkers(playerid, params[])
{
    new mode;
    if (sscanf(params, "i", mode) || !(0 <= mode <= 2))
    {
        return SendUsageMessage(playerid, "/playermarkers [0 off, 1 global, 2 streamed] (now %d)", GetConsoleVarAsInt("game.player_marker_mode"));
    }
    ShowPlayerMarkers(PLAYER_MARKERS_MODE:mode);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s set the player marker mode to %d.", ReturnPlayerName(playerid), mode);
    return 1;
}

CMD:toggle(playerid, params[])
{
    new name[16], state_name[4];
    if (sscanf(params, "s[16]s[4]", name, state_name))
    {
        new list[192], value[16];
        for (new i; i < Core_GetToggleCount(); i++)
        {
            Core_GetToggleName(i, value);
            format(list, sizeof(list), "%s%s%s %s", list, i ? ", " : "", value, Core_GetToggle(i) ? "on" : "off");
        }
        SendUsageMessage(playerid, "/toggle [setting] [on or off]");
        return SendInfoMessage(playerid, "%s", list);
    }
    new const toggle = Core_FindToggle(name);
    new const bool:enable = !strcmp(state_name, "on", true);
    if (toggle == -1 || (!enable && strcmp(state_name, "off", true)))
    {
        return SendUsageMessage(playerid, "/toggle [setting] [on or off] (/toggle lists the settings)");
    }
    Core_SetToggle(toggle, enable);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s turned %s %s (now %s).", ReturnPlayerName(playerid), name, enable ? "on" : "off", Core_GetToggle(toggle) ? "on" : "off");
    return 1;
}

CMD:coredefaults(playerid, params[])
{
    Core_RestoreDefaults();
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s put the server settings back to their defaults.", ReturnPlayerName(playerid));
    return 1;
}

CMD:corecleanup(playerid, params[])
{
    Core_ReleaseAll(playerid);
    SendSuccessMessage(playerid, "Your timers, server rules, properties and @timer are gone.");
    return 1;
}
