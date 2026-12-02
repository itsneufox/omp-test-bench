/*
    !        neufox's OMP Test Bench: Files Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp file native (file.inc) as something you can try in
             game, on your own files in scriptfiles/playground/.
             /filehelp lists the commands (commands.inc).
*/
// ==============================================================================================================================================================
#include "source/playground/files/api"

#include <pp_hooks>

#include "source/playground/files/commands"
#include "source/playground/files/help"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnGameModeInit()
{
    Files_Init();
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    Files_RemoveAll(playerid);
    return 0;
}
