/*
    !        neufox's OMP Test Bench: Actors Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp actor native as something you can try in game, on
             actors of your own. /actorhelp lists the commands; they live in
             the commands_ files.
*/
// ==============================================================================================================================================================
#include "source/playground/actors/api"

#include <pp_hooks>

#include "source/playground/actors/commands_manage"
#include "source/playground/actors/commands_state"
#include "source/playground/actors/help"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================

// Called by /cleanup and when the player leaves (server/world).
hook OnPlaygroundCleanup(playerid)
{
    PgActor_DestroyAll(playerid);
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    PgActor_DestroyAll(playerid);
    return 0;
}

hook OnGameModeExit()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        PgActor_DestroyAll(playerid);
    }
    return 0;
}
