/*
    !        neufox's Base Script: Operation API
    *        Created by itsneufox

    ?        Description:
             Keeps players out while the server isn't ready.

             When the gamemode starts, the server is "locked": the join
             password is swapped for a random one nobody knows, and the
             hostname shows why, e.g. "neufox's Base Script [Starting]".
             When startup finishes (the database is connected and its setup
             queries are done), the server unlocks: the password from
             config.json and the normal hostname come back, and OnServerReady
             is called.

             If something fatal happens (say MySQL is down), call Server_Lock
             with a reason. The server stays up so you can read the console,
             but nobody can join a broken server, and anyone already online
             is told why and kicked (unless you pass kick_players = false).
*/
// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
#define SERVER_STARTUP_CHECK_MS     (500)   // How often to check if startup finished
#define SERVER_STARTUP_TIMEOUT_MS   (30000) // Give up and stay locked after this long

static bool:Server_Locked = false;
static bool:Server_Ready = false;
static bool:Server_Failed = false; // A real problem locked the server: never auto-unlock
static Server_ConfiguredPassword[64];
static Server_ConfiguredName[64];
static bool:Server_ConfigCaptured = false;
static Server_StartupTimer = INVALID_TIMER;
static Server_StartupBeganAt = 0;

forward Server_CheckStartup();

// These live in database/api.inc, which is included after this file. Telling
// the compiler about them up front avoids a "used before definition" warning.
forward bool:Database_IsConnected();
forward MySQL:Database_GetHandle();

// ==============================================================================================================================================================
// Custom callback: OnServerReady
//
// Called once, when startup has finished and players are allowed in. Hook it
// for anything that needs the database to be fully set up first.
// ==============================================================================================================================================================
forward OnServerReady();
public OnServerReady()
{
    return 1;
}

// ==============================================================================================================================================================
// Getters
// ==============================================================================================================================================================
stock bool:Server_IsLocked()
{
    return Server_Locked;
}

stock bool:Server_IsReady()
{
    return Server_Ready;
}

// ==============================================================================================================================================================
// Locking
// ==============================================================================================================================================================
static stock Server_SetRandomPassword()
{
    new command[48];
    format(command, sizeof(command), "password %08x%08x%08x", random(cellmax), random(cellmax), random(cellmax));
    SendRconCommand(command);
    return 1;
}

stock Server_RestoreAccess()
{
    new command[96];

    // "password 0" means "no password" to the server.
    if (isnull(Server_ConfiguredPassword))
    {
        SendRconCommand("password 0");
    }
    else
    {
        format(command, sizeof(command), "password %s", Server_ConfiguredPassword);
        SendRconCommand(command);
    }

    format(command, sizeof(command), "name %s", Server_ConfiguredName);
    SendRconCommand(command);
    return 1;
}

static stock Server_ApplyLock(const reason[])
{
    Server_Locked = true;
    Server_SetRandomPassword();

    new command[96];
    format(command, sizeof(command), "name %s [%s]", Server_ConfiguredName, reason);
    SendRconCommand(command);

    printf("  [SERVER] Locked: %s", reason);
    return 1;
}

// Locks the server because something is broken, and shows `reason` in the
// hostname. It stays locked until you call Server_Unlock (or restart).
//
// Players already online are told why and kicked, because a broken server
// can't save their progress. Pass `kick_players = false` to let them stay
// (they can keep playing, only new players are kept out).
stock Server_Lock(const reason[], const bool:kick_players = true)
{
    Server_Failed = true;
    Server_StopStartupCheck();
    Server_ApplyLock(reason);

    if (kick_players)
    {
        for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
        {
            if (!IsPlayerConnected(playerid) || IsPlayerNPC(playerid))
            {
                continue;
            }

            SendClientMessage(playerid, COLOUR_RED, "The server has been locked (%s). Please come back later.", reason);
            KickWithDelay(playerid);
        }
    }
    return 1;
}

stock Server_Unlock()
{
    if (!Server_Ready || !Database_IsConnected()) return 0;
    Server_Locked = false;
    Server_Failed = false;
    Server_RestoreAccess();
    print("  [SERVER] Unlocked.");
    return 1;
}

// ==============================================================================================================================================================
// Startup
// ==============================================================================================================================================================

// Remembers the real password and hostname, then locks until startup is done.
stock Server_BeginStartup()
{
    // Capture once per script load. On exit we restore these values so a
    // fresh AMX after gmx also captures the configured access settings.
    if (!Server_ConfigCaptured)
    {
        GetConsoleVarAsString("password", Server_ConfiguredPassword, sizeof(Server_ConfiguredPassword));
        GetConsoleVarAsString("name", Server_ConfiguredName, sizeof(Server_ConfiguredName));

        if (isnull(Server_ConfiguredName))
        {
            strcopy(Server_ConfiguredName, SERVER_NAME);
        }
        Server_ConfigCaptured = true;
    }

    Server_Ready = false;
    Server_Failed = false;
    Server_ApplyLock("Starting");

    Server_StartupBeganAt = GetTickCount();
    Server_StartupTimer = SetTimer("Server_CheckStartup", SERVER_STARTUP_CHECK_MS, true);
    return 1;
}

stock Server_StopStartupCheck()
{
    if (Server_StartupTimer != INVALID_TIMER)
    {
        KillTimer(Server_StartupTimer);
        Server_StartupTimer = INVALID_TIMER;
    }
    return 1;
}

public Server_CheckStartup()
{
    // Already done, or a real problem locked the server: stop checking.
    if (Server_Ready || Server_Failed)
    {
        return Server_StopStartupCheck();
    }

    if (GetTickCount() - Server_StartupBeganAt > SERVER_STARTUP_TIMEOUT_MS)
    {
        return Server_Lock("Startup timeout");
    }

    // Wait for the database to connect and finish the CREATE TABLE queries.
    if (!Database_IsConnected() || mysql_unprocessed_queries(Database_GetHandle()) > 0)
    {
        return 1;
    }

    Server_StopStartupCheck();
    Server_Ready = true;
    Server_Unlock();

    print("  [SERVER] Startup complete, players can join.");
    pawn_call_public("OnServerReady", "");
    return 1;
}
