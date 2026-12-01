/*
    !        neufox's OMP Test Bench: Network Playground API
    *        Created by itsneufox

    ?        Description:
             Everyone can use the playground, so the commands only touch
             things that can't hurt other players or the server:

             - Info and stats only for yourself or your own NPC (other
               players' IPs and serials stay private).
             - Kick, ban and RCON admin only for your own NPC. A ban writes
               the NPC's address (127.0.0.1, which the network never blocks)
               to bans.json, so it's once per player per visit.
             - IP blocks only in 203.0.113.0/24 (TEST-NET-3, never a real
               address) and for at most NET_MAX_BLOCK_MS.
             - The only RCON command is NET_RCON_ECHO, answered by the
               OnRconCommand hook here. ClearBanList has no command at all.
             - HTTP only to NET_HTTP_URL, one request per player at a time.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================
#define NET_HTTP_URL                "https://open.mp/"
#define NET_BLOCK_PREFIX            "203.0.113."
#define NET_MAX_BLOCK_MS            (60000)

// RCON command /netrcon sends: "pgecho [playerid] [text]".
#define NET_RCON_ECHO               "pgecho"
#define NET_RCON_ECHO_LENGTH        (6)

// The client check /netclientcheck sends (72: computer uptime, no memory read).
#define NET_CLIENT_CHECK_TYPE       (72)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static bool:Net_HttpPending[MAX_PLAYERS];
static Net_HttpResponse[MAX_PLAYERS] = { -1, ... };
static bool:Net_BannedNpc[MAX_PLAYERS];
static bool:Net_ClientCheckPending[MAX_PLAYERS];
static Net_LastRconEcho[144];

stock Net_ResetPlayer(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return 0;
    }
    Net_HttpPending[playerid] = false;
    Net_HttpResponse[playerid] = -1;
    Net_BannedNpc[playerid] = false;
    Net_ClientCheckPending[playerid] = false;
    return 1;
}

// ==============================================================================================================================================================
// Targets
// ==============================================================================================================================================================

// "me" (the player) or "npc" (their tracked NPC). INVALID_PLAYER_ID after
// telling them why not.
stock Net_GetTarget(const playerid, const target[])
{
    if (!strcmp(target, "me", true) && target[0] != EOS)
    {
        return playerid;
    }
    if (!strcmp(target, "npc", true) && target[0] != EOS)
    {
        new const npcid = Npc_RequireTracked(playerid);
        return npcid == INVALID_NPC_ID ? INVALID_PLAYER_ID : npcid;
    }
    SendUsageMessage(playerid, "Say me or npc (your NPC from /createnpc).");
    return INVALID_PLAYER_ID;
}

// "a.b.c.d" for the value GetPlayerRawIp returns. open.mp gives the address
// in network byte order, so the first number is the lowest byte.
stock Net_FormatRawIp(const raw_ip, output[], const size = sizeof(output))
{
    format(output, size, "%d.%d.%d.%d", raw_ip & 0xFF, (raw_ip >>> 8) & 0xFF, (raw_ip >>> 16) & 0xFF, (raw_ip >>> 24) & 0xFF);
    return 1;
}

// NET_BLOCK_PREFIX + `last` (1-254). False for any other number.
stock bool:Net_MakeBlockIp(const last, output[], const size = sizeof(output))
{
    if (!(1 <= last <= 254))
    {
        output[0] = EOS;
        return false;
    }
    format(output, size, NET_BLOCK_PREFIX "%d", last);
    return true;
}

// ==============================================================================================================================================================
// Bans (own NPC only)
// ==============================================================================================================================================================
stock bool:Net_HasBannedNpc(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS && Net_BannedNpc[playerid];
}

stock Net_SetBannedNpc(const playerid, const bool:banned)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return 0;
    }
    Net_BannedNpc[playerid] = banned;
    return 1;
}

// ==============================================================================================================================================================
// HTTP
// ==============================================================================================================================================================

// Sends a request to NET_HTTP_URL for the player (UNKNOWN_HTTP_METHOD is
// refused by the server without connecting anywhere). The answer arrives in
// Net_OnHttpResponse. False if one is already on its way.
stock bool:Net_SendHttp(const playerid, const HTTP_METHOD:method)
{
    if (!(0 <= playerid < MAX_PLAYERS) || Net_HttpPending[playerid])
    {
        return false;
    }
    if (!HTTP(playerid, method, NET_HTTP_URL, "", "Net_OnHttpResponse"))
    {
        return false;
    }
    Net_HttpPending[playerid] = true;
    Net_HttpResponse[playerid] = -1;
    return true;
}

stock bool:Net_IsHttpPending(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS && Net_HttpPending[playerid];
}

// The response code of the player's last request (-1: none yet).
stock Net_GetHttpResponse(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return -1;
    }
    return Net_HttpResponse[playerid];
}

forward Net_OnHttpResponse(index, response_code, const data[]);
public Net_OnHttpResponse(index, response_code, const data[])
{
    if (!(0 <= index < MAX_PLAYERS) || !Net_HttpPending[index])
    {
        return 0;
    }
    Net_HttpPending[index] = false;
    Net_HttpResponse[index] = response_code;
    SendInfoMessage(index, "HTTP answer from " NET_HTTP_URL ": response code %d, %d characters.", response_code, strlen(data));
    return 1;
}

// ==============================================================================================================================================================
// RCON echo and client checks
// ==============================================================================================================================================================

// The last NET_RCON_ECHO command OnRconCommand saw (for tests).
stock Net_GetLastRconEcho(output[], const size = sizeof(output))
{
    return strcopy(output, Net_LastRconEcho, size);
}

// Handles "pgecho [playerid] [text]". True if `cmd` was one.
stock bool:Net_HandleRconEcho(const cmd[])
{
    if (strcmp(cmd, NET_RCON_ECHO " ", false, NET_RCON_ECHO_LENGTH + 1) != 0 || cmd[0] == EOS)
    {
        return false;
    }
    strcopy(Net_LastRconEcho, cmd);
    new playerid, text[128];
    if (!sscanf(cmd[NET_RCON_ECHO_LENGTH + 1], "is[128]", playerid, text) && IsPlayerConnected(playerid))
    {
        SendInfoMessage(playerid, "OnRconCommand got your command back: \"%s\"", text);
    }
    return true;
}

stock Net_SetClientCheckPending(const playerid, const bool:pending)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return 0;
    }
    Net_ClientCheckPending[playerid] = pending;
    return 1;
}

stock bool:Net_IsClientCheckPending(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS && Net_ClientCheckPending[playerid];
}
