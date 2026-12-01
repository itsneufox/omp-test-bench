/*
    !        neufox's Base Script: Accounts API
    *        Created by itsneufox

    ?        Description:
             Sessions, password hashing, loading and saving accounts.
*/
// ==============================================================================================================================================================
// Custom callback: OnPlayerLogin
//
// Called once a player has logged in or registered. Any module can react to
// it with a hook, exactly like a normal open.mp callback:
//
//     hook OnPlayerLogin(playerid, bool:is_new_account)
//     {
//         SendInfoMessage(playerid, "Hello from my module!");
//         return 0;
//     }
// ==============================================================================================================================================================
forward OnPlayerLogin(playerid, bool:is_new_account);
public OnPlayerLogin(playerid, bool:is_new_account)
{
    return 1;
}

// ==============================================================================================================================================================
// Sessions
//
// Logging in pauses while it waits for dialogs, bcrypt and MySQL. If the
// player leaves during a pause and someone else joins with the same playerid,
// the paused code must not carry on with the new player. Every connection gets
// a unique session number, and the code checks it is still the same after each
// pause.
// ==============================================================================================================================================================
static Account_SessionCounter = 0;
static Account_Session[MAX_PLAYERS];
static bool:Account_PasswordChangeBusy[MAX_PLAYERS];

stock Account_StartSession(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS)) return 0;
    if (++Account_SessionCounter == 0) ++Account_SessionCounter;
    Account_Session[playerid] = Account_SessionCounter;
    Account_PasswordChangeBusy[playerid] = false;
    return Account_Session[playerid];
}

stock Account_EndSession(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS)) return 0;
    Account_Session[playerid] = 0;
    Account_PasswordChangeBusy[playerid] = false;
    return 1;
}

stock bool:Account_IsSessionValid(const playerid, const session)
{
    return 0 <= playerid < MAX_PLAYERS && session != 0 && IsPlayerConnected(playerid) && Account_Session[playerid] == session;
}

stock bool:Account_IsChangingPassword(const playerid)
{
    return Account_PasswordChangeBusy[playerid];
}

stock bool:Account_IsValidPassword(const password[])
{
    return PASSWORD_MIN_LENGTH <= strlen(password) <= PASSWORD_MAX_LENGTH;
}

// ==============================================================================================================================================================
// Passwords (bcrypt)
//
// Passwords are never stored. We store a bcrypt "hash" of them, which can be
// checked against a typed password but can't be turned back into it.
// bcrypt is slow on purpose, so it runs on another thread, and we wait for it
// with a PawnPlus task the same way Database_Query waits for MySQL.
// ==============================================================================================================================================================
forward Account_OnPasswordHashed(playerid, Task:task);
forward Account_OnPasswordChecked(playerid, bool:success, Task:task);

// Waits, then writes the hash of `password` into `hash`.
stock Account_HashPassword(const playerid, const password[], hash[], const size = sizeof(hash))
{
    new Task:task = task_new();
    hash[0] = EOS;
    if (!bcrypt_hash(playerid, "Account_OnPasswordHashed", password, BCRYPT_COST, "d", _:task))
    {
        task_delete(task);
        return 0;
    }

    task_wait(task);
    task_get_result_str(task, hash, size);

    if (task_valid(task))
    {
        task_delete(task);
    }
    return strlen(hash) == BCRYPT_HASH_LENGTH - 1;
}

public Account_OnPasswordHashed(playerid, Task:task)
{
    if (!task_valid(task)) return 0;
    new hash[BCRYPT_HASH_LENGTH];
    bcrypt_get_hash(hash);
    task_set_result_str(task, hash);
    return 1;
}

// Waits, then returns true if `password` matches `hash`.
stock bool:Account_CheckPassword(const playerid, const password[], const hash[])
{
    new Task:task = task_new();
    if (!bcrypt_verify(playerid, "Account_OnPasswordChecked", password, hash, "d", _:task))
    {
        task_delete(task);
        return false;
    }

    task_wait(task);
    new const bool:success = bool:task_get_result(task);

    if (task_valid(task))
    {
        task_delete(task);
    }
    return success;
}

public Account_OnPasswordChecked(playerid, bool:success, Task:task)
{
    if (!task_valid(task)) return 0;
    task_set_result(task, success);
    return 1;
}

// Run with pawn_call_public by /changepassword. Asks for the current password,
// then a new one, and saves its hash.
//
// Only one can run at a time per player. Between dialogs it waits for bcrypt
// and MySQL with no dialog open, so a second /changepassword in that moment
// would otherwise run alongside the first and they'd fight over the dialogs.
forward Account_ChangePassword(playerid);
public Account_ChangePassword(playerid)
{
    if (!Player_IsLoggedIn(playerid)) return 0;
    if (Account_IsChangingPassword(playerid))
    {
        SendErrorMessage(playerid, "You're already changing your password.");
        return 0;
    }
    new const session = Account_Session[playerid];
    new const account_id = Player_GetAccountID(playerid);
    Account_PasswordChangeBusy[playerid] = true;
    new const success = Account_RunPasswordChange(playerid, session, account_id);
    if (Account_IsSessionValid(playerid, session)) Account_PasswordChangeBusy[playerid] = false;
    return success;
}

stock Account_RunPasswordChange(const playerid, const session, const account_id)
{
    new response[DIALOG_RESPONSE], query[256];

    // 1. Load the current hash.
    mysql_format(Database_GetHandle(), query, sizeof(query), "SELECT `password` FROM `accounts` WHERE `id` = %d LIMIT 1", account_id);
    new Cache:result = Database_Query(query);
    if (result == MYSQL_INVALID_CACHE)
    {
        if (Account_IsSessionValid(playerid, session)) SendErrorMessage(playerid, "Your account could not be loaded. Please try again later.");
        return 0;
    }

    new current_hash[BCRYPT_HASH_LENGTH];
    if (cache_num_rows())
    {
        cache_get_value_name(0, "password", current_hash);
    }
    cache_delete(result);

    if (!Account_IsSessionValid(playerid, session) || isnull(current_hash))
    {
        return 0;
    }

    // 2. Check they know the current password.
    task_await_arr(ShowAsyncDialog(playerid, DIALOG_STYLE_PASSWORD, "Change password", EMBED_WHITE "Type your " EMBED_YELLOW "current" EMBED_WHITE " password:", "Next", "Cancel"), response);
    if (!Account_IsSessionValid(playerid, session) || !response[DIALOG_RESPONSE_RESPONSE])
    {
        return 0;
    }

    new const bool:correct = Account_IsValidPassword(response[DIALOG_RESPONSE_INPUTTEXT]) && Account_CheckPassword(playerid, response[DIALOG_RESPONSE_INPUTTEXT], current_hash);
    if (!Account_IsSessionValid(playerid, session))
    {
        return 0;
    }

    if (!correct)
    {
        SendErrorMessage(playerid, "That's not your current password.");
        return 0;
    }

    // 3. Ask for the new one until it's a valid length.
    new body[192], length;
    format(body, sizeof(body), EMBED_WHITE "Type your " EMBED_YELLOW "new" EMBED_WHITE " password (%d-%d characters):", PASSWORD_MIN_LENGTH, PASSWORD_MAX_LENGTH);

    for (;;)
    {
        task_await_arr(ShowAsyncDialog(playerid, DIALOG_STYLE_PASSWORD, "Change password", body, "Save", "Cancel"), response);
        if (!Account_IsSessionValid(playerid, session) || !response[DIALOG_RESPONSE_RESPONSE])
        {
            return 0;
        }

        length = strlen(response[DIALOG_RESPONSE_INPUTTEXT]);
        if (PASSWORD_MIN_LENGTH <= length <= PASSWORD_MAX_LENGTH)
        {
            break;
        }
        SendErrorMessage(playerid, "Your password must be %d to %d characters long.", PASSWORD_MIN_LENGTH, PASSWORD_MAX_LENGTH);
    }

    // 4. Hash and save it.
    new new_hash[BCRYPT_HASH_LENGTH];
    if (!Account_HashPassword(playerid, response[DIALOG_RESPONSE_INPUTTEXT], new_hash))
    {
        if (Account_IsSessionValid(playerid, session)) SendErrorMessage(playerid, "Your password could not be hashed. Please try again later.");
        return 0;
    }
    if (!Account_IsSessionValid(playerid, session))
    {
        return 0;
    }

    mysql_format(Database_GetHandle(), query, sizeof(query), "UPDATE `accounts` SET `password` = '%e' WHERE `id` = %d", new_hash, account_id);
    result = Database_Query(query);
    if (result == MYSQL_INVALID_CACHE)
    {
        if (Account_IsSessionValid(playerid, session)) SendErrorMessage(playerid, "Your password could not be saved. Please try again later.");
        return 0;
    }
    new const saved = cache_affected_rows();
    cache_delete(result);
    if (!Account_IsSessionValid(playerid, session)) return 0;
    if (saved != 1)
    {
        SendErrorMessage(playerid, "Your password could not be saved. Please try again later.");
        return 0;
    }
    SendSuccessMessage(playerid, "Your password has been changed.");
    return 1;
}

// ==============================================================================================================================================================
// Loading and saving
// ==============================================================================================================================================================

// Copies row 0 of the active result into the player's data.
stock Account_LoadData(const playerid)
{
    new value, Float:x, Float:y, Float:z, Float:angle;

    cache_get_value_name_int(0, "id", value);       Player_SetAccountID(playerid, value);
    cache_get_value_name_int(0, "admin", value);    Player_SetAdminLevel(playerid, value);
    cache_get_value_name_int(0, "money", value);    Player_SetMoney(playerid, value);
    cache_get_value_name_int(0, "score", value);    Player_SetScore(playerid, value);
    cache_get_value_name_int(0, "skin", value);     Player_SetSkin(playerid, value);
    cache_get_value_name_int(0, "kills", value);    Player_SetKills(playerid, value);
    cache_get_value_name_int(0, "deaths", value);   Player_SetDeaths(playerid, value);
    cache_get_value_name_int(0, "interior", value); Player_SetSavedInterior(playerid, value);

    cache_get_value_name_float(0, "pos_x", x);
    cache_get_value_name_float(0, "pos_y", y);
    cache_get_value_name_float(0, "pos_z", z);
    cache_get_value_name_float(0, "pos_a", angle);
    Player_SetSavedPos(playerid, x, y, z, angle);
    return 1;
}

stock Account_Save(const playerid)
{
    if (!Player_IsLoggedIn(playerid))
    {
        return 0;
    }

    new Float:x, Float:y, Float:z, Float:angle;

    // Only remember where they are if they're actually in the world
    // (not dead or still on the login screen).
    if (Player_IsSpawned(playerid))
    {
        GetPlayerPos(playerid, x, y, z);
        GetPlayerFacingAngle(playerid, angle);

        Player_SetSavedPos(playerid, x, y, z, angle);
        Player_SetSavedInterior(playerid, GetPlayerInterior(playerid));
    }

    Player_GetSavedPos(playerid, x, y, z, angle);

    new query[512];
    mysql_format(Database_GetHandle(), query, sizeof(query),
        "UPDATE `accounts` SET `admin` = %d, `money` = %d, `score` = %d, `skin` = %d, `kills` = %d, `deaths` = %d, \
        `pos_x` = %f, `pos_y` = %f, `pos_z` = %f, `pos_a` = %f, `interior` = %d WHERE `id` = %d",
        Player_GetAdminLevel(playerid),
        Player_GetMoney(playerid),
        Player_GetScore(playerid),
        Player_GetSkin(playerid),
        Player_GetKills(playerid),
        Player_GetDeaths(playerid),
        x, y, z, angle,
        Player_GetSavedInterior(playerid),
        Player_GetAccountID(playerid)
    );
    Database_Execute(query);
    return 1;
}
