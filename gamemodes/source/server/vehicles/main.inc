/*
    !        neufox's Base Script: Vehicles Module
    *        Created by itsneufox

    ?        Description:
             Sets up each player's vehicle list and cleans it up when they
             leave. Spawned vehicles that blow up are removed, not respawned.
*/
// ==============================================================================================================================================================
#include "source/server/vehicles/api"

#include <pp_hooks>

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerConnect(playerid)
{
    Vehicle_InitPlayer(playerid);
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    Vehicle_CleanupPlayer(playerid);
    return 0;
}

// A destroyed vehicle "respawns" at its spawn point. For personal vehicles
// we'd rather it just disappeared.
hook OnVehicleSpawn(vehicleid)
{
    if (Vehicle_GetOwner(vehicleid) != INVALID_PLAYER_ID)
    {
        Vehicle_Destroy(vehicleid);
    }
    return 0;
}
