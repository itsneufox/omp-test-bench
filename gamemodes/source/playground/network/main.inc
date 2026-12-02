/*
    !        neufox's OMP Test Bench: Network Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp network, query and HTTP native as something you can try in game.
             /nethelp lists the commands. What they may touch is limited
             (see api.inc): everyone can use them.
*/
// ==============================================================================================================================================================
#include "source/playground/network/api"

#include <pp_hooks>

#include "source/playground/network/commands_info"
#include "source/playground/network/commands_manage"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerConnect(playerid)
{
    Net_ResetPlayer(playerid);
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    // Nothing to destroy: an HTTP answer that comes back later is ignored.
    Net_SetClientCheckPending(playerid, false);
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    Net_ResetPlayer(playerid);
    return 0;
}

hook OnRconCommand(cmd[])
{
    // Handled: stop here (no "unknown command" message).
    return Net_HandleRconEcho(cmd) ? 1 : 0;
}

hook OnClientCheckResponse(playerid, actionid, memaddr, retndata)
{
    if (Net_IsClientCheckPending(playerid) && actionid == NET_CLIENT_CHECK_TYPE)
    {
        Net_SetClientCheckPending(playerid, false);
        SendInfoMessage(playerid, "OnClientCheckResponse: type %d, address %d, data %d (your computer's uptime).", actionid, memaddr, retndata);
    }
    return 0;
}

// ==============================================================================================================================================================
// Help
// ==============================================================================================================================================================
CMD:nethelp(playerid, params[])
{
    ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, "Network help (yourself or your own NPC only)",
        "/netinfo [me/npc]\tVersion, serial, IP, port, ping (GetPlayerVersion, gpci, GetPlayerIp, ...)\n\
/netstats [me/npc]\tCounters and connection status (NetStats_..., GetPlayerConnectMode)\n\
/netplayerstats [me/npc]\tThe full stats text (GetPlayerNetworkStats)\n\
/netserverstats\tThe server's stats text (GetNetworkStats)\n\
/netisadmin [playerid]\tRCON admin? (IsPlayerAdmin)\n\
/netnpcadmin [1 or 0]\tMake your NPC RCON admin or not (SetPlayerAdmin)\n\
/netkick\tKick your NPC (Kick)\n\
/netbannpc [reason]\tBan your NPC, once per visit (Ban, BanEx)\n\
/netblockip [1-254] [seconds]\tBlock 203.0.113.x for up to 60 s (BlockIpAddress)\n\
/netunblockip [1-254]\tUnblock it (UnBlockIpAddress)\n\
/netisbanned [ip]\tIn bans.json? (IsBanned)\n\
/netrcon [text]\tEcho text through RCON and OnRconCommand (SendRconCommand)\n\
/netclientcheck\tAsk your game for its uptime (SendClientCheck)\n\
/nethttp [head/get/bad]\tRequest " NET_HTTP_URL " (HTTP); bad: an invalid method",
        "Close"
    );
    return 1;
}
