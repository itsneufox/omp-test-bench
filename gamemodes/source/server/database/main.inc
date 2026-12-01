/*
    !        neufox's Base Script: Database Module
    *        Created by itsneufox

    ?        Description:
             Opens the MySQL connection when the server starts. Included before
             the gameplay modules, so they can create their tables in their own
             OnGameModeInit hook.

             The connection is closed by database/close.inc, which is included
             at the very end of entry.inc. That way every module gets to save
             its data in OnGameModeExit before the connection goes away.
*/
// ==============================================================================================================================================================
#include "source/server/database/api"

#include <pp_hooks>

#define DATABASE_HEARTBEAT_MS (10000)
static Database_HeartbeatTimer = INVALID_TIMER;
forward Database_Heartbeat();
public Database_Heartbeat()
{
    // A query detects a dropped connection even when no players are saving.
    if (Database_IsConnected()) Database_Execute("SELECT 1");
    return 1;
}

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnGameModeInit()
{
    // If this fails, Database_Connect locks the server (see operation/api.inc),
    // so nobody can join until MySQL is fixed and the server restarted.
    if (Database_Connect()) Database_HeartbeatTimer = SetTimer("Database_Heartbeat", DATABASE_HEARTBEAT_MS, true);
    return 0;
}

hook OnGameModeExit()
{
    if (Database_HeartbeatTimer != INVALID_TIMER)
    {
        KillTimer(Database_HeartbeatTimer);
        Database_HeartbeatTimer = INVALID_TIMER;
    }
    return 0;
}

hook OnQueryError(errorid, const error[], const callback[], const query[], MySQL:handle)
{
    if (handle != Database_GetHandle()) return 0;
    printf("  [DATABASE] Query failed (error %d): %s", errorid, error);
    printf("  [DATABASE] Query: %s", query);

    if (!strcmp(callback, "Database_OnQueryFinished"))
    {
        Database_FailOldestPendingQuery();
    }
    if (errorid == 2002 || errorid == 2003 || errorid == 2006 || errorid == 2013 || errorid == 2055)
    {
        Database_MarkOffline();
    }
    else if (!Server_IsReady())
    {
        Server_Lock("Database setup failed");
    }
    return 0;
}
