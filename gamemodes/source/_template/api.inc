/*
    !        neufox's Base Script: Template API
    *        Created by itsneufox

    ?        Description:
             COPY ME. This is a working example of a small module: it gives
             every player a "coins" balance saved in its own table.

             To use it:
               1. Copy the _template folder to source/server/coins/ (or
                  source/player/coins/).
               2. In main.inc, change the #include "source/_template/api"
                  line to the new folder.
               3. Add #include "source/server/coins/main" to entry.inc.
               4. Compile. You now have /coins.

             Then rename things to make it your own (Coins_ -> MyThing_).
*/
// ==============================================================================================================================================================
// Data
//
// `static` means only this file can see it. Other modules must use the
// functions below. That's the whole "getters and setters" idea.
// ==============================================================================================================================================================
static Coins_Amount[MAX_PLAYERS];

// ==============================================================================================================================================================
// Getters and setters
// ==============================================================================================================================================================
stock Coins_Get(const playerid)
{
    return Coins_Amount[playerid];
}

stock Coins_Set(const playerid, const amount)
{
    Coins_Amount[playerid] = amount;
    return 1;
}

stock Coins_Give(const playerid, const amount)
{
    return Coins_Set(playerid, Coins_Get(playerid) + amount);
}

// ==============================================================================================================================================================
// Loading and saving
// ==============================================================================================================================================================

// Loads the player's coins. It waits for MySQL, so it's called with
// pawn_call_public (see main.inc), which gives it its own "thread".
forward Coins_Load(playerid);
public Coins_Load(playerid)
{
    new const account_id = Player_GetAccountID(playerid);

    new query[128];
    mysql_format(Database_GetHandle(), query, sizeof(query), "SELECT `amount` FROM `coins` WHERE `account_id` = %d", account_id);

    new Cache:result = Database_Query(query); // waits here
    if (result == MYSQL_INVALID_CACHE)
    {
        return 0; // the query failed (the console says why)
    }

    // We waited, so check it's still the same player.
    if (!Player_IsLoggedIn(playerid) || Player_GetAccountID(playerid) != account_id)
    {
        cache_delete(result);
        return 0;
    }

    new amount = 0;
    if (cache_num_rows() > 0)
    {
        cache_get_value_name_int(0, "amount", amount);
    }
    cache_delete(result); // always free the result

    Coins_Set(playerid, amount);
    return 1;
}

// Saves without waiting (we don't need anything back).
stock Coins_Save(const playerid)
{
    new query[160];
    mysql_format(Database_GetHandle(), query, sizeof(query),
        "INSERT INTO `coins` (`account_id`, `amount`) VALUES (%d, %d) ON DUPLICATE KEY UPDATE `amount` = %d",
        Player_GetAccountID(playerid), Coins_Get(playerid), Coins_Get(playerid)
    );
    Database_Execute(query);
    return 1;
}
