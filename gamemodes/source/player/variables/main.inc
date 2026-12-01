/*
    !        neufox's Base Script: Player Variables Module
    *        Created by itsneufox

    ?        Description:
             Holds the player data, clears it whenever someone connects and
             keeps the spawned/kills/deaths values up to date.
*/
// ==============================================================================================================================================================
#include "source/player/variables/enum"
#include "source/player/variables/api"

#include <pp_hooks>

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerConnect(playerid)
{
    PlayerVariables_Reset(playerid);
    return 0;
}

hook OnPlayerSpawn(playerid)
{
    Player_SetSpawned(playerid, Player_IsLoggedIn(playerid));
    return 0;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    #pragma unused reason
    if (!Player_IsLoggedIn(playerid)) return 0;
    Player_SetSpawned(playerid, false);
    if (Player_GetDeaths(playerid) < cellmax) Player_SetDeaths(playerid, Player_GetDeaths(playerid) + 1);

    if (killerid != playerid && Player_IsLoggedIn(killerid))
    {
        if (Player_GetKills(killerid) < cellmax) Player_SetKills(killerid, Player_GetKills(killerid) + 1);
        Player_GiveScore(killerid, 1);
    }
    return 0;
}
