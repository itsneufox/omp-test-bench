/*
    !        neufox's OMP Test Bench: Network Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every network, query and HTTP native against its open.mp
             docs page. The test server has no network component, so most
             of these hit their failure paths or the NPC network (NPCs are
             real players: 127.0.0.1, no traffic). Kicks and the HTTP answer
             take a server tick, so that part runs on its own "thread"
             (NetTest_Async). No test request leaves the machine: HTTP gets
             an invalid method, which the server refuses without connecting.
*/

// tests/fuzz.pwn swaps Kick, BanEx and IsPlayerAdmin for counters. These
// call the real natives, then put the swaps back for everything after.
#undef Kick
#undef BanEx
#undef IsPlayerAdmin
static stock bool:NetTest_Kick(const playerid) { return Kick(playerid); }
static stock bool:NetTest_BanEx(const playerid, const reason[]) { return BanEx(playerid, reason); }
static stock bool:NetTest_IsPlayerAdmin(const playerid) { return IsPlayerAdmin(playerid); }
#define Kick Test_Kick
#define BanEx Test_Ban
#define IsPlayerAdmin Test_IsAdmin

// SendRconCommandf is a deprecated spelling of SendRconCommand: calling it by
// name is warning 234 (an error with -E). This calls it straight through SYSREQ.
#define NET_LEGACY1:%0(%1) __emit(push.s %1, push.c 4, sysreq.c %0, stack 8)
static stock bool:NetTest_SendRconCommandf(const command[]) { return bool:NET_LEGACY1:SendRconCommandf(command); }

static NetTest_HttpIndex = -1, NetTest_HttpCode = -1, NetTest_HttpCalls;

forward NetTest_OnHttp(index, response_code, const data[]);
public NetTest_OnHttp(index, response_code, const data[])
{
    #pragma unused data
    NetTest_HttpIndex = index;
    NetTest_HttpCode = response_code;
    NetTest_HttpCalls++;
    return 1;
}

static stock NetTest_Info(const npcid)
{
    new text[64];

    // NPCs join through the NPC network from 127.0.0.1.
    text = "unchanged";
    Test_Check(GetPlayerIp(npcid, text) == 9 && !strcmp(text, "127.0.0.1"), "network: GetPlayerIp gives an NPC's 127.0.0.1 and its length");
    // docs: "the player's Raw IP address as integer", no byte order. open.mp
    // gives it in network order read as little-endian: 127.0.0.1 is 0x0100007F.
    Test_Check(GetPlayerRawIp(npcid) == 0x0100007F, "network: GetPlayerRawIp is 127.0.0.1 as 0x0100007F");
    new raw_text[16];
    Net_FormatRawIp(GetPlayerRawIp(npcid), raw_text);
    Test_Check(!strcmp(raw_text, "127.0.0.1"), "network: Net_FormatRawIp turns it back into text");
    new const ip_port_length = NetStats_GetIpPort(npcid, text);
    Test_Check(ip_port_length == strlen(text) && strcmp(text, "127.0.0.1:", false, 10) == 0 && ip_port_length > 10, "network: NetStats_GetIpPort gives 127.0.0.1:port");
    // docs: "The string the version gets stored in will be empty if playerid is an NPC."
    text = "";
    Test_Check(GetPlayerVersion(npcid, text) == 0 && text[0] == EOS, "network: GetPlayerVersion is empty for an NPC");
    text = "";
    new const serial_length = gpci(npcid, text);
    Test_Check(serial_length == strlen(text), "network: gpci returns the serial's length");
    new other[64];
    Test_Check(GPCI(npcid, other) == serial_length && !strcmp(text, other), "network: GPCI is gpci");
    Test_Check(GetPlayerPing(npcid) == 0, "network: GetPlayerPing is 0 for an NPC (no network)");

    // The NPC network keeps no statistics: everything is 0.
    Test_Check(NetStats_GetConnectedTime(npcid) == 0, "network: NetStats_GetConnectedTime is 0 for an NPC");
    Test_Check(NetStats_MessagesReceived(npcid) == 0 && NetStats_BytesReceived(npcid) == 0, "network: NetStats received counters are 0 for an NPC");
    Test_Check(NetStats_MessagesSent(npcid) == 0 && NetStats_BytesSent(npcid) == 0, "network: NetStats sent counters are 0 for an NPC");
    Test_Check(NetStats_MessagesRecvPerSecond(npcid) == 0 && NetStats_PacketLossPercent(npcid) == 0.0, "network: NetStats per-second and packet loss are 0 for an NPC");
    Test_Check(NetStats_ConnectionStatus(npcid) == CONNECTION_STATUS_NO_ACTION && GetPlayerConnectMode(npcid) == CONNECTION_STATUS_NO_ACTION, "network: NetStats_ConnectionStatus / GetPlayerConnectMode are NO_ACTION for an NPC");
    new stats[600];
    Test_Check(GetPlayerNetworkStats(npcid, stats) && strfind(stats, "Network Active: 0") != -1 && strfind(stats, "Packetloss: 0.0%") != -1, "network: GetPlayerNetworkStats writes the stats text");
    // docs: GetNetworkStats always returns 1. Without the network component
    // open.mp 1.6.7 fills the counters with uninitialised memory (random
    // numbers), so only the text's start is checked.
    Test_Check(GetNetworkStats(stats) && strfind(stats, "Server Ticks: ") == 0 && strfind(stats, "Packetloss: ") != -1, "network: GetNetworkStats writes the server stats text");

    // RCON admin: on, then off again.
    Test_Check(!NetTest_IsPlayerAdmin(npcid), "network: IsPlayerAdmin is false for a new NPC");
    Test_Check(SetPlayerAdmin(npcid, true) && NetTest_IsPlayerAdmin(npcid), "network: SetPlayerAdmin true makes it an RCON admin");
    Test_Check(SetPlayerAdmin(npcid, false) && !NetTest_IsPlayerAdmin(npcid), "network: SetPlayerAdmin false takes it away");

    // docs: SendClientCheck is 1 for a connected player (an NPC never answers).
    Test_Check(SendClientCheck(npcid, NET_CLIENT_CHECK_TYPE, 0, 0, 4), "network: SendClientCheck succeeds for an NPC");
    return 1;
}

// Players outside open.mp's pool: the simulated player 0, INVALID_PLAYER_ID and out-of-range IDs.
static stock NetTest_BadPlayers()
{
    new const bad_players[] = { 0, INVALID_PLAYER_ID, -1, MAX_PLAYERS };
    new text[64], stats[600];
    for (new i; i < sizeof(bad_players); i++)
    {
        new const bad = bad_players[i];
        text = "unchanged";
        // docs: GetPlayerIp is -1 and GetPlayerVersion 0 if the player doesn't exist.
        Test_Check(GetPlayerIp(bad, text) == -1 && !strcmp(text, "unchanged"), "network: GetPlayerIp is -1 for a bad player");
        Test_Check(GetPlayerVersion(bad, text) == 0, "network: GetPlayerVersion is 0 for a bad player");
        Test_Check(gpci(bad, text) == 0 && GPCI(bad, text) == 0, "network: gpci is 0 for a bad player");
        // The docs don't give failure values: these are open.mp's.
        Test_Check(GetPlayerRawIp(bad) == 0 && GetPlayerPing(bad) == -1, "network: GetPlayerRawIp is 0 and GetPlayerPing -1 for a bad player");
        Test_Check(NetStats_GetIpPort(bad, text) == -1 && !strcmp(text, "unchanged"), "network: NetStats_GetIpPort is -1 for a bad player");
        // docs: 0 if the player isn't connected.
        Test_Check(NetStats_GetConnectedTime(bad) == 0 && NetStats_MessagesReceived(bad) == 0 && NetStats_BytesReceived(bad) == 0, "network: NetStats counters are 0 for a bad player");
        Test_Check(NetStats_MessagesSent(bad) == 0 && NetStats_BytesSent(bad) == 0 && NetStats_MessagesRecvPerSecond(bad) == 0, "network: NetStats sent counters are 0 for a bad player");
        Test_Check(NetStats_PacketLossPercent(bad) == 0.0, "network: NetStats_PacketLossPercent is 0.0 for a bad player");
        Test_Check(NetStats_ConnectionStatus(bad) == CONNECTION_STATUS_NO_ACTION && GetPlayerConnectMode(bad) == CONNECTION_STATUS_NO_ACTION, "network: connection status is 0 for a bad player");
        // docs: GetPlayerNetworkStats always returns 1; open.mp 1.6.7 returns 0 for a player that isn't there.
        Test_Check(!GetPlayerNetworkStats(bad, stats), "network: GetPlayerNetworkStats is false for a bad player");
        // docs: SendClientCheck is 0 when the player isn't connected.
        Test_Check(!SendClientCheck(bad, NET_CLIENT_CHECK_TYPE, 0, 0, 4), "network: SendClientCheck is false for a bad player");
        Test_Check(!NetTest_IsPlayerAdmin(bad) && !SetPlayerAdmin(bad, true) && !NetTest_IsPlayerAdmin(bad), "network: no RCON admin for a bad player");
        // docs: Kick "always returns 1, even if the function failed"; open.mp 1.6.7 returns 0.
        Test_Check(!NetTest_Kick(bad), "network: Kick is false for a bad player");
        // docs: Ban/BanEx "don't return any specific values"; open.mp returns 0 here.
        Test_Check(!Ban(bad) && !NetTest_BanEx(bad, "test"), "network: Ban and BanEx are false for a bad player");
    }
    return 1;
}

static stock NetTest_Server()
{
    // BlockIpAddress / UnBlockIpAddress act on the network components (none
    // here), so they succeed but nothing is banned. A TEST-NET-3 address.
    Test_Check(!IsBanned("203.0.113.77"), "network: IsBanned is false for an address nobody banned");
    Test_Check(BlockIpAddress("203.0.113.77", 1000), "network: BlockIpAddress succeeds");
    Test_Check(!IsBanned("203.0.113.77"), "network: a block isn't a ban (IsBanned reads bans.json)");
    Test_Check(UnBlockIpAddress("203.0.113.77"), "network: UnBlockIpAddress succeeds");
    Test_Check(BlockIpAddress("203.0.113.*", 1000) && UnBlockIpAddress("203.0.113.*"), "network: wildcards are accepted");
    // docs: no specific return values; open.mp refuses an empty address.
    Test_Check(!BlockIpAddress("", 1000) && !UnBlockIpAddress(""), "network: an empty address is refused");
    Test_Check(!IsBanned(""), "network: IsBanned is false for an empty address");

    // SendRconCommand reaches OnRconCommand (docs), which the module answers.
    new echo[144];
    Test_Check(SendRconCommand(NET_RCON_ECHO " %d %s", -1, "hello 100%"), "network: SendRconCommand returns true");
    Net_GetLastRconEcho(echo);
    Test_Check(!strcmp(echo, NET_RCON_ECHO " -1 hello 100%"), "network: SendRconCommand formats and calls OnRconCommand");
    Test_Check(NetTest_SendRconCommandf(NET_RCON_ECHO " -1 legacy") && Net_GetLastRconEcho(echo) && !strcmp(echo, NET_RCON_ECHO " -1 legacy"), "network: SendRconCommandf (deprecated) does the same");
    // docs: "always returns 1"; open.mp 1.6.7 returns 0 for an empty command.
    Test_Check(!SendRconCommand(""), "network: SendRconCommand is false for an empty command");
    Test_Check(!Net_HandleRconEcho("pgechox 1 a") && !Net_HandleRconEcho("") && !Net_HandleRconEcho("echo hi") && Net_HandleRconEcho(NET_RCON_ECHO " 1 a"), "network: only " NET_RCON_ECHO " commands are handled");

    // API checks.
    new ip[24];
    Test_Check(Net_MakeBlockIp(1, ip) && !strcmp(ip, NET_BLOCK_PREFIX "1") && Net_MakeBlockIp(254, ip), "network: Net_MakeBlockIp in range");
    Test_Check(!Net_MakeBlockIp(0, ip) && !Net_MakeBlockIp(255, ip) && !Net_MakeBlockIp(-1, ip) && ip[0] == EOS, "network: Net_MakeBlockIp refuses 0, 255, -1");
    new const bad_players[] = { -1, MAX_PLAYERS, cellmin };
    for (new i; i < sizeof(bad_players); i++)
    {
        Test_Check(!Net_SendHttp(bad_players[i], UNKNOWN_HTTP_METHOD) && Net_GetHttpResponse(bad_players[i]) == -1, "network: bad player IDs send no HTTP");
        Test_Check(Net_ResetPlayer(bad_players[i]) == 0 && !Net_HasBannedNpc(bad_players[i]) && Net_SetBannedNpc(bad_players[i], true) == 0, "network: bad player IDs are ignored");
        Test_Check(Net_SetClientCheckPending(bad_players[i], true) == 0 && !Net_IsClientCheckPending(bad_players[i]), "network: bad player IDs have no client check");
    }
    return 1;
}

static stock NetTest_Commands(const player)
{
    // Without an NPC, the NPC commands do nothing.
    Test_Command("netkick", "", player);
    Test_Command("netbannpc", "", player);
    Test_Check(!Net_HasBannedNpc(player), "network: /netbannpc without an NPC bans nothing");
    Test_Command("netrcon", "from a command", player);
    new echo[144], expected[144];
    Net_GetLastRconEcho(echo);
    format(expected, sizeof(expected), NET_RCON_ECHO " %d from a command", player);
    Test_Check(!strcmp(echo, expected), "network: /netrcon goes through OnRconCommand");
    Test_Command("netclientcheck", "", player);
    Test_Check(!Net_IsClientCheckPending(player), "network: /netclientcheck fails for a player outside the pool");
    return 1;
}

static const Net_TestCommands[][] =
{
    "nethelp", "netinfo", "netstats", "netplayerstats", "netserverstats", "netisadmin",
    "netisbanned", "netkick", "netbannpc", "netnpcadmin", "netblockip", "netunblockip",
    "netrcon", "netclientcheck", "nethttp"
};

#include <pp_hooks>
hook OnTestBench()
{
    // A simulated player outside open.mp's pool: other modules' NPCs may be
    // using any ID, so skip those.
    new player = 34;
    while (player < MAX_PLAYERS - 1 && NPC_IsValid(player)) player++;
    Test_ResetPlayer(player);
    pawn_call_public("OnPlayerConnect", "d", player);

    NetTest_BadPlayers();
    NetTest_Server();
    NetTest_Commands(player);
    for (new i; i < sizeof(Net_TestCommands); i++)
    {
        Test_CheckCommand(Net_TestCommands[i], ADMIN_LEVEL_NONE);
        Test_FuzzCommand(Net_TestCommands[i]);
    }

    Test_BeginAsync();
    pawn_call_public("NetTest_Async", "d", player);
    return 0;
}

forward NetTest_Async(player);
public NetTest_Async(player)
{
    new const npc_info = NPC_Create("NetTestInfo");
    new const npc_kick = NPC_Create("NetTestKick");
    new const npc_ban = NPC_Create("NetTestBan");
    Test_Check(NPC_IsValid(npc_info) && NPC_IsValid(npc_kick) && NPC_IsValid(npc_ban), "network: test NPCs created");
    if (NPC_IsValid(npc_info))
    {
        NetTest_Info(npc_info);
    }

    // HTTP: docs: 1 on success. An invalid method is answered with an error
    // code (no connection is made) on a later tick, with our index.
    Test_Check(HTTP(4242, UNKNOWN_HTTP_METHOD, "http://203.0.113.1/", "", "NetTest_OnHttp") == 1, "network: HTTP returns 1");
    // /nethttp bad goes through the same path for the player.
    Test_Command("nethttp", "bad", player);
    Test_Check(Net_IsHttpPending(player), "network: /nethttp bad is waiting for its answer");
    Test_Command("nethttp", "bad", player);
    Test_Check(Net_IsHttpPending(player), "network: only one request per player at a time");

    // Kick and ban (the bans list starts empty: a new temp folder per run).
    if (NPC_IsValid(npc_kick) && NPC_IsValid(npc_ban))
    {
        Test_Check(!IsBanned("127.0.0.1"), "network: 127.0.0.1 isn't banned to begin with");
        Test_Check(NetTest_Kick(npc_kick), "network: Kick is true for an NPC");
        Test_Check(NetTest_BanEx(npc_ban, "network test"), "network: BanEx is true for an NPC");
        Test_Check(IsBanned("127.0.0.1"), "network: IsBanned is true for the banned NPC's address");
        // docs: ClearBanList is true on success. Clear straight away, so no
        // other NPC is turned away by the ban.
        Test_Check(ClearBanList() && !IsBanned("127.0.0.1"), "network: ClearBanList removes the ban");
    }

    for (new waited; waited < 500 && (NetTest_HttpCalls == 0 || Net_IsHttpPending(player)); waited += 20)
    {
        wait_ms(20);
    }
    Test_Check(NetTest_HttpCalls == 1 && NetTest_HttpIndex == 4242, "network: the HTTP callback gets its index back");
    // HTTP_ERROR_* (1-6) aren't what comes back: open.mp gives the HTTP library's error (7, cancelled).
    printf("[TEST] note: HTTP with an invalid method answered %d", NetTest_HttpCode);
    Test_Check(NetTest_HttpCode != 200 && NetTest_HttpCode > 0, "network: the HTTP callback gets an error code");
    Test_Check(!Net_IsHttpPending(player) && Net_GetHttpResponse(player) == NetTest_HttpCode, "network: /nethttp got the same answer");
    Test_Check(!NPC_IsValid(npc_kick), "network: the kicked NPC is gone");
    Test_Check(!NPC_IsValid(npc_ban), "network: the banned NPC is gone");

    // Ban (no reason) last, on the info NPC, cleared at once.
    if (NPC_IsValid(npc_info))
    {
        Test_Check(Ban(npc_info) && IsBanned("127.0.0.1") && ClearBanList() && !IsBanned("127.0.0.1"), "network: Ban bans an NPC's address");
        wait_ms(20);
        Test_Check(!NPC_IsValid(npc_info), "network: the banned NPC is gone");
    }

    // Anything still here (if a kick didn't work).
    if (NPC_IsValid(npc_info)) NPC_Destroy(npc_info);
    if (NPC_IsValid(npc_kick)) NPC_Destroy(npc_kick);
    if (NPC_IsValid(npc_ban)) NPC_Destroy(npc_ban);
    pawn_call_public("OnPlayerDisconnect", "dd", player, 1);
    Test_ResetPlayer(player);
    Test_Connected[player] = false;
    Test_EndAsync();
    return 1;
}
