/*
    !        neufox's OMP Test Bench: Core Playground Tests (time, timers, functions, console)
    *        Created by itsneufox

    ?        Description:
             Called from tests.inc. Core_TestTimersAsync waits for real timers
             (about 250 ms).
*/
static Core_TestTimerCalls;

forward Core_TestTimerTarget();
public Core_TestTimerTarget()
{
    Core_TestTimerCalls++;
    return 1;
}

stock Core_DayOfYear(const year, const month, const day)
{
    static const days[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    new const bool:leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    return days[month - 1] + day + ((leap && month > 2) ? 1 : 0);
}

stock Core_TestTime()
{
    new hour, minute, second, year, month, day;
    new const timestamp = gettime(hour, minute, second);
    // docs: returns a Unix timestamp. This build was made after 2026-01-01.
    Test_Check(timestamp > 1767225600, "time: gettime returns a Unix timestamp");
    Test_Check(0 <= hour <= 23 && 0 <= minute <= 59 && 0 <= second <= 59, "time: gettime fills in the time");
    Test_Check(gettime() - timestamp <= 1, "time: gettime with no arguments returns the same timestamp");
    new const yearday = getdate(year, month, day);
    Test_Check(year >= 2026 && 1 <= month <= 12 && 1 <= day <= 31, "time: getdate fills in the date");
    // docs: "the number of days since the start of the year". 1 January counts as day 1.
    Test_Check(yearday == Core_DayOfYear(year, month, day), "time: getdate returns the day of the year (1 January = 1)");

    new granularity;
    new const ticks = tickcount(granularity);
    Test_Check(granularity > 0, "time: tickcount gives a granularity");
    delay(5);
    Test_Check(tickcount() - ticks >= 5, "time: delay(5) waits at least 5 ms (tickcount)");
    new const before = GetTickCount();
    delay(3);
    Test_Check(GetTickCount() - before >= 2, "time: GetTickCount counts milliseconds");

    // cvttimestamp (no docs page; the include's description).
    cvttimestamp(0, year, month, day, hour, minute, second);
    Test_Check(year == 1970 && month == 1 && day == 1 && hour == 0 && minute == 0 && second == 0, "time: cvttimestamp(0) is 1970-01-01 00:00:00");
    cvttimestamp(1704067199, year, month, day, hour, minute, second);
    Test_Check(year == 2023 && month == 12 && day == 31 && hour == 23 && minute == 59 && second == 59, "time: cvttimestamp(1704067199) is 2023-12-31 23:59:59");
    cvttimestamp(1796167061, year, month, day, hour, minute, second);
    Test_Check(year == 2026 && month == 12 && day == 1 && hour == 23 && minute == 17 && second == 41, "time: cvttimestamp(1796167061) is 2026-12-01 23:17:41");
    // The include's cvttimestamp never counts 29 February: 2024-02-29 comes back
    // as 2024-03-01, and 31 December of a leap year reads past its month table.
    cvttimestamp(1709164800, year, month, day, hour, minute, second);
    Test_Check(year == 2024 && month == 3 && day == 1, "time: cvttimestamp turns 2024-02-29 into 2024-03-01 (include bug)");
    Test_Check(Core_IsLastDayOfLeapYear(1735603200) && Core_IsLastDayOfLeapYear(1735689599), "time: 2024-12-31 is caught before cvttimestamp breaks");
    Test_Check(!Core_IsLastDayOfLeapYear(1735689600) && !Core_IsLastDayOfLeapYear(1704067199) && !Core_IsLastDayOfLeapYear(1709164800), "time: other days are fine");

    // settimer (time.inc) runs the script's @timer with SetTimer.
    new const running = CountRunningTimers();
    Test_Check(Core_SetScriptTimer(1, 500, false), "time: settimer starts the @timer");
    Test_Check(CountRunningTimers() == running + 1, "time: settimer adds one running timer");
    Test_Check(Core_SetScriptTimer(1, 500, true) && CountRunningTimers() == running + 1, "time: settimer again replaces the timer");
    Test_Check(Core_SetScriptTimer(1, 0, false) && CountRunningTimers() == running, "time: settimer(0) stops it");
    Test_Check(Core_GetSetTimerOwner() == INVALID_PLAYER_ID, "time: nobody owns the stopped @timer");
    Test_Check(!Core_SetScriptTimer(1, 5, false) && !Core_SetScriptTimer(1, -1, false), "time: /settimer refuses intervals under 100 ms");
    return 1;
}

stock Core_TestTimers()
{
    new const running = CountRunningTimers();
    new const timerid = SetTimer("Core_TestTimerTarget", 1000, true);
    Test_Check(timerid >= 1, "timers: SetTimer IDs start at 1 (docs)");
    Test_Check(IsValidTimer(timerid), "timers: IsValidTimer is true for a running timer (docs)");
    Test_Check(IsRepeatingTimer(timerid), "timers: IsRepeatingTimer is true for a repeating timer (docs)");
    Test_Check(GetTimerInterval(timerid) == 1000, "timers: GetTimerInterval (docs)");
    new const remaining = GetTimerRemaining(timerid);
    Test_Check(0 < remaining <= 1000, "timers: GetTimerRemaining is within the interval (docs)");
    Test_Check(CountRunningTimers() == running + 1, "timers: CountRunningTimers counts the new timer (docs)");
    // docs: KillTimer always returns 0. open.mp 1.6.7 returns true, and false for a dead timer.
    Test_Check(KillTimer(timerid), "timers: KillTimer returns true for a running timer");
    Test_Check(!IsValidTimer(timerid), "timers: IsValidTimer is false after KillTimer");
    Test_Check(!KillTimer(timerid), "timers: KillTimer returns false for a killed timer");
    Test_Check(!IsRepeatingTimer(timerid), "timers: IsRepeatingTimer is false for a killed timer");
    Test_Check(CountRunningTimers() == running, "timers: CountRunningTimers goes back down");
    Test_Check(GetTimerInterval(timerid) == -1 && GetTimerRemaining(timerid) == -1, "timers: GetTimerInterval and GetTimerRemaining are -1 for a killed timer");
    Test_Check(!IsValidTimer(INVALID_TIMER) && !IsValidTimer(-1) && !KillTimer(INVALID_TIMER), "timers: invalid IDs are refused");
    Test_Check(GetTimerInterval(99999) == -1 && GetTimerRemaining(99999) == -1, "timers: -1 for a timer that never existed");

    new const once = SetTimerEx("Core_TestTimerTarget", 1000, false, "d", 5);
    Test_Check(IsValidTimer(once) && !IsRepeatingTimer(once), "timers: SetTimerEx one-shot timer is not repeating");
    KillTimer(once);
    // Not in the docs: a timer for a public that doesn't exist is still created.
    new const missing = SetTimer("Core_NoSuchPublic", 1000, false);
    Test_Check(missing != INVALID_TIMER && IsValidTimer(missing), "timers: SetTimer with a missing public still returns a timer");
    KillTimer(missing);

    // The /timer slots: 3 per player, only your own can be killed.
    Test_Check(Core_CountTimers(1) == 0, "timers: player 1 starts with no timers");
    new ids[CORE_MAX_TIMERS];
    for (new i; i < CORE_MAX_TIMERS; i++)
    {
        ids[i] = Core_StartTimer(1, 5000, true);
    }
    Test_Check(Core_CountTimers(1) == CORE_MAX_TIMERS && IsValidTimer(ids[CORE_MAX_TIMERS - 1]), "timers: a player can start 3 timers");
    Test_Check(Core_StartTimer(1, 5000, true) == INVALID_TIMER, "timers: a 4th is refused");
    Test_Check(Core_StartTimer(2, 50, false) == INVALID_TIMER && Core_StartTimer(2, 60001, false) == INVALID_TIMER, "timers: intervals outside 100-60000 ms are refused");
    Test_Check(Core_StartTimer(-1, 500, false) == INVALID_TIMER && Core_StartTimer(MAX_PLAYERS, 500, false) == INVALID_TIMER, "timers: bad player IDs are refused");
    Test_Check(!Core_KillTimer(2, ids[0]) && IsValidTimer(ids[0]), "timers: another player's timer can't be killed");
    Test_Check(Core_KillTimer(1, ids[0]) && !IsValidTimer(ids[0]) && Core_CountTimers(1) == CORE_MAX_TIMERS - 1, "timers: the owner can kill it");
    Core_ReleaseAll(1);
    Test_Check(Core_CountTimers(1) == 0 && !IsValidTimer(ids[1]) && !IsValidTimer(ids[2]), "timers: cleanup kills the player's timers");

    // CallLocalFunction / CallRemoteFunction
    Test_Check(CallLocalFunction("Core_Echo", "dd", 0, 21) == 42, "functions: CallLocalFunction returns what the function returned (docs)");
    Test_Check(CallLocalFunction("Core_NoSuchPublic", "") == 0, "functions: CallLocalFunction is 0 for a missing function (docs)");
    Test_Check(CallRemoteFunction("Core_Echo", "dd", 0, -4) == -8, "functions: CallRemoteFunction returns the last public's value (docs)");
    Test_Check(CallRemoteFunction("Core_NoSuchPublic", "") == 0, "functions: CallRemoteFunction with no such public is 0");
    Test_Check(CallLocalFunction("", "") == 0, "functions: CallLocalFunction with an empty name (docs: crash fixed in open.mp)");
    return 1;
}

stock Core_TestConsole()
{
    new output[64];
    // Format is format under another name. docs: no specific return value.
    Format(output, sizeof(output), "%d-%s-%.2f", 5, "x", 1.5);
    Test_Check(!strcmp(output, "5-x-1.50"), "console: Format writes the formatted text");
    Format(output, 4, "%s", "abcdefgh");
    Test_Check(!strcmp(output, "abc"), "console: Format stops at len");
    Format(output, sizeof(output), "%x %b %c %%", 255, 5, 'A');
    Test_Check(!strcmp(output, "FF 101 A %"), "console: Format %x %b %c %% (printf docs specifiers)");
    // print/printf/Print/PrintF have no return value and write to the console
    // only, so these lines just have to run.
    print("[CORE] test: print");
    Print("[CORE] test: Print");
    printf("[CORE] test: printf %d %s", 1, "ok");
    PrintF("[CORE] test: PrintF %d %s", 2, "ok");
    Test_Check(true, "console: print, Print, printf and PrintF ran");

    // docs example: SHA256_PassHash("test", "78sdjs86d2h") (SHA256_Hash is the same native).
    new hash[65];
    SHA256_Hash("test", "78sdjs86d2h", hash);
    Test_Check(!strcmp(hash, "CD16A1C8BF5792B48142FF6B67C9CB5B1BDC7260D8D11AFBA6BCDE0933A3C0AF"), "console: SHA256_Hash matches the docs example");
    SHA256_Hash("", "", hash);
    Test_Check(!strcmp(hash, "E3B0C44298FC1C149AFBF4C8996FB92427AE41E4649B934CA495991B7852B855"), "console: SHA256_Hash of nothing is the SHA-256 of an empty string");
    new short_hash[9];
    SHA256_Hash("test", "78sdjs86d2h", short_hash);
    Test_Check(!strcmp(short_hash, "CD16A1C8"), "console: SHA256_Hash stops at the buffer size");
    return 1;
}

// Waits for real timers: a 100 ms one-shot SetTimer and a 100 ms @timer.
// They aren't owned by a player: players' things are released whenever a
// player (or an NPC, which takes IDs from the top) disconnects in other tests.
forward Core_TestTimersAsync();
public Core_TestTimersAsync()
{
    Core_TestTimerCalls = 0;
    new const timerid = SetTimer("Core_TestTimerTarget", 100, false);
    Core_SetScriptTimer(INVALID_PLAYER_ID, 100, true);
    Test_Check(timerid != INVALID_TIMER && Core_GetSetTimerFires() == 0, "timers: async timers started");
    wait_ms(250);
    Test_Check(Core_TestTimerCalls == 1 && !IsValidTimer(timerid), "timers: a one-shot SetTimer calls its public once and ends");
    Test_Check(Core_GetSetTimerFires() == 1, "time: a single-shot settimer calls @timer once");
    Core_SetScriptTimer(INVALID_PLAYER_ID, 0, false);
    Test_EndAsync();
    return 1;
}
