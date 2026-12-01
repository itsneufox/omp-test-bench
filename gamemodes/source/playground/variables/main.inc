/*
    !        neufox's OMP Test Bench: Variables Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp player and server variable native as something you can try in game.
             /varhelp lists the commands. They live in the commands_ files.
*/
// ==============================================================================================================================================================
#include "source/playground/variables/api"

#include <pp_hooks>

#include "source/playground/variables/commands_server"
#include "source/playground/variables/commands_player"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlaygroundCleanup(playerid)
{
    Vars_ReleaseAll(playerid);
    return 0;
}

hook OnGameModeExit()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        if (Vars_CountSVars(playerid))
        {
            Vars_ReleaseAll(playerid);
        }
    }
    return 0;
}

// ==============================================================================================================================================================
// Help
// ==============================================================================================================================================================
CMD:varhelp(playerid, params[])
{
    ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, "Variable help (names get the " VARS_PREFIX " prefix)",
        "/svarset [int/float/string] [name] [value]\tSet a server variable (SetSVarInt/Float/String)\n\
/svarget [full name]\tRead any server variable (GetSVarType, GetSVarInt/Float/String)\n\
/svardelete [name]\tDelete one of yours (DeleteSVar)\n\
/svarlist\tEvery server variable (GetSVarsUpperIndex, GetSVarNameAtIndex)\n\
/pvarset [int/float/string] [name] [value]\tSet one on yourself (SetPVarInt/Float/String)\n\
/pvarget [full name]\tRead one of yours (GetPVarType, GetPVarInt/Float/String)\n\
/pvardelete [name]\tDelete one (DeletePVar)\n\
/pvarlist\tAll of yours (GetPVarsUpperIndex, GetPVarNameAtIndex)\n\
/varcleanup\tDelete all your pg_ variables (/cleanup does too)",
        "Close"
    );
    return 1;
}
