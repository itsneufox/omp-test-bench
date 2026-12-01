/*
    !        neufox's OMP Test Bench: Shell Game API
    *        Created by itsneufox

    ?        Description:
             Eight shell game tables in a circle in Los Santos (from the
             shellgame include in dependencies/), the event log on each
             player's screen, and the money: bets and winnings use the
             player's account money, so they're saved to MySQL.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================

// The middle of the circle of tables. /table0 ... /table7 put you next to one.
#define SHELL_CENTER_X              (2489.0723)
#define SHELL_CENTER_Y              (-1668.5372)
#define SHELL_TABLE_Z               (12.7426)

// x, y, z, facing angle. Add or remove lines freely (/table [number] reaches
// every table; /table0 ... /table7 are shortcuts for the first eight).
static const Float:ShellTable_Spots[][4] =
{
    { 2489.0723, -1658.5372, SHELL_TABLE_Z, 180.0 },
    { 2496.1434, -1661.4661, SHELL_TABLE_Z, 135.0 },
    { 2499.0723, -1668.5372, SHELL_TABLE_Z, 90.0  },
    { 2496.1434, -1675.6083, SHELL_TABLE_Z, 45.0  },
    { 2489.0723, -1678.5372, SHELL_TABLE_Z, 0.0   },
    { 2482.0012, -1675.6083, SHELL_TABLE_Z, 315.0 },
    { 2479.0723, -1668.5372, SHELL_TABLE_Z, 270.0 },
    { 2482.0012, -1661.4661, SHELL_TABLE_Z, 225.0 }
};

// How close (metres) a player must be to play at a table.
#define SHELL_TABLE_RADIUS          (3.0)

// The event log on the right of the screen.
#define SHELL_LOG_LINES             (12)
#define SHELL_LOG_LINE_LENGTH       (96)
#define SHELL_LOG_X                 (632.0)
#define SHELL_LOG_Y                 (109.0)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static ShellTable_IDs[sizeof(ShellTable_Spots)] = { INVALID_SHELLGAME_TABLE, ... };

static PlayerText:ShellLog_TextDraw[MAX_PLAYERS] = { INVALID_PLAYER_TEXT_DRAW, ... };
static ShellLog_Lines[MAX_PLAYERS][SHELL_LOG_LINES][SHELL_LOG_LINE_LENGTH];
static bool:ShellLog_Visible[MAX_PLAYERS];

// Set while a player is disconnecting (see ShellMoney_Credit).
static bool:ShellMoney_Leaving[MAX_PLAYERS];
static ShellMoney_LeavingAccount[MAX_PLAYERS];

// ==============================================================================================================================================================
// Tables
// ==============================================================================================================================================================
stock ShellTable_GetCount()
{
    return sizeof(ShellTable_Spots);
}

// The shellgame table ID of table number `index`, or INVALID_SHELLGAME_TABLE.
stock ShellTable_Get(const index)
{
    if (!(0 <= index < sizeof(ShellTable_Spots)))
    {
        return INVALID_SHELLGAME_TABLE;
    }
    return ShellTable_IDs[index];
}

stock bool:ShellTable_GetSpot(const index, &Float:x, &Float:y, &Float:z, &Float:angle)
{
    if (!(0 <= index < sizeof(ShellTable_Spots)))
    {
        return false;
    }
    x = ShellTable_Spots[index][0];
    y = ShellTable_Spots[index][1];
    z = ShellTable_Spots[index][2];
    angle = ShellTable_Spots[index][3];
    return true;
}

// Creates every table. Returns how many were created.
stock ShellTable_CreateAll()
{
    new created;
    for (new index; index < sizeof(ShellTable_Spots); index++)
    {
        new const tableid = ShellGame_CreateTable(
            ShellTable_Spots[index][0], ShellTable_Spots[index][1], ShellTable_Spots[index][2], ShellTable_Spots[index][3],
            0, 0, SHELL_TABLE_RADIUS, true
        );
        ShellTable_IDs[index] = tableid;
        if (tableid != INVALID_SHELLGAME_TABLE)
        {
            // Any number of players can play at the same table.
            ShellGame_SetTableCapacity(tableid, SHELLGAME_UNLIMITED);
            created++;
        }
    }
    return created;
}

// The table the player is standing at, or INVALID_SHELLGAME_TABLE.
stock ShellTable_FindNear(const playerid)
{
    for (new index; index < sizeof(ShellTable_Spots); index++)
    {
        if (ShellTable_IDs[index] != INVALID_SHELLGAME_TABLE && ShellGame_IsPlayerAtTable(playerid, ShellTable_IDs[index]))
        {
            return ShellTable_IDs[index];
        }
    }
    return INVALID_SHELLGAME_TABLE;
}

// Puts the player in front of table number `index`.
stock bool:ShellTable_MoveTo(const playerid, const index)
{
    if (ShellTable_Get(index) == INVALID_SHELLGAME_TABLE)
    {
        return false;
    }

    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    // 80% of the way from the middle to the table, facing it.
    SetPlayerPos(playerid,
        SHELL_CENTER_X + (ShellTable_Spots[index][0] - SHELL_CENTER_X) * 0.8,
        SHELL_CENTER_Y + (ShellTable_Spots[index][1] - SHELL_CENTER_Y) * 0.8,
        ShellTable_Spots[index][2]
    );
    SetPlayerFacingAngle(playerid, ShellTable_Spots[index][3]);
    return true;
}

// ==============================================================================================================================================================
// Money
//
// The shellgame include asks these when a player bets and wins. They use the
// account money (Player_GetMoney/Player_GiveMoney), which is saved to MySQL.
// ==============================================================================================================================================================
stock bool:ShellMoney_CanPay(const playerid, const amount)
{
    return amount >= 0 && Player_GetMoney(playerid) >= amount;
}

stock bool:ShellMoney_Pay(const playerid, const amount)
{
    if (!ShellMoney_CanPay(playerid, amount))
    {
        return false;
    }
    return Player_GiveMoney(playerid, -amount) != 0;
}

// Gives the player money (winnings or a refund).
//
// A round that was already decided is paid out after the player has left,
// which is after their account was saved. Those payouts go straight to the
// database instead, so they aren't lost.
stock bool:ShellMoney_Credit(const playerid, const amount)
{
    if (amount < 0)
    {
        return false;
    }

    if (ShellMoney_Leaving[playerid])
    {
        new query[128];
        mysql_format(Database_GetHandle(), query, sizeof(query),
            "UPDATE `accounts` SET `money` = `money` + %d WHERE `id` = %d", amount, ShellMoney_LeavingAccount[playerid]);
        return Database_Execute(query) != 0;
    }
    return Player_GiveMoney(playerid, amount) != 0;
}

stock ShellMoney_SetLeaving(const playerid, const bool:leaving)
{
    ShellMoney_Leaving[playerid] = leaving;
    ShellMoney_LeavingAccount[playerid] = leaving ? Player_GetAccountID(playerid) : 0;
    return 1;
}

stock bool:ShellMoney_IsLeaving(const playerid)
{
    return ShellMoney_Leaving[playerid];
}

// ==============================================================================================================================================================
// Event log
// ==============================================================================================================================================================
stock ShellLog_Create(const playerid)
{
    ShellLog_Destroy(playerid);
    ShellLog_Visible[playerid] = true;
    for (new line; line < SHELL_LOG_LINES; line++)
    {
        ShellLog_Lines[playerid][line][0] = EOS;
    }

    new const PlayerText:log = CreatePlayerTextDraw(playerid, SHELL_LOG_X, SHELL_LOG_Y, "Shell game ready");
    PlayerTextDrawLetterSize(playerid, log, 0.20, 0.95);
    PlayerTextDrawAlignment(playerid, log, TEXT_DRAW_ALIGN_RIGHT);
    PlayerTextDrawColour(playerid, log, 0xFFFFFFFF);
    PlayerTextDrawSetShadow(playerid, log, false);
    PlayerTextDrawSetOutline(playerid, log, true);
    PlayerTextDrawBackgroundColour(playerid, log, 0x00000000);
    PlayerTextDrawFont(playerid, log, TEXT_DRAW_FONT_1);
    PlayerTextDrawSetProportional(playerid, log, true);
    PlayerTextDrawUseBox(playerid, log, false);
    PlayerTextDrawSetSelectable(playerid, log, false);
    PlayerTextDrawShow(playerid, log);
    ShellLog_TextDraw[playerid] = log;
    return 1;
}

stock ShellLog_Destroy(const playerid)
{
    if (ShellLog_TextDraw[playerid] != INVALID_PLAYER_TEXT_DRAW)
    {
        PlayerTextDrawDestroy(playerid, ShellLog_TextDraw[playerid]);
        ShellLog_TextDraw[playerid] = INVALID_PLAYER_TEXT_DRAW;
    }
    return 1;
}

stock bool:ShellLog_IsVisible(const playerid)
{
    return ShellLog_Visible[playerid];
}

// Line `line` of the player's log (0 is the newest).
stock ShellLog_GetLine(const playerid, const line, text[], const size = sizeof(text))
{
    if (!(0 <= line < SHELL_LOG_LINES))
    {
        text[0] = EOS;
        return 0;
    }
    strcopy(text, ShellLog_Lines[playerid][line], size);
    return 1;
}

static stock ShellLog_Refresh(const playerid)
{
    if (ShellLog_TextDraw[playerid] == INVALID_PLAYER_TEXT_DRAW)
    {
        return 0;
    }

    new text[SHELL_LOG_LINES * (SHELL_LOG_LINE_LENGTH + 3)];
    for (new line; line < SHELL_LOG_LINES; line++)
    {
        if (ShellLog_Lines[playerid][line][0] == EOS)
        {
            continue;
        }
        if (text[0] != EOS)
        {
            strcat(text, "~n~");
        }
        strcat(text, ShellLog_Lines[playerid][line]);
    }
    PlayerTextDrawSetString(playerid, ShellLog_TextDraw[playerid], text[0] == EOS ? ("Shell game ready") : text);
    return 1;
}

// Shows or hides the log. Returns true if it's now visible.
stock bool:ShellLog_Toggle(const playerid)
{
    ShellLog_Visible[playerid] = !ShellLog_Visible[playerid];
    if (ShellLog_TextDraw[playerid] != INVALID_PLAYER_TEXT_DRAW)
    {
        if (ShellLog_Visible[playerid])
        {
            PlayerTextDrawShow(playerid, ShellLog_TextDraw[playerid]);
            ShellLog_Refresh(playerid);
        }
        else
        {
            PlayerTextDrawHide(playerid, ShellLog_TextDraw[playerid]);
        }
    }
    return ShellLog_Visible[playerid];
}

// Adds a line to one player's log.
stock ShellLog_AddForPlayer(const playerid, const text[])
{
    for (new line = SHELL_LOG_LINES - 1; line > 0; line--)
    {
        strcopy(ShellLog_Lines[playerid][line], ShellLog_Lines[playerid][line - 1], SHELL_LOG_LINE_LENGTH);
    }
    strcopy(ShellLog_Lines[playerid][0], text, SHELL_LOG_LINE_LENGTH);
    ShellLog_Refresh(playerid);
    return 1;
}

// Adds a line to everyone's log (and the server console).
stock ShellLog_Add(const text[])
{
    printf("[shellgame] %s", text);
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsPlayerConnected(playerid) && !IsPlayerNPC(playerid))
        {
            ShellLog_AddForPlayer(playerid, text);
        }
    }
    return 1;
}
