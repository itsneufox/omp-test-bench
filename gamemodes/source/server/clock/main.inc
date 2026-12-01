/*
    !        neufox's Base Script: Clock Module
    *        Created by itsneufox

    ?        Description:
             Starts the shared clock and shows it to players as they spawn.
*/
// ==============================================================================================================================================================
#include "source/server/clock/api"

#include <pp_hooks>

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnGameModeInit()
{
    Clock_Start();
    return 0;
}

hook OnGameModeExit()
{
    Clock_Stop();
    return 0;
}

hook OnPlayerSpawn(playerid)
{
    TogglePlayerClock(playerid, true);
    Clock_SyncPlayer(playerid);
    return 0;
}
