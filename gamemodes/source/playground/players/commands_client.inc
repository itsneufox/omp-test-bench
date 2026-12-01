/*
    !        neufox's OMP Test Bench: Players Commands (messages and players)
    *        Created by itsneufox

    ?        Description:
             Messages, game text, team, score, colour, name, chat bubble,
             name tags, markers, controls, ghost mode, recording, and how
             you see other players.
*/

CMD:mymessage(playerid, params[])
{
    new text[128];
    if (sscanf(params, "s[128]", text))
    {
        return SendUsageMessage(playerid, "/mymessage [text] (SendClientMessage to you)");
    }
    // SendClientMessagef is a deprecated alias of SendClientMessage (a warning, so an error here).
    new const result = _:SendClientMessage(playerid, 0xFFFF00FF, "%s (length %d)", text, strlen(text));
    SendSuccessMessage(playerid, "SendClientMessage (with format arguments) returned %d.", result);
    return 1;
}

CMD:mygametext(playerid, params[])
{
    new style, time, text[96];
    if (sscanf(params, "iis[96]", style, time, text) || !(0 <= style <= 6) || !(1 <= time <= 60000))
    {
        return SendUsageMessage(playerid, "/mygametext [style 0-6] [ms 1-60000] [text] (/mygametextinfo, /myhidegametext)");
    }
    // Strip tildes: an odd number of them can crash the client (see the docs).
    for (new i; text[i] != EOS; i++)
    {
        if (text[i] == '~') text[i] = '_';
    }
    new const bool:result = GameTextForPlayer(playerid, "%s", time, style, text);
    SendSuccessMessage(playerid, "GameTextForPlayer(style %d, %d ms) returned %d.", style, time, _:result);
    return 1;
}

CMD:mygametextf(playerid, params[])
{
    new style, number;
    if (sscanf(params, "ii", style, number) || !(0 <= style <= 6))
    {
        return SendUsageMessage(playerid, "/mygametextf [style 0-6] [number] (GameTextForPlayer with format arguments)");
    }
    // GameTextForPlayerf is a deprecated alias of GameTextForPlayer, which formats too.
    new const bool:result = GameTextForPlayer(playerid, "Number: %d", 3000, style, number);
    SendSuccessMessage(playerid, "GameTextForPlayer(\"Number: %%d\", %d) returned %d.", number, _:result);
    return 1;
}

CMD:mygametextinfo(playerid, params[])
{
    new style;
    if (sscanf(params, "i", style) || !(0 <= style <= 6))
    {
        return SendUsageMessage(playerid, "/mygametextinfo [style 0-6] (HasGameText, GetGameText)");
    }
    new text[128], time, remaining;
    new const bool:has = HasGameText(playerid, style);
    new const bool:got = GetGameText(playerid, style, text, sizeof(text), time, remaining);
    SendInfoMessage(playerid, "HasGameText(%d): %d. GetGameText returned %d: \"%s\".", style, _:has, _:got, text);
    return 1;
}

CMD:myhidegametext(playerid, params[])
{
    new style;
    if (sscanf(params, "i", style) || !(0 <= style <= 6))
    {
        return SendUsageMessage(playerid, "/myhidegametext [style 0-6]");
    }
    new const bool:result = HideGameTextForPlayer(playerid, style);
    SendSuccessMessage(playerid, "HideGameTextForPlayer(%d) returned %d.", style, _:result);
    return 1;
}

CMD:mydeathmessage(playerid, params[])
{
    new weapon;
    if (sscanf(params, "I(0)", weapon) || !(0 <= weapon <= 255))
    {
        return SendUsageMessage(playerid, "/mydeathmessage [weapon or reason 0-255] (you killed yourself, in your kill list)");
    }
    new const bool:result = SendDeathMessageToPlayer(playerid, playerid, playerid, weapon);
    SendSuccessMessage(playerid, "SendDeathMessageToPlayer returned %d.", _:result);
    return 1;
}

CMD:myplayermessage(playerid, params[])
{
    new senderid, text[100];
    if (sscanf(params, "us[100]", senderid, text))
    {
        return SendUsageMessage(playerid, "/myplayermessage [player] [text] (shows as if they said it, only to you)");
    }
    if (!IsPlayerConnected(senderid))
    {
        return SendErrorMessage(playerid, "That player isn't online.");
    }
    // SendPlayerMessageToPlayerf is a deprecated alias of SendPlayerMessageToPlayer.
    new const bool:result = SendPlayerMessageToPlayer(playerid, senderid, "%s", text);
    SendSuccessMessage(playerid, "SendPlayerMessageToPlayer returned %d.", _:result);
    return 1;
}

CMD:myteam(playerid, params[])
{
    new team;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerTeam: %d (255 is NO_TEAM). Change it: /myteam [0-255]", GetPlayerTeam(playerid));
    }
    if (sscanf(params, "i", team) || !(0 <= team <= 255))
    {
        return SendUsageMessage(playerid, "/myteam [0-255] (255 is NO_TEAM; same team can't hurt each other)");
    }
    new const bool:result = SetPlayerTeam(playerid, team);
    SendSuccessMessage(playerid, "SetPlayerTeam(%d) returned %d.", team, _:result);
    return 1;
}

CMD:myscore(playerid, params[])
{
    new score;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerScore: %d (your account's score: %d). Change it: /myscore [value]", GetPlayerScore(playerid), Player_GetScore(playerid));
    }
    if (sscanf(params, "i", score))
    {
        return SendUsageMessage(playerid, "/myscore [value] (the scoreboard only; your account's score isn't changed)");
    }
    new const bool:result = SetPlayerScore(playerid, score);
    SendSuccessMessage(playerid, "SetPlayerScore(%d) returned %d. Your next spawn puts your real score back.", score, _:result);
    return 1;
}

CMD:mycolour(playerid, params[])
{
    new colour;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerColor: 0x%08x, GetDefaultPlayerColour: 0x%08x. Change it: /mycolour [RRGGBBAA]", GetPlayerColor(playerid), GetDefaultPlayerColour(playerid));
    }
    if (!strcmp(params, "default", true))
    {
        colour = GetDefaultPlayerColour(playerid);
    }
    else if (sscanf(params, "x", colour))
    {
        return SendUsageMessage(playerid, "/mycolour [RRGGBBAA hex] or /mycolour default");
    }
    new const bool:result = SetPlayerColor(playerid, colour);
    SendSuccessMessage(playerid, "SetPlayerColor(0x%08x) returned %d.", colour, _:result);
    return 1;
}

CMD:myname(playerid, params[])
{
    new name[MAX_PLAYER_NAME + 1];
    if (isnull(params))
    {
        GetPlayerName(playerid, name, sizeof(name));
        return SendInfoMessage(playerid, "GetPlayerName: %s. Change it: /myname [name] (/playerreset puts yours back)", name);
    }
    if (sscanf(params, "s[25]", name))
    {
        return SendUsageMessage(playerid, "/myname [new name, 3-24 characters]");
    }
    new const result = Players_Rename(playerid, name);
    if (result == 1)
    {
        SendClientMessageToAll(COLOUR_WHITE, EMBED_BLUE "[INFO] " EMBED_WHITE "Player %d is now called %s (/myname).", playerid, name);
    }
    SendSuccessMessage(playerid, "SetPlayerName returned %d (1 changed, 0 in use, -1 invalid).", result);
    return 1;
}

CMD:mychatbubble(playerid, params[])
{
    new text[100];
    if (sscanf(params, "s[100]", text))
    {
        return SendUsageMessage(playerid, "/mychatbubble [text] (above your head for 10 s; others see it, you don't)");
    }
    new const bool:result = SetPlayerChatBubble(playerid, "%s", 0xFFFF00FF, 30.0, 10000, text);
    SendSuccessMessage(playerid, "SetPlayerChatBubble returned %d.", _:result);
    return 1;
}

CMD:mynametag(playerid, params[])
{
    new targetid, bool:show;
    if (sscanf(params, "ul", targetid, show))
    {
        return SendUsageMessage(playerid, "/mynametag [player] [1 or 0] (their name tag, for you)");
    }
    if (!IsPlayerConnected(targetid))
    {
        return SendErrorMessage(playerid, "That player isn't online.");
    }
    new const bool:result = ShowPlayerNameTagForPlayer(playerid, targetid, show);
    SendSuccessMessage(playerid, "ShowPlayerNameTagForPlayer(%d, %d) returned %d.", targetid, _:show, _:result);
    return 1;
}

CMD:mymarker(playerid, params[])
{
    new targetid, colour = -1;
    if (sscanf(params, "uX(-1)", targetid, colour))
    {
        return SendUsageMessage(playerid, "/mymarker [player] [RRGGBBAA] (their marker colour, for you; no colour: show it)");
    }
    if (!IsPlayerConnected(targetid))
    {
        return SendErrorMessage(playerid, "That player isn't online.");
    }
    if (colour == -1)
    {
        return SendInfoMessage(playerid, "GetPlayerMarkerForPlayer(%d): 0x%08x.", targetid, GetPlayerMarkerForPlayer(playerid, targetid));
    }
    new const bool:result = SetPlayerMarkerForPlayer(playerid, targetid, colour);
    SendSuccessMessage(playerid, "SetPlayerMarkerForPlayer(%d, 0x%08x) returned %d.", targetid, colour, _:result);
    return 1;
}

CMD:mystreamed(playerid, params[])
{
    new targetid;
    if (sscanf(params, "u", targetid))
    {
        return SendUsageMessage(playerid, "/mystreamed [player] (is that player streamed in for you?)");
    }
    if (!IsPlayerConnected(targetid))
    {
        return SendErrorMessage(playerid, "That player isn't online.");
    }
    SendInfoMessage(playerid, "IsPlayerStreamedIn(%d, you): %d.", targetid, _:IsPlayerStreamedIn(targetid, playerid));
    return 1;
}

CMD:myplayers(playerid, params[])
{
    new players[MAX_PLAYERS];
    new const count = GetPlayers(players);
    new line[144] = "GetPlayers:";
    for (new i; i < count && i < 20; i++)
    {
        format(line, sizeof(line), "%s %d", line, players[i]);
    }
    SendInfoMessage(playerid, "%s (%d players).", line, count);
    return 1;
}

CMD:mycontrol(playerid, params[])
{
    new bool:controllable;
    if (sscanf(params, "l", controllable))
    {
        return SendUsageMessage(playerid, "/mycontrol [1 or 0] (0 freezes you; IsPlayerControllable: %d)", _:IsPlayerControllable(playerid));
    }
    new const bool:result = TogglePlayerControllable(playerid, controllable);
    SendSuccessMessage(playerid, "TogglePlayerControllable(%d) returned %d.", _:controllable, _:result);
    return 1;
}

CMD:myghost(playerid, params[])
{
    new bool:enable;
    if (sscanf(params, "l", enable))
    {
        return SendUsageMessage(playerid, "/myghost [1 or 0] (no collisions with other players; GetPlayerGhostMode: %d)", _:GetPlayerGhostMode(playerid));
    }
    new const bool:result = TogglePlayerGhostMode(playerid, enable);
    SendSuccessMessage(playerid, "TogglePlayerGhostMode(%d) returned %d.", _:enable, _:result);
    return 1;
}

CMD:myteleport(playerid, params[])
{
    new bool:allow;
    if (sscanf(params, "l", allow))
    {
        return SendUsageMessage(playerid, "/myteleport [1 or 0] (map-click teleport; IsPlayerTeleportAllowed: %d)", _:IsPlayerTeleportAllowed(playerid));
    }
    new const bool:result = AllowPlayerTeleport(playerid, allow);
    SendSuccessMessage(playerid, "AllowPlayerTeleport(%d) returned %d.", _:allow, _:result);
    return 1;
}

CMD:myweaponsallowed(playerid, params[])
{
    new bool:allow;
    if (sscanf(params, "l", allow))
    {
        return SendUsageMessage(playerid, "/myweaponsallowed [1 or 0] (ArePlayerWeaponsAllowed: %d)", _:ArePlayerWeaponsAllowed(playerid));
    }
    new const bool:result = AllowPlayerWeapons(playerid, allow);
    SendSuccessMessage(playerid, "AllowPlayerWeapons(%d) returned %d.", _:allow, _:result);
    return 1;
}

CMD:myrecord(playerid, params[])
{
    new name[32];
    Players_GetRecordingName(playerid, name);
    if (!strcmp(params, "stop", true))
    {
        if (!Players_StopRecording(playerid))
        {
            return SendErrorMessage(playerid, "You aren't recording.");
        }
        return SendSuccessMessage(playerid, "StopRecordingPlayerData: saved to scriptfiles/%s.rec.", name);
    }
    new type;
    if (sscanf(params, "i", type) || !(1 <= type <= 2))
    {
        return SendUsageMessage(playerid, "/myrecord [1 driver or 2 on foot] or /myrecord stop");
    }
    if (!Players_StartRecording(playerid, PLAYER_RECORDING_TYPE:type))
    {
        return SendErrorMessage(playerid, "Couldn't start recording (already recording? /myrecord stop).");
    }
    SendSuccessMessage(playerid, "StartRecordingPlayerData(%d, %s): recording. /myrecord stop saves it.", type, name);
    return 1;
}
