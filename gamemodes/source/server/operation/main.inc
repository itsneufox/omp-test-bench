/*
    !        neufox's Base Script: Operation Module
    *        Created by itsneufox

    ?        Description:
             Locks the server while it starts, and whenever something fatal
             happens. Included before the database so the lock is already in
             place when MySQL connects.
*/
// ==============================================================================================================================================================
#include "source/server/operation/api"

#include <pp_hooks>

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnGameModeInit()
{
    Server_BeginStartup();
    return 0;
}

hook OnGameModeExit()
{
    Server_StopStartupCheck();
    Server_RestoreAccess();
    return 0;
}
