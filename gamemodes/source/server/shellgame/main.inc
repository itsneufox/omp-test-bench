/*
    !        neufox's OMP Test Bench: Shell Game Module
    *        Created by itsneufox

    ?        Description:
             Creates the tables, connects the shellgame include to account
             money and shows its events in each player's log.

             The OnShellGame... callbacks are real publics, not hooks: the
             shellgame include only calls them if a public with that name
             exists, and it reads what they return.
*/
// ==============================================================================================================================================================
#include "source/server/shellgame/api"

#include <pp_hooks>

// ==============================================================================================================================================================
// Money (see ShellMoney_ in api.inc)
// ==============================================================================================================================================================
public OnShellGameCanPay(playerid, tableid, amount)
{
    #pragma unused tableid
    return ShellMoney_CanPay(playerid, amount);
}

public OnShellGamePay(playerid, tableid, amount)
{
    #pragma unused tableid
    return ShellMoney_Pay(playerid, amount);
}

public OnShellGamePayout(playerid, tableid, amount)
{
    #pragma unused tableid
    return ShellMoney_Credit(playerid, amount);
}

public OnShellGameRefund(playerid, tableid, amount)
{
    #pragma unused tableid
    return ShellMoney_Credit(playerid, amount);
}

// ==============================================================================================================================================================
// Events (shown in everyone's log)
// ==============================================================================================================================================================
public OnShellGameTableCreated(tableid)
{
    new message[SHELL_LOG_LINE_LENGTH];
    format(message, sizeof(message), "Table ID %d created (object model %d).", tableid, SHELLGAME_MODEL_TABLE);
    ShellLog_Add(message);
    return 1;
}

public OnShellGameEnterArea(playerid, tableid)
{
    new message[SHELL_LOG_LINE_LENGTH];
    format(message, sizeof(message), "%s entered table %d range.", ReturnPlayerName(playerid), tableid);
    ShellLog_Add(message);
    return 1;
}

public OnShellGameLeaveArea(playerid, tableid)
{
    new message[SHELL_LOG_LINE_LENGTH];
    format(message, sizeof(message), "%s left table %d range.", ReturnPlayerName(playerid), tableid);
    ShellLog_Add(message);
    return 1;
}

public OnShellGameRoundStart(playerid, tableid, level, stake)
{
    new message[SHELL_LOG_LINE_LENGTH];
    format(message, sizeof(message), "%s: table %d level %d started ($%d).", ReturnPlayerName(playerid), tableid, level, stake);
    ShellLog_Add(message);
    return 1;
}

public OnShellGameShuffleComplete(playerid, tableid, level)
{
    new message[SHELL_LOG_LINE_LENGTH];
    format(message, sizeof(message), "%s: table %d level %d ready to choose.", ReturnPlayerName(playerid), tableid, level);
    ShellLog_Add(message);
    return 1;
}

public OnShellGameChoiceLocked(playerid, tableid, level, E_SHELLGAME_SLOT:selectedSlot, responseMs, selectorMoves)
{
    #pragma unused level
    new message[SHELL_LOG_LINE_LENGTH];
    format(message, sizeof(message), "%s: table %d chose slot %d (%dms, %d moves).", ReturnPlayerName(playerid), tableid, _:selectedSlot, responseMs, selectorMoves);
    ShellLog_Add(message);
    return 1;
}

public OnShellGameResult(playerid, tableid, level, E_SHELLGAME_SLOT:selectedSlot, E_SHELLGAME_SLOT:ballSlot, E_SHELLGAME_RESULT:result, stake, returnAmount)
{
    #pragma unused level
    new message[SHELL_LOG_LINE_LENGTH];
    format(message, sizeof(message), "%s: table %d result %d (pick %d, ball %d, $%d->$%d).", ReturnPlayerName(playerid), tableid, _:result, _:selectedSlot, _:ballSlot, stake, returnAmount);
    ShellLog_Add(message);
    return 1;
}

public OnShellGameLevelUp(playerid, tableid, newLevel)
{
    new message[SHELL_LOG_LINE_LENGTH];
    format(message, sizeof(message), "%s: table %d advanced to level %d.", ReturnPlayerName(playerid), tableid, newLevel);
    ShellLog_Add(message);
    return 1;
}

public OnShellGameEnd(playerid, tableid, E_SHELLGAME_END_REASON:reason, level, totalNet)
{
    new message[SHELL_LOG_LINE_LENGTH];
    format(message, sizeof(message), "%s: table %d ended (reason %d, level %d, net $%d).", ReturnPlayerName(playerid), tableid, _:reason, level, totalNet);
    ShellLog_Add(message);
    return 1;
}

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnGameModeInit()
{
    new const created = ShellTable_CreateAll();
    printf("  [SHELLGAME] %d of %d tables created.", created, ShellTable_GetCount());
    return 0;
}

hook OnPlayerConnect(playerid)
{
    ShellMoney_SetLeaving(playerid, false);
    if (!IsPlayerNPC(playerid))
    {
        ShellLog_Create(playerid);
    }
    return 0;
}

// Runs before the accounts module saves (server modules load first), so the
// round is settled from here on with the account in mind.
hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    ShellMoney_SetLeaving(playerid, true);
    ShellLog_Destroy(playerid);
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    if (ShellGame_GetPlayerState(playerid) != SHELLGAME_STATE_NONE)
    {
        ShellGame_Stop(playerid);
    }
    return 0;
}

// ==============================================================================================================================================================
// Commands
// ==============================================================================================================================================================
// Shared by /table and /table0 ... /table7.
static stock ShellTable_Teleport(const playerid, const index)
{
    if (!ShellTable_MoveTo(playerid, index))
    {
        return SendErrorMessage(playerid, "There is no table %d. Tables go from 0 to %d.", index, ShellTable_GetCount() - 1);
    }

    new message[SHELL_LOG_LINE_LENGTH];
    format(message, sizeof(message), "Moved to table %d. Type /shell to play.", index);
    SendInfoMessage(playerid, "%s", message);
    ShellLog_AddForPlayer(playerid, message);
    return 1;
}

CMD:table(playerid, params[])
{
    new index;
    if (sscanf(params, "i", index))
    {
        return SendUsageMessage(playerid, "/table [0-%d]  (or /table0 ... /table%d)", ShellTable_GetCount() - 1, ShellTable_GetCount() - 1);
    }
    return ShellTable_Teleport(playerid, index);
}

// /table0 ... /table7 are short for /table 0 ... /table 7.
CMD:table0(playerid, params[]) return ShellTable_Teleport(playerid, 0);
CMD:table1(playerid, params[]) return ShellTable_Teleport(playerid, 1);
CMD:table2(playerid, params[]) return ShellTable_Teleport(playerid, 2);
CMD:table3(playerid, params[]) return ShellTable_Teleport(playerid, 3);
CMD:table4(playerid, params[]) return ShellTable_Teleport(playerid, 4);
CMD:table5(playerid, params[]) return ShellTable_Teleport(playerid, 5);
CMD:table6(playerid, params[]) return ShellTable_Teleport(playerid, 6);
CMD:table7(playerid, params[]) return ShellTable_Teleport(playerid, 7);

CMD:shell(playerid, params[])
{
    new const E_SHELLGAME_STATE:shell_state = ShellGame_GetPlayerState(playerid);
    new bool:started;

    if (shell_state == SHELLGAME_STATE_BETWEEN_ROUNDS)
    {
        started = ShellGame_Continue(playerid);
    }
    else if (shell_state == SHELLGAME_STATE_NONE)
    {
        new const tableid = ShellTable_FindNear(playerid);
        if (tableid == INVALID_SHELLGAME_TABLE)
        {
            return SendErrorMessage(playerid, "Stand within %.0f metres of a table first: /table0 to /table%d.", SHELL_TABLE_RADIUS, ShellTable_GetCount() - 1);
        }
        started = ShellGame_Start(playerid, tableid, true);
    }

    if (!started)
    {
        SendErrorMessage(playerid, "The shell game can't start right now (not enough money, or a round is running).");
    }
    return 1;
}

// Shared by /left, /centre and /right.
static stock ShellTable_Choose(const playerid, const E_SHELLGAME_SLOT:slot)
{
    if (!ShellGame_Select(playerid, slot))
    {
        SendErrorMessage(playerid, "You can only choose a shell while the shells are waiting for you.");
    }
    return 1;
}

CMD:left(playerid, params[]) return ShellTable_Choose(playerid, SHELLGAME_SLOT_LEFT);
CMD:centre(playerid, params[]) return ShellTable_Choose(playerid, SHELLGAME_SLOT_CENTRE);
alias:centre("center")
CMD:right(playerid, params[]) return ShellTable_Choose(playerid, SHELLGAME_SLOT_RIGHT);

CMD:shellstop(playerid, params[])
{
    if (!ShellGame_Stop(playerid))
    {
        return SendErrorMessage(playerid, "You aren't playing the shell game (or the shells are being revealed).");
    }
    return 1;
}

CMD:shellstatus(playerid, params[])
{
    SendInfoMessage(playerid, "Shell state: %d | table ID: %d | level: %d | money: $%d", _:ShellGame_GetPlayerState(playerid), ShellGame_GetPlayerTable(playerid), ShellGame_GetPlayerLevel(playerid), Player_GetMoney(playerid));
    return 1;
}

CMD:togglelog(playerid, params[])
{
    if (ShellLog_Toggle(playerid))
    {
        SendSuccessMessage(playerid, "Shell event log shown.");
    }
    else
    {
        SendInfoMessage(playerid, "Shell event log hidden. /togglelog shows it again.");
    }
    return 1;
}
