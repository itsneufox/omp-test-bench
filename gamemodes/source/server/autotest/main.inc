/*
    !        neufox's OMP Test Bench: Autotest Module
    *        Created by itsneufox

    ?        Description:
             /runautotest (admins) runs the NPC/vehicle/object/actor self-test
             in api.inc and tells the admin the result. CI runs the same test
             through tests.inc.
*/
// ==============================================================================================================================================================
#include "source/server/autotest/api"

#include <pp_hooks>

// Called when the test is done. Hook it to read the result.
forward OnAutotestFinished(passed, failed);
public OnAutotestFinished(passed, failed)
{
    return 1;
}

static Autotest_RequestedBy = INVALID_PLAYER_ID;

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnAutotestFinished(passed, failed)
{
    if (Autotest_RequestedBy != INVALID_PLAYER_ID && IsPlayerConnected(Autotest_RequestedBy))
    {
        if (failed == 0)
        {
            SendSuccessMessage(Autotest_RequestedBy, "Autotest passed: %d checks. Details are in the server log.", passed);
        }
        else
        {
            SendErrorMessage(Autotest_RequestedBy, "Autotest: %d passed, %d FAILED. Details are in the server log.", passed, failed);
        }
    }
    Autotest_RequestedBy = INVALID_PLAYER_ID;
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    if (Autotest_RequestedBy == playerid)
    {
        Autotest_RequestedBy = INVALID_PLAYER_ID;
    }
    return 0;
}

hook OnGameModeExit()
{
    Autotest_Cleanup();
    return 0;
}

// ==============================================================================================================================================================
// Commands
// ==============================================================================================================================================================
flags:runautotest(ADMIN_LEVEL_ADMIN)
CMD:runautotest(playerid, params[])
{
    if (!Autotest_Start())
    {
        return SendErrorMessage(playerid, "The autotest is already running.");
    }
    Autotest_RequestedBy = playerid;
    SendSuccessMessage(playerid, "Autotest started. It takes about 3 seconds; the result is shown here and in the server log.");
    return 1;
}
