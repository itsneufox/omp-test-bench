/*
    !        neufox's OMP Test Bench: Gangzones Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp gang zone native as something you can try in game:
             make a global or player zone around you, show, flash, hide it,
             turn on enter/leave checks, read it back and destroy it.
             /gzhelp lists the commands.
*/
// ==============================================================================================================================================================
#include "source/playground/gangzones/api"

#include <pp_hooks>

#include "source/playground/gangzones/commands"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    Gz_ReleaseAll(playerid);
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    Gz_ReleaseAll(playerid);
    return 0;
}

hook OnGameModeExit()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        Gz_ReleaseAll(playerid);
    }
    return 0;
}

// Enter/leave callbacks fire once /gzcheck 1 (UseGangZoneCheck) is on.
hook OnPlayerEnterGangZone(playerid, zoneid)
{
    if (Gz_GetOwner(zoneid) != INVALID_PLAYER_ID)
    {
        SendInfoMessage(playerid, "You entered gang zone %d.", zoneid);
    }
    return 0;
}

hook OnPlayerLeaveGangZone(playerid, zoneid)
{
    if (Gz_GetOwner(zoneid) != INVALID_PLAYER_ID)
    {
        SendInfoMessage(playerid, "You left gang zone %d.", zoneid);
    }
    return 0;
}

hook OnPlayerEnterPlayerGangZone(playerid, zoneid)
{
    if (Gz_IsOwned(playerid, GZ_KIND_PLAYER, zoneid))
    {
        SendInfoMessage(playerid, "You entered your player gang zone %d.", zoneid);
    }
    return 0;
}

hook OnPlayerLeavePlayerGangZone(playerid, zoneid)
{
    if (Gz_IsOwned(playerid, GZ_KIND_PLAYER, zoneid))
    {
        SendInfoMessage(playerid, "You left your player gang zone %d.", zoneid);
    }
    return 0;
}

hook OnPlayerClickGangZone(playerid, zoneid)
{
    if (Gz_GetOwner(zoneid) != INVALID_PLAYER_ID)
    {
        SendInfoMessage(playerid, "You clicked gang zone %d on the map.", zoneid);
    }
    return 0;
}

hook OnPlayerClickPlayerGangZone(playerid, zoneid)
{
    if (Gz_IsOwned(playerid, GZ_KIND_PLAYER, zoneid))
    {
        SendInfoMessage(playerid, "You clicked your player gang zone %d on the map.", zoneid);
    }
    return 0;
}
