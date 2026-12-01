/*
    !        neufox's OMP Test Bench: Textdraws Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp textdraw native as something you can try in game:
             build a player textdraw step by step (/tdcreate, then a command
             per property), show, hide, click and destroy it.
             /tdhelp lists the commands. They live in the commands_ files.

             Global textdraws are turned off on this server (global_limit 0),
             so only tests.inc calls the global TextDraw* natives.
*/
// ==============================================================================================================================================================
#include "source/playground/textdraws/api"

#include <pp_hooks>

#include "source/playground/textdraws/commands_manage"
#include "source/playground/textdraws/commands_style"
#include "source/playground/textdraws/help"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    Td_ReleaseAll(playerid);
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    Td_ReleaseAll(playerid);
    return 0;
}

hook OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    if (Td_IsOwned(playerid, playertextid))
    {
        new text[TD_MAX_TEXT];
        PlayerTextDrawGetString(playerid, playertextid, text);
        SendInfoMessage(playerid, "You clicked your textdraw %d (\"%s\").", _:playertextid, text);
    }
    return 0;
}

// INVALID_TEXT_DRAW here means the player pressed ESC to leave selection mode.
hook OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if (clickedid == INVALID_TEXT_DRAW && Td_IsMouseOn(playerid))
    {
        Td_SetMouse(playerid, false);
        SendInfoMessage(playerid, "Textdraw selection cancelled (ESC). /tdmouse turns it back on.");
    }
    return 0;
}
