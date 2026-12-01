/*
    !        neufox's OMP Test Bench: Checkpoints Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp checkpoint and race checkpoint natives as something you can try in game.
             /cphelp lists the commands.
*/
// ==============================================================================================================================================================
#include "source/playground/checkpoints/api"

#include <pp_hooks>

#include "source/playground/checkpoints/commands"
#include "source/playground/checkpoints/help"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerConnect(playerid)
{
    CpPg_ResetPlayer(playerid);
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    CpPg_ReleaseAll(playerid);
    CpPg_ResetPlayer(playerid);
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    CpPg_ReleaseAll(playerid);
    return 0;
}

hook OnPlayerEnterCheckpoint(playerid)
{
    if (CpPg_OwnsCheckpoint(playerid))
    {
        SendInfoMessage(playerid, "You entered your checkpoint (IsPlayerInCheckpoint: %d).", IsPlayerInCheckpoint(playerid));
    }
    return 0;
}

hook OnPlayerLeaveCheckpoint(playerid)
{
    if (CpPg_OwnsCheckpoint(playerid))
    {
        SendInfoMessage(playerid, "You left your checkpoint.");
    }
    return 0;
}

hook OnPlayerEnterRaceCheckpoint(playerid)
{
    if (CpPg_OwnsRaceCheckpoint(playerid))
    {
        SendInfoMessage(playerid, "You entered your race checkpoint (IsPlayerInRaceCheckpoint: %d).", IsPlayerInRaceCheckpoint(playerid));
    }
    return 0;
}

hook OnPlayerLeaveRaceCheckpoint(playerid)
{
    if (CpPg_OwnsRaceCheckpoint(playerid))
    {
        SendInfoMessage(playerid, "You left your race checkpoint.");
    }
    return 0;
}
