/*
    !        neufox's OMP Test Bench: Network Commands (info)
    *        Created by itsneufox

    ?        Description:
             Reading network data: only for yourself or your own NPC.
*/

CMD:netinfo(playerid, params[])
{
    new target[8];
    if (sscanf(params, "s[8]", target))
    {
        return SendUsageMessage(playerid, "/netinfo [me or npc]");
    }
    new const targetid = Net_GetTarget(playerid, target);
    if (targetid == INVALID_PLAYER_ID)
    {
        return 1;
    }
    new version[32], serial[48], ip[24], ip_port[32], raw_text[16];
    new const version_length = GetPlayerVersion(targetid, version);
    new const serial_length = gpci(targetid, serial);
    new const ip_length = GetPlayerIp(targetid, ip);
    new const ip_port_length = NetStats_GetIpPort(targetid, ip_port);
    Net_FormatRawIp(GetPlayerRawIp(targetid), raw_text);
    SendInfoMessage(playerid, "Player %d: version \"%s\" (%d), serial \"%s\" (%d)", targetid, version, version_length, serial, serial_length);
    SendInfoMessage(playerid, "IP \"%s\" (%d), raw IP %s, IP:port \"%s\" (%d), ping %d ms", ip, ip_length, raw_text, ip_port, ip_port_length, GetPlayerPing(targetid));
    return 1;
}

CMD:netstats(playerid, params[])
{
    new target[8];
    if (sscanf(params, "s[8]", target))
    {
        return SendUsageMessage(playerid, "/netstats [me or npc]");
    }
    new const targetid = Net_GetTarget(playerid, target);
    if (targetid == INVALID_PLAYER_ID)
    {
        return 1;
    }
    new const connected = NetStats_GetConnectedTime(targetid), CONNECTION_STATUS:status = NetStats_ConnectionStatus(targetid), CONNECTION_STATUS:mode = GetPlayerConnectMode(targetid);
    SendInfoMessage(playerid, "Player %d: connected %d ms, status %d (GetPlayerConnectMode %d), packet loss %.2f%%", targetid, connected, _:status, _:mode, NetStats_PacketLossPercent(targetid));
    new const received = NetStats_MessagesReceived(targetid), received_bytes = NetStats_BytesReceived(targetid), per_second = NetStats_MessagesRecvPerSecond(targetid);
    SendInfoMessage(playerid, "Received %d messages (%d bytes, %d in the last second), sent %d messages (%d bytes)", received, received_bytes, per_second, NetStats_MessagesSent(targetid), NetStats_BytesSent(targetid));
    return 1;
}

CMD:netplayerstats(playerid, params[])
{
    new target[8];
    if (sscanf(params, "s[8]", target))
    {
        return SendUsageMessage(playerid, "/netplayerstats [me or npc]");
    }
    new const targetid = Net_GetTarget(playerid, target);
    if (targetid == INVALID_PLAYER_ID)
    {
        return 1;
    }
    new stats[600];
    if (!GetPlayerNetworkStats(targetid, stats))
    {
        return SendErrorMessage(playerid, "GetPlayerNetworkStats failed for player %d.", targetid);
    }
    ShowAsyncDialog(playerid, DIALOG_STYLE_MSGBOX, "GetPlayerNetworkStats", stats, "Close");
    return 1;
}

CMD:netserverstats(playerid, params[])
{
    new stats[600];
    GetNetworkStats(stats);
    ShowAsyncDialog(playerid, DIALOG_STYLE_MSGBOX, "GetNetworkStats", stats, "Close");
    return 1;
}

CMD:netisadmin(playerid, params[])
{
    new targetid;
    if (sscanf(params, "i", targetid))
    {
        return SendUsageMessage(playerid, "/netisadmin [playerid]");
    }
    SendInfoMessage(playerid, "IsPlayerAdmin(%d): %d", targetid, IsPlayerAdmin(targetid));
    return 1;
}

CMD:netisbanned(playerid, params[])
{
    new ip[24];
    if (sscanf(params, "s[24]", ip))
    {
        return SendUsageMessage(playerid, "/netisbanned [ip]");
    }
    SendInfoMessage(playerid, "IsBanned(\"%s\"): %d (only bans in bans.json count, not /netblockip)", ip, IsBanned(ip));
    return 1;
}
