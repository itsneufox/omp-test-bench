/*
    !        neufox's Base Script: Misc API
    *        Created by itsneufox

    ?        Description:
             Small helpers used everywhere: chat messages, player names and
             kicking a player safely.
*/
// ==============================================================================================================================================================
// Chat messages
//
// These are macros, so they work exactly like open.mp's SendClientMessage,
// formatting included:
//
//     SendInfoMessage(playerid, "You have $%d.", money);
//     SendErrorMessage(playerid, "That player is not connected.");
//     SendUsageMessage(playerid, "/pm [player] [message]");
//
// The message must start with a "string literal" (text in quotes) because the
// prefix is glued onto it when the script compiles.
// ==============================================================================================================================================================
#define SendInfoMessage(%0,%1)      SendClientMessage(%0, COLOUR_WHITE, EMBED_BLUE "[INFO] " EMBED_WHITE %1)
#define SendSuccessMessage(%0,%1)   SendClientMessage(%0, COLOUR_WHITE, EMBED_GREEN "[OK] " EMBED_WHITE %1)
#define SendErrorMessage(%0,%1)     SendClientMessage(%0, COLOUR_WHITE, EMBED_RED "[ERROR] " EMBED_WHITE %1)
#define SendUsageMessage(%0,%1)     SendClientMessage(%0, COLOUR_WHITE, EMBED_YELLOW "[USAGE] " EMBED_WHITE %1)
#define SendAdminMessage(%0,%1)     SendClientMessage(%0, COLOUR_WHITE, EMBED_RED "[ADMIN] " EMBED_WHITE %1)

// ==============================================================================================================================================================
// Players
// ==============================================================================================================================================================

// Returns a player's name, so it can be used directly inside other calls:
//     SendInfoMessage(playerid, "Hello %s!", ReturnPlayerName(playerid));
stock ReturnPlayerName(const playerid)
{
    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof(name));
    return name;
}

// Kick() runs instantly, so any message sent just before it never reaches the
// player. This waits a moment first so they can read why they were kicked.
static Misc_KickTimer[MAX_PLAYERS] = { INVALID_TIMER, ... };
static Misc_BanTimer[MAX_PLAYERS] = { INVALID_TIMER, ... };

// Called on disconnect and connect. A timer belongs to a connection, not to
// whichever player happens to occupy its slot when the timer fires.
stock Misc_ResetPlayerTimers(const playerid)
{
    if (Misc_KickTimer[playerid] != INVALID_TIMER) KillTimer(Misc_KickTimer[playerid]);
    if (Misc_BanTimer[playerid] != INVALID_TIMER) KillTimer(Misc_BanTimer[playerid]);
    Misc_KickTimer[playerid] = INVALID_TIMER;
    Misc_BanTimer[playerid] = INVALID_TIMER;
    return 1;
}

stock KickWithDelay(const playerid, const delay_ms = 250)
{
    if (!IsPlayerConnected(playerid)) return 0;
    if (Misc_KickTimer[playerid] != INVALID_TIMER) KillTimer(Misc_KickTimer[playerid]);
    Misc_KickTimer[playerid] = SetTimerEx("Misc_DoKick", delay_ms, false, "i", playerid);
    return 1;
}

forward Misc_DoKick(playerid);
public Misc_DoKick(playerid)
{
    Misc_KickTimer[playerid] = INVALID_TIMER;
    if (IsPlayerConnected(playerid))
    {
        Kick(playerid);
    }
    return 1;
}

// Same idea for bans. open.mp saves the ban (by IP) in bans.json.
stock BanWithDelay(const playerid, const reason[], const delay_ms = 250)
{
    if (!IsPlayerConnected(playerid)) return 0;
    if (Misc_BanTimer[playerid] != INVALID_TIMER) KillTimer(Misc_BanTimer[playerid]);
    Misc_BanTimer[playerid] = SetTimerEx("Misc_DoBan", delay_ms, false, "is", playerid, reason);
    return 1;
}

forward Misc_DoBan(playerid, const reason[]);
public Misc_DoBan(playerid, const reason[])
{
    Misc_BanTimer[playerid] = INVALID_TIMER;
    if (IsPlayerConnected(playerid))
    {
        BanEx(playerid, reason);
    }
    return 1;
}
