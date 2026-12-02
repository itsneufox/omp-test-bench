/*
    !        neufox's OMP Test Bench: Pickups Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp pickup natives as something you can try in game.
             /pickuphelp lists the commands.
*/
// ==============================================================================================================================================================
#include "source/playground/pickups/api"

#include <pp_hooks>

#include "source/playground/pickups/commands"
#include "source/playground/pickups/help"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerConnect(playerid)
{
    PickupPg_ResetPlayer(playerid);
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    PickupPg_ReleaseAll(playerid);
    PickupPg_ResetPlayer(playerid);
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    PickupPg_ReleaseAll(playerid);
    return 0;
}

hook OnPlayerPickUpPickup(playerid, pickupid)
{
    new const owner = PickupPg_GetPickupOwner(pickupid);
    if (owner != INVALID_PLAYER_ID)
    {
        SendInfoMessage(playerid, "You picked up pickup %d (model %d, type %d), made by %s.", pickupid, GetPickupModel(pickupid), GetPickupType(pickupid), ReturnPlayerName(owner));
    }
    return 0;
}

hook OnPlayerPickUpPlayerPickup(playerid, pickupid)
{
    if (PickupPg_OwnsPlayerPickup(playerid, pickupid))
    {
        SendInfoMessage(playerid, "You picked up your player pickup %d (model %d, type %d).", pickupid, GetPlayerPickupModel(playerid, pickupid), GetPlayerPickupType(playerid, pickupid));
    }
    return 0;
}
