/*
    !        neufox's OMP Test Bench: Core Commands (server)
    *        Created by itsneufox

    ?        Description:
             Server information, console variables, server rules, messages
             to everyone, weapons, animations, explosions and nicknames.
             Anything everyone sees or that changes the server says who did it.
*/

#define CORE_MAX_EXPLOSION_RADIUS   (50.0)
#define CORE_MAX_GAMETEXT_MS        (10000)

CMD:serverinfo(playerid, params[])
{
    SendInfoMessage(playerid, "GetTickCount %d, GetServerTickRate %d, GetMaxPlayers %d, GetModeRestartTime %d s (an integer, not a float)", GetTickCount(), GetServerTickRate(), GetMaxPlayers(), Core_GetModeRestartSeconds());
    return 1;
}

CMD:moderestart(playerid, params[])
{
    new Float:seconds;
    if (sscanf(params, "f", seconds) || !(0.0 < seconds <= 60.0))
    {
        return SendUsageMessage(playerid, "/moderestart [seconds, up to 60] (now %d)", Core_GetModeRestartSeconds());
    }
    new const bool:ok = SetModeRestartTime(seconds);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s set the mode restart time to %.1f s.", ReturnPlayerName(playerid), seconds);
    SendInfoMessage(playerid, "SetModeRestartTime returned %s, GetModeRestartTime is %d (whole seconds).", ok ? "true" : "false", Core_GetModeRestartSeconds());
    return 1;
}

CMD:cvar(playerid, params[])
{
    new name[48], value[64];
    if (sscanf(params, "s[48]", name))
    {
        new list[1024];
        for (new i; i < Core_GetCvarCount(); i++)
        {
            Core_GetCvarName(i, name);
            format(list, sizeof(list), "%s%s%s", list, i ? ", " : "", name);
        }
        SendUsageMessage(playerid, "/cvar [name]. Names:");
        // Long list: send it in pieces that fit a chat line.
        for (new i, length = strlen(list); i < length; i += 120)
        {
            strmid(value, list, i, i + 120);
            SendInfoMessage(playerid, "%s", value);
        }
        return 1;
    }
    new const index = Core_FindCvar(name);
    if (index == -1)
    {
        return SendErrorMessage(playerid, "/cvar only reads its own list (/cvar shows it).");
    }
    static const types[][] = {"GetConsoleVarAsString", "GetConsoleVarAsInt", "GetConsoleVarAsFloat", "GetConsoleVarAsBool"};
    Core_FormatCvar(index, value);
    SendInfoMessage(playerid, "%s(\"%s\") = %s", types[Core_GetCvarType(index)], name, value);
    return 1;
}

CMD:serverrule(playerid, params[])
{
    new action[8], name[CORE_MAX_NAME + 1], value[48];
    if (sscanf(params, "s[8]s[25]S()[48]", action, name, value) || !Core_IsValidName(name))
    {
        return SendUsageMessage(playerid, "/serverrule [add, set, remove or check] [name] [value]");
    }
    if (!strcmp(action, "check", true))
    {
        return SendInfoMessage(playerid, "IsValidServerRule(\"%s\") = %s", name, IsValidServerRule(name) ? "true" : "false");
    }
    if (!strcmp(action, "add", true))
    {
        if (IsValidServerRule(name))
        {
            return SendErrorMessage(playerid, "The rule \"%s\" already exists.", name);
        }
        if (!Core_AddRule(playerid, name, value))
        {
            return SendErrorMessage(playerid, "You can add %d rules. /serverrule remove one first.", CORE_MAX_RULES);
        }
        SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s added the server rule %s = \"%s\".", ReturnPlayerName(playerid), name, value);
    }
    else if (!strcmp(action, "set", true))
    {
        if (!Core_SetRule(playerid, name, value))
        {
            return SendErrorMessage(playerid, "You can only change rules you added.");
        }
        SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s set the server rule %s = \"%s\".", ReturnPlayerName(playerid), name, value);
    }
    else if (!strcmp(action, "remove", true))
    {
        if (!Core_RemoveRule(playerid, name))
        {
            return SendErrorMessage(playerid, "You can only remove rules you added.");
        }
        SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s removed the server rule %s.", ReturnPlayerName(playerid), name);
    }
    else
    {
        return SendUsageMessage(playerid, "/serverrule [add, set, remove or check] [name] [value]");
    }
    return 1;
}

// An odd number of ~ in game text can crash clients (see the GameTextForAll docs).
stock bool:Core_IsSafeGameText(const text[])
{
    new tildes;
    for (new i; text[i]; i++)
    {
        if (text[i] == '~') tildes++;
    }
    return text[0] != EOS && tildes % 2 == 0;
}

CMD:gametextall(playerid, params[])
{
    new style, time, text[96];
    if (sscanf(params, "iis[96]", style, time, text) || !(0 <= style <= 6) || !(100 <= time <= CORE_MAX_GAMETEXT_MS))
    {
        return SendUsageMessage(playerid, "/gametextall [style 0-6] [ms 100-%d] [text]", CORE_MAX_GAMETEXT_MS);
    }
    if (!Core_IsSafeGameText(text))
    {
        return SendErrorMessage(playerid, "Use ~ in pairs (like ~r~).");
    }
    GameTextForAll("%s", time, style, text);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s showed game text to everyone.", ReturnPlayerName(playerid));
    return 1;
}

CMD:hidegametextall(playerid, params[])
{
    new style;
    if (sscanf(params, "i", style) || !(0 <= style <= 6))
    {
        return SendUsageMessage(playerid, "/hidegametextall [style 0-6]");
    }
    HideGameTextForAll(style);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s hid game text style %d for everyone.", ReturnPlayerName(playerid), style);
    return 1;
}

CMD:msgall(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsageMessage(playerid, "/msgall [text] (SendClientMessageToAll)");
    }
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s to everyone: %s", ReturnPlayerName(playerid), params);
    return 1;
}

CMD:playermsgall(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsageMessage(playerid, "/playermsgall [text] (SendPlayerMessageToAll, as you)");
    }
    if (!SendPlayerMessageToAll(playerid, "%s", params))
    {
        return SendErrorMessage(playerid, "SendPlayerMessageToAll returned false.");
    }
    return 1;
}

CMD:deathmsg(playerid, params[])
{
    new killerid, weapon;
    if (sscanf(params, "ii", killerid, weapon))
    {
        return SendUsageMessage(playerid, "/deathmsg [killer id or 65535] [weapon/reason] (you are the victim)");
    }
    if (killerid != INVALID_PLAYER_ID && !IsPlayerConnected(killerid))
    {
        return SendErrorMessage(playerid, "The killer must be online, or 65535 for nobody.");
    }
    SendDeathMessage(killerid, playerid, weapon);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s added a kill feed line.", ReturnPlayerName(playerid));
    return 1;
}

CMD:weaponinfo(playerid, params[])
{
    new weaponid, name[32];
    if (sscanf(params, "i", weaponid))
    {
        return SendUsageMessage(playerid, "/weaponinfo [weapon id]");
    }
    new const length = GetWeaponName(WEAPON:weaponid, name);
    SendInfoMessage(playerid, "GetWeaponName(%d) = \"%s\" (returned %d), GetWeaponSlot = %d", weaponid, name, length, _:GetWeaponSlot(WEAPON:weaponid));
    return 1;
}

CMD:animname(playerid, params[])
{
    new index, library[32], name[32];
    if (sscanf(params, "i", index))
    {
        return SendUsageMessage(playerid, "/animname [animation index]");
    }
    new const ok = GetAnimationName(index, library, sizeof(library), name, sizeof(name));
    SendInfoMessage(playerid, "GetAnimationName(%d) returned %s: \"%s\" \"%s\"", index, ok ? "true" : "false", library, name);
    return 1;
}

CMD:explosion(playerid, params[])
{
    new type, Float:radius, Float:x, Float:y, Float:z;
    if (sscanf(params, "if", type, radius) || !(0 <= type <= 13) || !(0.0 <= radius <= CORE_MAX_EXPLOSION_RADIUS))
    {
        return SendUsageMessage(playerid, "/explosion [type 0-13] [radius 0-%.0f]", CORE_MAX_EXPLOSION_RADIUS);
    }
    GetPlayerPos(playerid, x, y, z);
    // 5 m north, so it doesn't land on you.
    CreateExplosion(x, y + 5.0, z, type, radius);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s made an explosion (type %d).", ReturnPlayerName(playerid), type);
    return 1;
}

CMD:nickname(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsageMessage(playerid, "/nickname [name] (checks IsValidNickName)");
    }
    SendInfoMessage(playerid, "IsValidNickName(\"%s\") = %s", params, IsValidNickName(params) ? "true" : "false");
    return 1;
}

CMD:nickchar(playerid, params[])
{
    new character[2], allow = -1;
    if (sscanf(params, "s[2]I(-1)", character, allow) || !(33 <= character[0] <= 126) || !(-1 <= allow <= 1))
    {
        return SendUsageMessage(playerid, "/nickchar [character] [1 allow, 0 forbid]");
    }
    if (allow == -1)
    {
        return SendInfoMessage(playerid, "IsNickNameCharacterAllowed('%c') = %s", character[0], IsNickNameCharacterAllowed(character[0]) ? "true" : "false");
    }
    AllowNickNameCharacter(character[0], bool:allow);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s %s '%c' in nicknames.", ReturnPlayerName(playerid), allow ? "allowed" : "forbade", character[0]);
    return 1;
}

CMD:connectnpc(playerid, params[])
{
    new const cooldown = Core_GetConnectNPCCooldown();
    if (cooldown)
    {
        return SendErrorMessage(playerid, "Wait %d s (one ConnectNPC every %d s).", cooldown / 1000 + 1, CORE_CONNECTNPC_COOLDOWN / 1000);
    }
    new const result = Core_ConnectNPC(playerid);
    SendClientMessageToAll(COLOUR_YELLOW, "[CORE] %s called ConnectNPC.", ReturnPlayerName(playerid));
    SendInfoMessage(playerid, "ConnectNPC returned %d. It's deprecated and needs the samp-npc program; use /createnpc for open.mp NPCs.", result);
    return 1;
}
