/*
    !        neufox's OMP Test Bench: Players Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp player, class and dialog native as a command that
             acts on you (/my...). /playerhelp lists them, one page per
             commands_ file. /playerreset (and /cleanup, and leaving) undoes
             what they changed.
*/
// ==============================================================================================================================================================
#include "source/playground/players/api"

#include <pp_hooks>

#include "source/playground/players/commands_character"
#include "source/playground/players/commands_world"
#include "source/playground/players/commands_client"
#include "source/playground/players/commands_equipment"
#include "source/playground/players/commands_camera"
#include "source/playground/players/commands_class"
#include "source/playground/players/help"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerConnect(playerid)
{
    Players_ForgetPlayer(playerid);
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    // A recording still open when they leave would never be closed.
    Players_StopRecording(playerid);
    Players_ForgetPlayer(playerid);
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    Players_ResetPlayer(playerid);
    return 0;
}

// Only answers /mydialog's dialog; tdialogs handles its own IDs.
hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if (dialogid != PLAYERS_DIALOG_ID)
    {
        return 0;
    }
    SendInfoMessage(playerid, "OnDialogResponse: dialog %d, response %d, listitem %d, %d characters typed.", dialogid, response, listitem, strlen(inputtext));
    return 0;
}
