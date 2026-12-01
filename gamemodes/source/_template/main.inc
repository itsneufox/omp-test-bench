/*
    !        neufox's Base Script: Template Module
    *        Created by itsneufox

    ?        Description:
             COPY ME (see api.inc for the steps). This file holds the module's
             hooks and its command.

             Note: this folder is NOT included in entry.inc, so it isn't
             compiled until you copy it and add it yourself.
*/
// ==============================================================================================================================================================
#include "source/_template/api"

// Must come after your own includes and before your first hook.
#include <pp_hooks>

// ==============================================================================================================================================================
// Hooks
//
// Every hook returns 0 so the same callback still runs in the other modules.
// ==============================================================================================================================================================

// The server is starting: make sure our table exists.
hook OnGameModeInit()
{
    Database_Execute(
        "CREATE TABLE IF NOT EXISTS `coins` (\
            `account_id` INT UNSIGNED NOT NULL,\
            `amount` INT NOT NULL DEFAULT 0,\
            PRIMARY KEY (`account_id`)\
        )"
    );
    return 0;
}

// A new player: start from zero so they never see the last player's coins.
hook OnPlayerConnect(playerid)
{
    Coins_Set(playerid, 0);
    return 0;
}

// Logged in: load their coins (this waits for MySQL, hence pawn_call_public).
hook OnPlayerLogin(playerid, bool:is_new_account)
{
    #pragma unused is_new_account
    pawn_call_public("Coins_Load", "d", playerid);
    return 0;
}

// Leaving: save, but only if they actually logged in.
hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason

    if (Player_IsLoggedIn(playerid))
    {
        Coins_Save(playerid);
    }
    return 0;
}

// ==============================================================================================================================================================
// Commands
//
// Small modules can keep their commands here. Bigger ones can put them in
// player/commands/ instead. Both work.
// ==============================================================================================================================================================
CMD:coins(playerid, params[])
{
    SendInfoMessage(playerid, "You have %d coins.", Coins_Get(playerid));
    return 1;
}

flags:givecoins(ADMIN_LEVEL_ADMIN)
CMD:givecoins(playerid, params[])
{
    new targetid, amount;
    if (sscanf(params, "ui", targetid, amount))
    {
        return SendUsageMessage(playerid, "/givecoins [player] [amount]");
    }

    if (!Player_IsLoggedIn(targetid))
    {
        return SendErrorMessage(playerid, "That player isn't online.");
    }

    Coins_Give(targetid, amount);
    SendAdminMessage(playerid, "You gave %d coins to %s.", amount, ReturnPlayerName(targetid));
    return 1;
}
