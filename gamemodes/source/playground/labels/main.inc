/*
    !        neufox's OMP Test Bench: Labels Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp 3D text label native as something you can try in game.
             /labelhelp lists the commands. They live in the commands_ files.
*/
// ==============================================================================================================================================================
#include "source/playground/labels/api"

#include <pp_hooks>

#include "source/playground/labels/commands_global"
#include "source/playground/labels/commands_player"
#include "source/playground/labels/help"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnGameModeInit()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        Labels_ResetPlayer(playerid);
    }
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    Labels_ReleaseAll(playerid);
    return 0;
}

hook OnGameModeExit()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        Labels_ReleaseAll(playerid);
    }
    return 0;
}
