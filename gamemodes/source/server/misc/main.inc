/*
    !        neufox's Base Script: Misc Module
    *        Created by itsneufox

    ?        Description:
             Constants, shared helpers and general server settings.
*/
// ==============================================================================================================================================================
#include "source/server/misc/constants"
#include "source/server/misc/api"

#include <pp_hooks>

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnGameModeInit()
{
    SetGameModeText(SERVER_MODE_TEXT);
    UsePlayerPedAnims();
    return 0;
}

hook OnPlayerConnect(playerid)
{
    Misc_ResetPlayerTimers(playerid);
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    Misc_ResetPlayerTimers(playerid);
    return 0;
}

// ==============================================================================================================================================================
// Callbacks that must exist
// ==============================================================================================================================================================

// tdialogs (the async dialogs used for login and /help) listens to this
// callback, so it has to exist even though we never handle dialogs here.
// You don't need dialog IDs or this callback in your own code: use
// ShowAsyncDialog and task_await instead (see accounts/player_login.inc).
public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    return 0;
}
