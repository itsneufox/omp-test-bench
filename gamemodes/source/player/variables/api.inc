/*
    !        neufox's Base Script: Player Variables API
    *        Created by itsneufox

    ?        Description:
             The player data, and the only functions allowed to touch it.

             Getters return a value:   new money = Player_GetMoney(playerid);
             Setters change a value:   Player_SetMoney(playerid, 5000);

             Some setters also update the game for you. Player_SetMoney
             changes the money on screen and Player_SetScore changes the
             scoreboard. Each one says so in its comment.

             Money is kept on the server on purpose. GetPlayerMoney asks the
             player's game, which a cheater can edit; Player_GetMoney can't be
             faked.
*/
// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static PlayerData[MAX_PLAYERS][PLAYER_DATA];

// Wipes everything, so a new player never inherits the previous player's data.
stock PlayerVariables_Reset(const playerid)
{
    static const empty_data[PLAYER_DATA];
    PlayerData[playerid] = empty_data;
    return 1;
}

// ==============================================================================================================================================================
// Account ID (the player's row `id` in the `accounts` table)
// ==============================================================================================================================================================
stock Player_GetAccountID(const playerid)
{
    return PlayerData[playerid][PLAYER_ACCOUNT_ID];
}

stock Player_SetAccountID(const playerid, const account_id)
{
    PlayerData[playerid][PLAYER_ACCOUNT_ID] = account_id;
    return 1;
}

// ==============================================================================================================================================================
// Admin level (ADMIN_LEVEL_* in misc/constants.inc)
// ==============================================================================================================================================================
stock Player_GetAdminLevel(const playerid)
{
    return PlayerData[playerid][PLAYER_ADMIN];
}

stock Player_SetAdminLevel(const playerid, const level)
{
    PlayerData[playerid][PLAYER_ADMIN] = level;
    return 1;
}

// True if the player's admin level is at least `level`.
// RCON admins (/rcon login) always pass, so you can't lock yourself out.
stock bool:Player_IsAdmin(const playerid, const level = ADMIN_LEVEL_MODERATOR)
{
    return IsPlayerAdmin(playerid) || PlayerData[playerid][PLAYER_ADMIN] >= level;
}

// ==============================================================================================================================================================
// Money (also updates the money on screen)
// ==============================================================================================================================================================
stock Player_GetMoney(const playerid)
{
    return PlayerData[playerid][PLAYER_MONEY];
}

stock Player_SetMoney(const playerid, const amount)
{
    PlayerData[playerid][PLAYER_MONEY] = amount;
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, amount);
    return 1;
}

// Use a negative amount to take money away.
stock Player_GiveMoney(const playerid, const amount)
{
    new const balance = PlayerData[playerid][PLAYER_MONEY];
    if ((amount > 0 && balance > cellmax - amount) || (amount < 0 && balance < cellmin - amount))
    {
        return 0;
    }
    return Player_SetMoney(playerid, balance + amount);
}

// ==============================================================================================================================================================
// Score (also updates the scoreboard)
// ==============================================================================================================================================================
stock Player_GetScore(const playerid)
{
    return PlayerData[playerid][PLAYER_SCORE];
}

stock Player_SetScore(const playerid, const score)
{
    PlayerData[playerid][PLAYER_SCORE] = score;
    SetPlayerScore(playerid, score);
    return 1;
}

stock Player_GiveScore(const playerid, const amount)
{
    new const score = PlayerData[playerid][PLAYER_SCORE];
    if ((amount > 0 && score > cellmax - amount) || (amount < 0 && score < cellmin - amount))
    {
        return 0;
    }
    return Player_SetScore(playerid, score + amount);
}

// ==============================================================================================================================================================
// Skin (also changes the skin in game if the player is spawned)
// ==============================================================================================================================================================
stock Player_GetSkin(const playerid)
{
    return PlayerData[playerid][PLAYER_SKIN];
}

stock Player_SetSkin(const playerid, const skinid)
{
    PlayerData[playerid][PLAYER_SKIN] = skinid;

    if (PlayerData[playerid][PLAYER_SPAWNED])
    {
        SetPlayerSkin(playerid, skinid);
    }
    return 1;
}

// ==============================================================================================================================================================
// Kills and deaths
// ==============================================================================================================================================================
stock Player_GetKills(const playerid)
{
    return PlayerData[playerid][PLAYER_KILLS];
}

stock Player_SetKills(const playerid, const kills)
{
    PlayerData[playerid][PLAYER_KILLS] = kills;
    return 1;
}

stock Player_GetDeaths(const playerid)
{
    return PlayerData[playerid][PLAYER_DEATHS];
}

stock Player_SetDeaths(const playerid, const deaths)
{
    PlayerData[playerid][PLAYER_DEATHS] = deaths;
    return 1;
}

// ==============================================================================================================================================================
// Saved position (where the player was when they last left)
// ==============================================================================================================================================================
stock Player_GetSavedPos(const playerid, &Float:x, &Float:y, &Float:z, &Float:angle)
{
    x = PlayerData[playerid][PLAYER_POS_X];
    y = PlayerData[playerid][PLAYER_POS_Y];
    z = PlayerData[playerid][PLAYER_POS_Z];
    angle = PlayerData[playerid][PLAYER_POS_A];
    return 1;
}

stock Player_SetSavedPos(const playerid, const Float:x, const Float:y, const Float:z, const Float:angle)
{
    PlayerData[playerid][PLAYER_POS_X] = x;
    PlayerData[playerid][PLAYER_POS_Y] = y;
    PlayerData[playerid][PLAYER_POS_Z] = z;
    PlayerData[playerid][PLAYER_POS_A] = angle;
    return 1;
}

// A brand new account has never been anywhere (everything is 0.0).
stock bool:Player_HasSavedPos(const playerid)
{
    return PlayerData[playerid][PLAYER_POS_X] != 0.0 || PlayerData[playerid][PLAYER_POS_Y] != 0.0 || PlayerData[playerid][PLAYER_POS_Z] != 0.0;
}

stock Player_GetSavedInterior(const playerid)
{
    return PlayerData[playerid][PLAYER_INTERIOR];
}

stock Player_SetSavedInterior(const playerid, const interiorid)
{
    PlayerData[playerid][PLAYER_INTERIOR] = interiorid;
    return 1;
}

// ==============================================================================================================================================================
// Session state
// ==============================================================================================================================================================
stock bool:Player_IsLoggedIn(const playerid)
{
    return IsPlayerConnected(playerid) && PlayerData[playerid][PLAYER_LOGGED_IN];
}

stock Player_SetLoggedIn(const playerid, const bool:logged_in)
{
    PlayerData[playerid][PLAYER_LOGGED_IN] = logged_in;
    return 1;
}

// True while the player is alive in the world (not dead, not on the login screen).
stock bool:Player_IsSpawned(const playerid)
{
    return PlayerData[playerid][PLAYER_SPAWNED];
}

stock Player_SetSpawned(const playerid, const bool:spawned)
{
    PlayerData[playerid][PLAYER_SPAWNED] = spawned;
    return 1;
}
