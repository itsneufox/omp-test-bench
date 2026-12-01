/*
    !        neufox's OMP Test Bench: Network Commands (manage)
    *        Created by itsneufox

    ?        Description:
             Kicks, bans, IP blocks, RCON, client checks and HTTP, limited
             to what can't hurt anyone (see api.inc).
*/

CMD:netkick(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID)
    {
        return 1;
    }
    Npc_Forget(npcid);
    SendSuccessMessage(playerid, "Kick(%d) returned %d.", npcid, Kick(npcid));
    return 1;
}

CMD:netbannpc(playerid, params[])
{
    new reason[64];
    sscanf(params, "S()[64]", reason);
    if (Net_HasBannedNpc(playerid))
    {
        return SendErrorMessage(playerid, "You already banned an NPC this visit (each ban stays in bans.json).");
    }
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID)
    {
        return 1;
    }
    new ip[24];
    GetPlayerIp(npcid, ip);
    if (strcmp(ip, "127.0.0.1") != 0 || ip[0] == EOS)
    {
        return SendErrorMessage(playerid, "Your NPC's address is \"%s\", not 127.0.0.1: not banning it.", ip);
    }
    Net_SetBannedNpc(playerid, true);
    Npc_Forget(npcid);
    new bool:banned;
    if (reason[0] == EOS)
    {
        banned = Ban(npcid);
    }
    else
    {
        banned = bool:BanEx(npcid, reason);
    }
    SendClientMessageToAll(COLOUR_GREY, "%s banned their NPC %d (127.0.0.1): %d", ReturnPlayerName(playerid), npcid, banned);
    SendInfoMessage(playerid, "IsBanned(\"127.0.0.1\") is now %d. The network never blocks 127.0.0.1.", IsBanned("127.0.0.1"));
    return 1;
}

CMD:netnpcadmin(playerid, params[])
{
    new enable;
    if (sscanf(params, "i", enable) || !(0 <= enable <= 1))
    {
        return SendUsageMessage(playerid, "/netnpcadmin [1 or 0]");
    }
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID)
    {
        return 1;
    }
    new const bool:set = SetPlayerAdmin(npcid, bool:enable);
    SendSuccessMessage(playerid, "SetPlayerAdmin(%d, %d) returned %d, IsPlayerAdmin is now %d.", npcid, enable, set, IsPlayerAdmin(npcid));
    return 1;
}

CMD:netblockip(playerid, params[])
{
    new last, seconds, ip[24];
    if (sscanf(params, "ii", last, seconds) || !Net_MakeBlockIp(last, ip) || !(1 <= seconds <= NET_MAX_BLOCK_MS / 1000))
    {
        return SendUsageMessage(playerid, "/netblockip [1-254: blocks " NET_BLOCK_PREFIX "x] [seconds 1-%d]", NET_MAX_BLOCK_MS / 1000);
    }
    new const bool:blocked = BlockIpAddress(ip, seconds * 1000);
    SendClientMessageToAll(COLOUR_GREY, "%s blocked %s for %d s (a test address): %d", ReturnPlayerName(playerid), ip, seconds, blocked);
    return 1;
}

CMD:netunblockip(playerid, params[])
{
    new last, ip[24];
    if (sscanf(params, "i", last) || !Net_MakeBlockIp(last, ip))
    {
        return SendUsageMessage(playerid, "/netunblockip [1-254: unblocks " NET_BLOCK_PREFIX "x]");
    }
    new const bool:unblocked = UnBlockIpAddress(ip);
    SendClientMessageToAll(COLOUR_GREY, "%s unblocked %s: %d", ReturnPlayerName(playerid), ip, unblocked);
    return 1;
}

CMD:netrcon(playerid, params[])
{
    new text[100];
    if (sscanf(params, "s[100]", text))
    {
        return SendUsageMessage(playerid, "/netrcon [text] (sends \"" NET_RCON_ECHO " [your id] [text]\" to the console)");
    }
    // The text goes in as an argument: SendRconCommand formats otherwise.
    new const bool:sent = SendRconCommand(NET_RCON_ECHO " %d %s", playerid, text);
    SendInfoMessage(playerid, "SendRconCommand returned %d.", sent);
    return 1;
}

CMD:netclientcheck(playerid, params[])
{
    if (!SendClientCheck(playerid, NET_CLIENT_CHECK_TYPE, 0, 0, 4))
    {
        return SendErrorMessage(playerid, "SendClientCheck failed.");
    }
    Net_SetClientCheckPending(playerid, true);
    SendInfoMessage(playerid, "Client check %d sent. OnClientCheckResponse will tell you the answer.", NET_CLIENT_CHECK_TYPE);
    return 1;
}

CMD:nethttp(playerid, params[])
{
    new kind[8];
    if (sscanf(params, "s[8]", kind))
    {
        return SendUsageMessage(playerid, "/nethttp [head, get or bad]");
    }
    new HTTP_METHOD:method;
    if (!strcmp(kind, "head", true))
    {
        method = HTTP_HEAD;
    }
    else if (!strcmp(kind, "get", true))
    {
        method = HTTP_GET;
    }
    else if (!strcmp(kind, "bad", true))
    {
        method = UNKNOWN_HTTP_METHOD;
    }
    else
    {
        return SendUsageMessage(playerid, "/nethttp [head, get or bad]");
    }
    if (!Net_SendHttp(playerid, method))
    {
        return SendErrorMessage(playerid, "Your last request hasn't been answered yet.");
    }
    SendInfoMessage(playerid, "Request sent to " NET_HTTP_URL ". Wait for the answer.");
    return 1;
}
