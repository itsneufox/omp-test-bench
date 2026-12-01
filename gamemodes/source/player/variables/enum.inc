/*
    !        neufox's Base Script: Player Variables Enum
    *        Created by itsneufox

    ?        Description:
             The list of everything the script remembers about a player.

             The data itself is private (`static`) in variables/api.inc, so no
             other file can touch it directly. Everything goes through getters
             and setters like Player_GetMoney / Player_SetMoney. That way, if
             something has to happen whenever a value changes (updating the
             money on screen, say), it happens in one place and can't be
             forgotten.

             To add a new saved stat:
               1. Add it to the enum below.
               2. Add a getter and setter for it in variables/api.inc.
               3. Add a column to the `accounts` table (accounts/main.inc).
               4. Load it in Account_LoadData and save it in Account_Save
                  (accounts/api.inc).
*/
// ==============================================================================================================================================================
//
//
// ==============================================================================================================================================================
enum PLAYER_DATA
{
    // Account (saved in the database)
    PLAYER_ACCOUNT_ID,
    PLAYER_ADMIN,
    PLAYER_MONEY,
    PLAYER_SCORE,
    PLAYER_SKIN,
    PLAYER_KILLS,
    PLAYER_DEATHS,
    Float:PLAYER_POS_X,
    Float:PLAYER_POS_Y,
    Float:PLAYER_POS_Z,
    Float:PLAYER_POS_A,
    PLAYER_INTERIOR,

    // Session (reset every time the player connects)
    bool:PLAYER_LOGGED_IN,
    bool:PLAYER_SPAWNED
}
