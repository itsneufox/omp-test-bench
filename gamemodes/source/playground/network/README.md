# Network Playground

Every open.mp network, ban, RCON and HTTP native (`omp_network.inc`, `omp_http.inc`) as a command, and tests that check each one against its docs page. `/nethelp` lists the commands.

## Rules

Everyone can use the playground, so the commands only touch what can't hurt anyone:

- Info and stats only for yourself or your own NPC (`/createnpc`): other players' IPs and serials stay private.
- Kick, ban and RCON admin only for your own NPC. NPCs come from 127.0.0.1, which the network never blocks; a ban still adds a line to `bans.json`, so `/netbannpc` works once per player per visit and is announced.
- IP blocks only for `203.0.113.x` (TEST-NET-3, never a real address), for at most 60 s, announced.
- `/netrcon` only sends `pgecho [your id] [text]`, which this module's `OnRconCommand` hook answers.
- `/nethttp` only requests `NET_HTTP_URL` (`https://open.mp/`), one request per player at a time. `bad` sends `UNKNOWN_HTTP_METHOD`, which the server answers with an error without connecting anywhere.
- `ClearBanList` has no command: it would wipe the server's real bans. It's covered by `tests.inc`.

## Commands

All commands are level 0 (everyone).

| Command | Natives |
|---------|---------|
| `/nethelp` | |
| `/netinfo [me/npc]` | `GetPlayerVersion`, `gpci` (`GPCI`), `GetPlayerIp`, `GetPlayerRawIp`, `NetStats_GetIpPort`, `GetPlayerPing` |
| `/netstats [me/npc]` | `NetStats_GetConnectedTime`, `NetStats_ConnectionStatus`, `GetPlayerConnectMode`, `NetStats_PacketLossPercent`, `NetStats_MessagesReceived`, `NetStats_BytesReceived`, `NetStats_MessagesRecvPerSecond`, `NetStats_MessagesSent`, `NetStats_BytesSent` |
| `/netplayerstats [me/npc]` | `GetPlayerNetworkStats` |
| `/netserverstats` | `GetNetworkStats` |
| `/netisadmin [playerid]` | `IsPlayerAdmin` |
| `/netnpcadmin [1 or 0]` | `SetPlayerAdmin` (your NPC) |
| `/netkick` | `Kick` (your NPC) |
| `/netbannpc [reason]` | `Ban`, or `BanEx` with a reason (your NPC) |
| `/netblockip [1-254] [seconds]` | `BlockIpAddress` |
| `/netunblockip [1-254]` | `UnBlockIpAddress` |
| `/netisbanned [ip]` | `IsBanned` |
| `/netrcon [text]` | `SendRconCommand` (`SendRconCommandf` is the same native), `OnRconCommand` |
| `/netclientcheck` | `SendClientCheck` type 72, `OnClientCheckResponse` |
| `/nethttp [head/get/bad]` | `HTTP` |

## Public API

- `Net_GetTarget(playerid, target[])` ("me" or "npc"), `Net_FormatRawIp(raw_ip, output[])`, `Net_MakeBlockIp(last, output[])`.
- `Net_SendHttp(playerid, HTTP_METHOD:method)`, `Net_IsHttpPending(playerid)`, `Net_GetHttpResponse(playerid)`; the answer comes to `Net_OnHttpResponse(index, response_code, data[])`.
- `Net_HandleRconEcho(cmd[])`, `Net_GetLastRconEcho(output[])`.
- `Net_HasBannedNpc`, `Net_SetBannedNpc`, `Net_SetClientCheckPending`, `Net_IsClientCheckPending`, `Net_ResetPlayer`.

## Tests

`tests/fuzz.pwn` replaces `Kick`, `BanEx` and `IsPlayerAdmin` with counters; `tests.inc` `#undef`s them around three small wrappers to test the real natives, then puts them back. The test server has no network component, so the per-player stats are tested on an NPC (NPC network: all zero) and on players outside the pool.

## Docs vs open.mp 1.6.7

- `Kick`: docs say it always returns 1; it returns 0 for a player that isn't there.
- `SendRconCommand`: docs say it always returns 1; it returns 0 for an empty command.
- `GetPlayerNetworkStats`: docs say it always returns 1; it returns 0 for a player that isn't there.
- `GetNetworkStats` without the network component fills the counters with uninitialised memory (random numbers).
- `GetPlayerRawIp` is in network byte order: 127.0.0.1 is `0x0100007F`. `GetPlayerPing` is -1 for a player that isn't there.
- `BlockIpAddress` doesn't make `IsBanned` true (`IsBanned` only reads `bans.json`); empty addresses are refused (docs: no return value).
- `HTTP`: with an invalid method the callback gets 7 (the HTTP library's "cancelled"), not one of the documented `HTTP_ERROR_*` codes (1-6).
- `GetPlayerVersion` on an NPC is empty and returns 0, as documented.
- No docs pages for `SendRconCommandf`, `GPCI`, `GetPlayerConnectMode`.
