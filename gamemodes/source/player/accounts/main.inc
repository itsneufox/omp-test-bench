/*
    !        neufox's Base Script: Accounts Module
    *        Created by itsneufox

    ?        Description:
             Registration, login and saving.

             When a player connects we look their name up in the `accounts`
             table. Found: ask for the password (player_login.inc). Not found:
             ask them to choose one (player_register.inc). Either way it ends
             with OnPlayerLogin, which other modules hook to do their part
             (spawns/main.inc spawns the player, for example).
*/
// ==============================================================================================================================================================
#include "source/player/accounts/api"
#include "source/player/accounts/player_login"
#include "source/player/accounts/player_register"

#include <pp_hooks>

forward Account_OnPlayerJoin(playerid);
forward Account_AutoSave();

// Saves everyone this often, so a crash loses at most a few minutes of progress.
#define ACCOUNT_AUTOSAVE_MS         (5 * 60 * 1000)

static Account_AutoSaveTimer = INVALID_TIMER;

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnGameModeInit()
{
    Database_Execute(
        "CREATE TABLE IF NOT EXISTS `accounts` (\
            `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,\
            `name` VARCHAR(24) NOT NULL,\
            `password` CHAR(60) NOT NULL,\
            `admin` TINYINT NOT NULL DEFAULT 0,\
            `money` INT NOT NULL DEFAULT 0,\
            `score` INT NOT NULL DEFAULT 0,\
            `skin` SMALLINT NOT NULL DEFAULT 0,\
            `kills` INT NOT NULL DEFAULT 0,\
            `deaths` INT NOT NULL DEFAULT 0,\
            `pos_x` FLOAT NOT NULL DEFAULT 0,\
            `pos_y` FLOAT NOT NULL DEFAULT 0,\
            `pos_z` FLOAT NOT NULL DEFAULT 0,\
            `pos_a` FLOAT NOT NULL DEFAULT 0,\
            `interior` INT NOT NULL DEFAULT 0,\
            `registered_at` TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,\
            `last_login` TIMESTAMP NULL DEFAULT NULL,\
            PRIMARY KEY (`id`),\
            UNIQUE KEY `name` (`name`)\
        )"
    );

    Account_AutoSaveTimer = SetTimer("Account_AutoSave", ACCOUNT_AUTOSAVE_MS, true);
    return 0;
}

hook OnGameModeExit()
{
    if (Account_AutoSaveTimer != INVALID_TIMER)
    {
        KillTimer(Account_AutoSaveTimer);
        Account_AutoSaveTimer = INVALID_TIMER;
    }

    // Save everyone before the database closes (database/close.inc runs last).
    // Marking them logged out stops OnPlayerDisconnect saving them a second time.
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (Player_IsLoggedIn(playerid))
        {
            Account_Save(playerid);
            Player_SetLoggedIn(playerid, false);
        }
    }
    return 0;
}

hook OnPlayerConnect(playerid)
{
    if (IsPlayerNPC(playerid))
    {
        return 0;
    }

    // The login flow pauses while it waits (for the player, bcrypt and MySQL).
    // Running it through pawn_call_public gives it its own little "thread":
    // when it pauses, only it pauses, and this hook carries on straight away.
    pawn_call_public("Account_OnPlayerJoin", "d", playerid);
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    Account_Save(playerid);
    Account_EndSession(playerid);
    return 0;
}

hook OnPlayerLogin(playerid, bool:is_new_account)
{
    if (is_new_account)
    {
        SendSuccessMessage(playerid, "Account created. Welcome to " SERVER_NAME "!");

        if (Player_GetAdminLevel(playerid) == ADMIN_LEVEL_OWNER)
        {
            SendAdminMessage(playerid, "You're the first account on this server, so you're the owner. Try /acmds.");
        }
    }
    else
    {
        SendSuccessMessage(playerid, "Logged in. Welcome back, %s!", ReturnPlayerName(playerid));
    }

    SendInfoMessage(playerid, "Type /help to get started.");
    return 0;
}

// ==============================================================================================================================================================
// Chat
//
// This is a real public, not a hook, because its return value matters:
// returning 0 stops the message from being sent. (A hook can't do that: when
// a hook returns non-zero the server uses that value, so 0 can't be forced.)
// Only one real public OnPlayerText can exist in the gamemode; to react to chat
// from another module, use `hook OnPlayerText` and return 0.
// ==============================================================================================================================================================
public OnPlayerText(playerid, text[])
{
    if (!Player_IsLoggedIn(playerid))
    {
        SendErrorMessage(playerid, "You need to log in before you can chat.");
        return 0;
    }
    return 1;
}

// ==============================================================================================================================================================
// Autosave
// ==============================================================================================================================================================
public Account_AutoSave()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (Player_IsLoggedIn(playerid))
        {
            Account_Save(playerid);
        }
    }
    return 1;
}

// ==============================================================================================================================================================
// Login flow
// ==============================================================================================================================================================
public Account_OnPlayerJoin(playerid)
{
    new const session = Account_StartSession(playerid);

    new query[128];
    mysql_format(Database_GetHandle(), query, sizeof(query), "SELECT `id`, `password` FROM `accounts` WHERE `name` = '%e' LIMIT 1", ReturnPlayerName(playerid));

    new Cache:result = Database_Query(query);
    if (result == MYSQL_INVALID_CACHE)
    {
        if (Account_IsSessionValid(playerid, session))
        {
            SendErrorMessage(playerid, "Couldn't reach the database. Please try again later.");
            KickWithDelay(playerid);
        }
        return 0;
    }

    if (!Account_IsSessionValid(playerid, session))
    {
        cache_delete(result);
        return 0;
    }

    // No row: this name has never registered.
    if (cache_num_rows() == 0)
    {
        cache_delete(result);
        return Account_RunRegister(playerid, session);
    }

    new account_id, password_hash[BCRYPT_HASH_LENGTH];
    cache_get_value_name_int(0, "id", account_id);
    cache_get_value_name(0, "password", password_hash);
    cache_delete(result);

    return Account_RunLogin(playerid, session, account_id, password_hash);
}
