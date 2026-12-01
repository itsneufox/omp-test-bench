/*
    !        neufox's Base Script: Spawns Module
    *        Created by itsneufox

    ?        Description:
             Skips GTA's class selection, spawns players once they log in and
             sends them to a random spawn point after they die.
*/
// ==============================================================================================================================================================
#include "source/player/spawns/api"

#include <pp_hooks>

// A real callback is required here: a zero hook return continues the chain
// instead of vetoing the spawn request.
public OnPlayerRequestSpawn(playerid)
{
    return Player_IsLoggedIn(playerid);
}

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerRequestClass(playerid, classid)
{
    #pragma unused classid

    // Not logged in yet: hide the class selection screen behind the login view.
    if (!Player_IsLoggedIn(playerid))
    {
        Spawn_ShowLoginScreen(playerid);
    }
    return 0;
}

hook OnPlayerLogin(playerid, bool:is_new_account)
{
    #pragma unused is_new_account
    Spawn_Player(playerid);
    return 0;
}

hook OnPlayerSpawn(playerid)
{
    if (!Player_IsLoggedIn(playerid))
    {
        Spawn_ShowLoginScreen(playerid);
        return 0;
    }

    SetPlayerInterior(playerid, Player_GetSavedInterior(playerid));
    SetPlayerVirtualWorld(playerid, 0);
    SetPlayerSkin(playerid, Player_GetSkin(playerid));

    // The money on screen resets on every spawn, so put the real amount back.
    Player_SetMoney(playerid, Player_GetMoney(playerid));
    Player_SetScore(playerid, Player_GetScore(playerid));
    return 0;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    #pragma unused killerid, reason

    // Respawn somewhere random (outside, so interior 0).
    new Float:x, Float:y, Float:z, Float:angle;
    Spawn_GetRandomPoint(x, y, z, angle);

    Spawn_SetNextSpawn(playerid, x, y, z, angle);
    Player_SetSavedPos(playerid, x, y, z, angle);
    Player_SetSavedInterior(playerid, 0);
    return 0;
}
