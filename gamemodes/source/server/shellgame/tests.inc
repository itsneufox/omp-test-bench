/*
    !        neufox's OMP Test Bench: Shell Game Tests
    *        Created by itsneufox

    ?        Description:
             The tables, the money (bets use account money) and the log.
             Player 0 is simulated, so the round itself (walking up to a
             table, the animations) is only checked in game.
*/
#include <pp_hooks>
hook OnTestBench()
{
    static const commands[][] = {
        "table", "table0", "table1", "table2", "table3", "table4", "table5", "table6", "table7",
        "shell", "left", "centre", "center", "right", "shellstop", "shellstatus", "togglelog"
    };
    for (new i; i < sizeof(commands); i++)
    {
        Test_CheckCommand(commands[i], ADMIN_LEVEL_NONE);
    }

    // Every table exists, where api.inc says, and only once.
    Test_Check(ShellGame_GetTableCount() == ShellTable_GetCount(), "shell: every table was created");
    for (new index; index < ShellTable_GetCount(); index++)
    {
        new const tableid = ShellTable_Get(index);
        Test_Check(ShellGame_IsValidTable(tableid), "shell: table is valid");
        new Float:x, Float:y, Float:z, Float:angle, Float:tx, Float:ty, Float:tz, Float:tangle;
        ShellTable_GetSpot(index, x, y, z, angle);
        Test_Check(ShellGame_GetTablePosition(tableid, tx, ty, tz, tangle), "shell: table position can be read");
        Test_Check(floatabs(tx - x) < 0.01 && floatabs(ty - y) < 0.01 && floatabs(tz - z) < 0.01, "shell: table is where api.inc says");
        for (new other; other < index; other++)
        {
            Test_Check(ShellTable_Get(other) != tableid, "shell: table IDs are unique");
        }
    }
    static const bad_indexes[] = { -1, cellmin, cellmax, 8, 100 };
    for (new i; i < sizeof(bad_indexes); i++)
    {
        Test_Check(ShellTable_Get(bad_indexes[i]) == INVALID_SHELLGAME_TABLE || (0 <= bad_indexes[i] < ShellTable_GetCount()), "shell: invalid table numbers give INVALID_SHELLGAME_TABLE");
        Test_Check(!ShellTable_MoveTo(0, bad_indexes[i]) || (0 <= bad_indexes[i] < ShellTable_GetCount()), "shell: can't move to a table that doesn't exist");
        new Float:x, Float:y, Float:z, Float:angle;
        Test_Check(!ShellTable_GetSpot(bad_indexes[i], x, y, z, angle) || (0 <= bad_indexes[i] < ShellTable_GetCount()), "shell: no spot for a missing table");
    }
    Test_Check(ShellTable_FindNear(0) == INVALID_SHELLGAME_TABLE, "shell: a player at the airport isn't at a table");

    // Money: every bet and payout goes through the account money.
    ShellMoney_SetLeaving(0, false);
    Player_SetMoney(0, 1000);
    Test_Check(OnShellGameCanPay(0, ShellTable_Get(0), 1000) != 0, "shell: can bet all of your money");
    Test_Check(OnShellGameCanPay(0, ShellTable_Get(0), 1001) == 0, "shell: can't bet more than you have");
    Test_Check(OnShellGameCanPay(0, ShellTable_Get(0), -1) == 0, "shell: can't bet a negative amount");
    Test_Check(OnShellGamePay(0, ShellTable_Get(0), 300) != 0 && Player_GetMoney(0) == 700, "shell: a bet takes the money");
    Test_Check(OnShellGamePay(0, ShellTable_Get(0), 701) == 0 && Player_GetMoney(0) == 700, "shell: a bet you can't afford takes nothing");
    Test_Check(OnShellGamePay(0, ShellTable_Get(0), -5) == 0 && Player_GetMoney(0) == 700, "shell: a negative bet takes nothing");
    Test_Check(OnShellGamePayout(0, ShellTable_Get(0), 600) != 0 && Player_GetMoney(0) == 1300, "shell: winnings are paid");
    Test_Check(OnShellGameRefund(0, ShellTable_Get(0), 300) != 0 && Player_GetMoney(0) == 1600, "shell: refunds are paid");
    Test_Check(OnShellGamePayout(0, ShellTable_Get(0), -1) == 0 && Player_GetMoney(0) == 1600, "shell: a negative payout is refused");
    Player_SetMoney(0, cellmax - 10);
    Test_Check(OnShellGamePayout(0, ShellTable_Get(0), 11) == 0 && Player_GetMoney(0) == cellmax - 10, "shell: a payout can't overflow the money");
    Test_Check(OnShellGamePayout(0, ShellTable_Get(0), 10) != 0 && Player_GetMoney(0) == cellmax, "shell: a payout up to the maximum works");
    for (new i; i < 200; i++)
    {
        new const balance = (Test_Next() & 0xFFFFF), amount = (Test_Next() & 0xFFFFF);
        Player_SetMoney(0, balance);
        Test_Check(bool:OnShellGameCanPay(0, 0, amount) == (amount <= balance), "shell: random affordability");
        Test_Check(bool:OnShellGamePay(0, 0, amount) == (amount <= balance) && Player_GetMoney(0) == ((amount <= balance) ? balance - amount : balance), "shell: random bet");
    }

    // A round decided after the player left (their account is already saved)
    // is paid straight into the database instead.
    Player_SetAccountID(0, 4242);
    Player_SetMoney(0, 50);
    pawn_call_public("OnPlayerDisconnect", "dd", 0, 1);
    Test_Check(ShellMoney_IsLeaving(0), "shell: leaving players are marked");
    new const queries_before = TestDb_Queries;
    Test_Check(OnShellGamePayout(0, 0, 250) != 0, "shell: payout after leaving succeeds");
    Test_Check(Player_GetMoney(0) == 50, "shell: payout after leaving doesn't touch the old session's money");
    Test_Check(TestDb_Queries == queries_before + 1 && strfind(TestDb_LastQuery, "SET `money` = `money` + 250 WHERE `id` = 4242") != -1, "shell: payout after leaving is added in the database");
    Test_Check(OnShellGameRefund(0, 0, 0) != 0, "shell: an empty refund after leaving is fine");
    pawn_call_public("OnPlayerConnect", "d", 0);
    Test_Check(!ShellMoney_IsLeaving(0), "shell: reconnecting clears the leaving mark");

    // The log keeps the newest lines first, and only the last SHELL_LOG_LINES.
    Test_ResetPlayer(0);
    ShellLog_Create(0);
    new line[SHELL_LOG_LINE_LENGTH], expected[SHELL_LOG_LINE_LENGTH];
    for (new i; i < SHELL_LOG_LINES + 5; i++)
    {
        format(line, sizeof(line), "event %d", i);
        ShellLog_AddForPlayer(0, line);
    }
    ShellLog_GetLine(0, 0, line);
    format(expected, sizeof(expected), "event %d", SHELL_LOG_LINES + 4);
    Test_Check(!strcmp(line, expected), "shell: newest log line comes first");
    ShellLog_GetLine(0, SHELL_LOG_LINES - 1, line);
    format(expected, sizeof(expected), "event %d", 5);
    Test_Check(!strcmp(line, expected), "shell: log keeps only the last lines");
    Test_Check(!ShellLog_GetLine(0, SHELL_LOG_LINES, line) && line[0] == EOS, "shell: no line past the end");
    new long_text[256];
    for (new i; i < sizeof(long_text) - 1; i++) long_text[i] = 'x';
    ShellLog_AddForPlayer(0, long_text);
    ShellLog_GetLine(0, 0, line);
    Test_Check(strlen(line) == SHELL_LOG_LINE_LENGTH - 1, "shell: long log lines are cut, not overflowed");
    Test_Check(ShellLog_IsVisible(0), "shell: log starts visible");
    Test_Check(!ShellLog_Toggle(0) && !ShellLog_IsVisible(0), "shell: /togglelog hides the log");
    Test_Check(ShellLog_Toggle(0) && ShellLog_IsVisible(0), "shell: /togglelog shows it again");

    // Commands with nothing going on fail politely (and don't crash).
    Test_Check(ShellGame_GetPlayerState(0) == SHELLGAME_STATE_NONE, "shell: player isn't playing");
    Test_Command("shell");
    Test_Check(ShellGame_GetPlayerState(0) == SHELLGAME_STATE_NONE, "shell: /shell away from a table doesn't start a game");
    Test_Command("shellstop");
    Test_Command("left");
    Test_Command("shellstatus");
    Test_Command("table", "3");
    Test_Command("table", "99");
    Test_Command("table", "");
    for (new i; i < sizeof(commands); i++)
    {
        Test_FuzzCommand(commands[i], 20);
    }
    Test_Check(ShellGame_GetTableCount() == ShellTable_GetCount(), "shell: commands don't destroy tables");

    ShellLog_Destroy(0);
    Test_ResetPlayer(0);
    return 0;
}
