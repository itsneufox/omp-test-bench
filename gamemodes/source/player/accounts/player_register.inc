/*
    !        neufox's Base Script: Accounts Registration
    *        Created by itsneufox

    ?        Description:
             Asks a new player to choose a password, creates their account,
             then logs them in. The first account ever made becomes the owner.
*/
// ==============================================================================================================================================================
//
//
// ==============================================================================================================================================================
stock Account_RunRegister(const playerid, const session)
{
    new response[DIALOG_RESPONSE], body[384], error[128];

    // Keep asking until the password is valid (or they press Quit).
    for (;;)
    {
        format(body, sizeof(body),
            EMBED_WHITE "Welcome to " EMBED_YELLOW SERVER_NAME EMBED_WHITE ", %s!\n\n\
            This name isn't registered yet.\n\
            Choose a password between %d and %d characters.%s",
            ReturnPlayerName(playerid), PASSWORD_MIN_LENGTH, PASSWORD_MAX_LENGTH, error
        );

        task_await_arr(ShowAsyncDialog(playerid, DIALOG_STYLE_PASSWORD, "Register", body, "Register", "Quit"), response);

        if (!Account_IsSessionValid(playerid, session)) return 0;
        if (!response[DIALOG_RESPONSE_RESPONSE])
        {
            Kick(playerid);
            return 0;
        }

        new const length = strlen(response[DIALOG_RESPONSE_INPUTTEXT]);
        if (PASSWORD_MIN_LENGTH <= length <= PASSWORD_MAX_LENGTH)
        {
            break;
        }

        format(error, sizeof(error), "\n\n" EMBED_RED "Your password must be %d to %d characters long.", PASSWORD_MIN_LENGTH, PASSWORD_MAX_LENGTH);
    }

    new password_hash[BCRYPT_HASH_LENGTH];
    if (!Account_HashPassword(playerid, response[DIALOG_RESPONSE_INPUTTEXT], password_hash))
    {
        if (Account_IsSessionValid(playerid, session))
        {
            SendErrorMessage(playerid, "Your password could not be hashed. Please try again later.");
            KickWithDelay(playerid);
        }
        return 0;
    }

    if (!Account_IsSessionValid(playerid, session))
    {
        return 0;
    }

    new query[256];
    mysql_format(Database_GetHandle(), query, sizeof(query),
        "INSERT INTO `accounts` (`name`, `password`, `money`, `skin`) VALUES ('%e', '%e', %d, %d)",
        ReturnPlayerName(playerid), password_hash, STARTING_MONEY, STARTING_SKIN
    );

    new Cache:result = Database_Query(query);
    if (result == MYSQL_INVALID_CACHE)
    {
        if (Account_IsSessionValid(playerid, session))
        {
            SendErrorMessage(playerid, "Your account could not be created. Please try again later.");
            KickWithDelay(playerid);
        }
        return 0;
    }

    new const account_id = cache_insert_id();
    cache_delete(result);

    // Nobody has admin on a fresh server, so the very first account gets owner.
    // Do this even if the registrant disconnected while the INSERT was running.
    if (account_id == 1)
    {
        mysql_format(Database_GetHandle(), query, sizeof(query), "UPDATE `accounts` SET `admin` = %d WHERE `id` = 1", ADMIN_LEVEL_OWNER);
        Database_Execute(query);
    }

    if (!Account_IsSessionValid(playerid, session))
    {
        return 0;
    }

    return Account_FinishLogin(playerid, session, account_id, true);
}
