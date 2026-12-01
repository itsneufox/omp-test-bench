/*
    !        neufox's OMP Test Bench: Core Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp core, float, string, time, console and server
             native as something you can try in game.
             /corehelp lists the commands. They live in the commands_ files.
*/
// ==============================================================================================================================================================
#include "source/playground/core/api"

#include <pp_hooks>

#include "source/playground/core/commands_math"
#include "source/playground/core/commands_string"
#include "source/playground/core/commands_time"
#include "source/playground/core/commands_server"
#include "source/playground/core/commands_world"
#include "source/playground/core/help"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnGameModeInit()
{
    Core_InitPlayers();
    // server/misc has set the game mode text by now.
    Core_SaveDefaults();
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    Core_ReleaseAll(playerid);
    return 0;
}
