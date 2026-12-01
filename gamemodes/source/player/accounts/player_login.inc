/*
    !        neufox's Base Script: Accounts Login
    *        Created by itsneufox

    ?        Description:
             Asks a returning player for their password, then loads their account.

             This is written as one straight function even though it waits for
             the player, for bcrypt and for MySQL. That's what PawnPlus tasks
             give us: no dialog IDs, no OnDialogResponse switch, no state
             spread across callbacks.
*/
// ==============================================================================================================================================================
//
//
// ==============================================================================================================================================================
stock Account_RunLogin(const playerid, const session, const account_id, const password_hash[])
{
    new response[DIALOG_RESPONSE], body[256];

    for (new attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS; attempt++)
    {
        format(body, sizeof(body), EMBED_WHITE "Welcome back, " EMBED_YELLOW "%s" EMBED_WHITE "!\n\nType your password to log in.", ReturnPlayerName(playerid));

        if (attempt > 1)
        {
            format(body, sizeof(body), "%s\n\n" EMBED_RED "Wrong password. %d attempt(s) left.", body, MAX_LOGIN_ATTEMPTS - attempt + 1);
        }

        // Wait for the player to answer. If they leave with the dialog open,
        // tdialogs throws the task away and this function simply never continues.
        task_await_arr(ShowAsyncDialog(playerid, DIALOG_STYLE_PASSWORD, "Login", body, "Login", "Quit"), response);

        if (!Account_IsSessionValid(playerid, session)) return 0;
        if (!response[DIALOG_RESPONSE_RESPONSE])
        {
            Kick(playerid);
            return 0;
        }

        new const bool:correct = Account_IsValidPassword(response[DIALOG_RESPONSE_INPUTTEXT]) && Account_CheckPassword(playerid, response[DIALOG_RESPONSE_INPUTTEXT], password_hash);

        // bcrypt took a moment: make sure it's still the same player.
        if (!Account_IsSessionValid(playerid, session))
        {
            return 0;
        }

        if (correct)
        {
            return Account_FinishLogin(playerid, session, account_id, false);
        }
    }

    SendErrorMessage(playerid, "Too many wrong passwords.");
    KickWithDelay(playerid);
    return 0;
}

// Loads the account and tells every module the player is in (OnPlayerLogin).
// Used by both login and registration.
stock Account_FinishLogin(const playerid, const session, const account_id, const bool:is_new_account)
{
    new query[128];
    mysql_format(Database_GetHandle(), query, sizeof(query), "SELECT * FROM `accounts` WHERE `id` = %d LIMIT 1", account_id);

    new Cache:result = Database_Query(query);
    if (result == MYSQL_INVALID_CACHE)
    {
        if (Account_IsSessionValid(playerid, session))
        {
            SendErrorMessage(playerid, "Your account could not be loaded. Please try again later.");
            KickWithDelay(playerid);
        }
        return 0;
    }

    if (!Account_IsSessionValid(playerid, session) || cache_num_rows() == 0)
    {
        cache_delete(result);
        if (Account_IsSessionValid(playerid, session))
        {
            SendErrorMessage(playerid, "Your account could not be loaded. Please try again later.");
            KickWithDelay(playerid);
        }
        return 0;
    }

    Account_LoadData(playerid);
    cache_delete(result);

    Player_SetLoggedIn(playerid, true);

    mysql_format(Database_GetHandle(), query, sizeof(query), "UPDATE `accounts` SET `last_login` = NOW() WHERE `id` = %d", account_id);
    Database_Execute(query);

    // pawn_call_public (not a plain function call) so PawnPlus runs every
    // `hook OnPlayerLogin` in the gamemode.
    pawn_call_public("OnPlayerLogin", "dd", playerid, is_new_account);
    return 1;
}
