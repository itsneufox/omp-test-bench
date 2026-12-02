/*
    !        neufox's OMP Test Bench: Vehicles Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp vehicle native as something you can try in game,
             on vehicles of your own. /vehhelp lists the commands; they live
             in the commands_ files.
*/
// ==============================================================================================================================================================
#include "source/playground/vehicles/api"

#include <pp_hooks>

#include "source/playground/vehicles/commands_manage"
#include "source/playground/vehicles/commands_state"
#include "source/playground/vehicles/commands_look"
#include "source/playground/vehicles/commands_info"
#include "source/playground/vehicles/help"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================

// Called by /cleanup and when the player leaves (server/world).
hook OnPlaygroundCleanup(playerid)
{
    PgVehicle_DestroyAll(playerid);
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    PgVehicle_DestroyAll(playerid);
    return 0;
}

hook OnGameModeExit()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        PgVehicle_DestroyAll(playerid);
    }
    return 0;
}
