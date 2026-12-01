/*
    !        neufox's OMP Test Bench: Core Commands (time, timers, functions, console)
    *        Created by itsneufox

    ?        Description:
             time.inc, the open.mp timer natives (each player can run
             CORE_MAX_TIMERS of their own), calling public functions,
             printing to the console, format and SHA-256.
*/

CMD:gettime(playerid, params[])
{
    new hour, minute, second, year, month, day, granularity;
    new const timestamp = gettime(hour, minute, second);
    new const yearday = getdate(year, month, day);
    new const ticks = tickcount(granularity);
    SendInfoMessage(playerid, "gettime: %02d:%02d:%02d, timestamp %d", hour, minute, second, timestamp);
    SendInfoMessage(playerid, "getdate: %04d-%02d-%02d, day %d of the year", year, month, day, yearday);
    SendInfoMessage(playerid, "tickcount: %d (granularity %d), GetTickCount: %d", ticks, granularity, GetTickCount());
    return 1;
}

// True if `seconds` falls on 31 December of a leap year (or the day after
// cvttimestamp loses count there).
stock bool:Core_IsLastDayOfLeapYear(seconds)
{
    for (new year = 1970; ; year++)
    {
        new const bool:leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        new const length = (leap ? 366 : 365) * 86400;
        if (seconds < length)
        {
            return leap && seconds >= 365 * 86400;
        }
        seconds -= length;
    }
}

CMD:cvttimestamp(playerid, params[])
{
    new seconds, year, month, day, hour, minute, second;
    if (sscanf(params, "i", seconds))
    {
        return SendUsageMessage(playerid, "/cvttimestamp [seconds since 1970]");
    }
    if (seconds < 0)
    {
        return SendErrorMessage(playerid, "The timestamp can't be negative.");
    }
    // The include's cvttimestamp never counts 29 February, so it reads out of
    // bounds on the last day of a leap year.
    if (Core_IsLastDayOfLeapYear(seconds))
    {
        return SendErrorMessage(playerid, "cvttimestamp breaks on 31 December of a leap year (see /corehelp 4).");
    }
    cvttimestamp(seconds, year, month, day, hour, minute, second);
    SendInfoMessage(playerid, "cvttimestamp(%d) = %04d-%02d-%02d %02d:%02d:%02d", seconds, year, month, day, hour, minute, second);
    return 1;
}

CMD:settimer(playerid, params[])
{
    new milliseconds, once;
    if (sscanf(params, "iI(0)", milliseconds, once))
    {
        return SendUsageMessage(playerid, "/settimer [ms, 0 stops it] [once 1 or 0] (the script's single @timer)");
    }
    new const owner = Core_GetSetTimerOwner();
    if (owner != INVALID_PLAYER_ID && owner != playerid)
    {
        return SendErrorMessage(playerid, "%s is using the @timer right now.", ReturnPlayerName(owner));
    }
    if (!Core_SetScriptTimer(playerid, milliseconds, bool:once))
    {
        return SendErrorMessage(playerid, "Use 0 or %d to %d ms.", CORE_MIN_TIMER_MS, CORE_MAX_TIMER_MS);
    }
    if (milliseconds)
    {
        SendSuccessMessage(playerid, "settimer(%d, %s): @timer runs up to %d times.", milliseconds, once ? "once" : "repeating", CORE_SETTIMER_FIRES);
    }
    else
    {
        SendSuccessMessage(playerid, "settimer(0): @timer stopped.");
    }
    return 1;
}

CMD:delay(playerid, params[])
{
    new milliseconds;
    if (sscanf(params, "i", milliseconds) || !(0 <= milliseconds <= CORE_MAX_DELAY_MS))
    {
        return SendUsageMessage(playerid, "/delay [0-%d ms] (blocks the whole server)", CORE_MAX_DELAY_MS);
    }
    new const start = tickcount();
    delay(milliseconds);
    SendInfoMessage(playerid, "delay(%d) took %d ms.", milliseconds, tickcount() - start);
    return 1;
}

CMD:timer(playerid, params[])
{
    new action[8], value, repeat;
    if (sscanf(params, "s[8]I(0)I(0)", action, value, repeat))
    {
        return SendUsageMessage(playerid, "/timer [start ms repeat, kill id, info id or count]");
    }
    if (!strcmp(action, "start", true))
    {
        if (!(CORE_MIN_TIMER_MS <= value <= CORE_MAX_TIMER_MS))
        {
            return SendErrorMessage(playerid, "Use %d to %d ms.", CORE_MIN_TIMER_MS, CORE_MAX_TIMER_MS);
        }
        new const timerid = Core_StartTimer(playerid, value, bool:repeat);
        if (timerid == INVALID_TIMER)
        {
            return SendErrorMessage(playerid, "You can run %d timers. /timer kill one first.", CORE_MAX_TIMERS);
        }
        SendSuccessMessage(playerid, "SetTimerEx returned timer %d (%d ms, %s).", timerid, value, repeat ? "repeating" : "once");
    }
    else if (!strcmp(action, "kill", true))
    {
        if (!Core_KillTimer(playerid, value))
        {
            return SendErrorMessage(playerid, "Timer %d isn't one of yours.", value);
        }
        SendSuccessMessage(playerid, "KillTimer(%d): IsValidTimer is now %s.", value, IsValidTimer(value) ? "true" : "false");
    }
    else if (!strcmp(action, "info", true))
    {
        if (!IsValidTimer(value))
        {
            return SendInfoMessage(playerid, "IsValidTimer(%d) = false (GetTimerRemaining %d, GetTimerInterval %d)", value, GetTimerRemaining(value), GetTimerInterval(value));
        }
        SendInfoMessage(playerid, "Timer %d: repeating %s, interval %d ms, %d ms left", value, IsRepeatingTimer(value) ? "yes" : "no", GetTimerInterval(value), GetTimerRemaining(value));
    }
    else if (!strcmp(action, "count", true))
    {
        SendInfoMessage(playerid, "CountRunningTimers() = %d (%d of them yours)", CountRunningTimers(), Core_CountTimers(playerid));
    }
    else
    {
        return SendUsageMessage(playerid, "/timer [start ms repeat, kill id, info id or count]");
    }
    return 1;
}

CMD:callfunc(playerid, params[])
{
    new where[8], value;
    if (sscanf(params, "s[8]i", where, value))
    {
        return SendUsageMessage(playerid, "/callfunc [local or remote] [value] (calls Core_Echo, which doubles it)");
    }
    if (!strcmp(where, "local", true))
    {
        SendInfoMessage(playerid, "CallLocalFunction(\"Core_Echo\") returned %d", CallLocalFunction("Core_Echo", "dd", playerid, value));
    }
    else if (!strcmp(where, "remote", true))
    {
        SendInfoMessage(playerid, "CallRemoteFunction(\"Core_Echo\") returned %d", CallRemoteFunction("Core_Echo", "dd", playerid, value));
    }
    else
    {
        return SendUsageMessage(playerid, "/callfunc [local or remote] [value]");
    }
    return 1;
}

CMD:print(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsageMessage(playerid, "/print [text] (shows up in the server console)");
    }
    new line[160];
    format(line, sizeof(line), "[CORE] print from %s: %s", ReturnPlayerName(playerid), params);
    print(line);
    Print(line);
    printf("[CORE] printf from %s: %s", ReturnPlayerName(playerid), params);
    PrintF("[CORE] PrintF from %s: %s", ReturnPlayerName(playerid), params);
    SendSuccessMessage(playerid, "Printed to the console with print, Print, printf and PrintF.");
    return 1;
}

CMD:format(playerid, params[])
{
    new number, Float:value, text[32], output[144];
    if (sscanf(params, "ifs[32]", number, value, text))
    {
        return SendUsageMessage(playerid, "/format [whole number] [float] [word]");
    }
    new const length = Format(output, sizeof(output), "%%d %d | %%x %x | %%b %b | %%.2f %.2f | %%10s %10s | %%c %c", number, number, number & 0xFF, value, text, text[0]);
    SendInfoMessage(playerid, "Format returned %d:", length);
    SendInfoMessage(playerid, "%s", output);
    return 1;
}

CMD:sha256(playerid, params[])
{
    new text[64], salt[32], hash[65];
    if (sscanf(params, "s[64]S()[32]", text, salt))
    {
        return SendUsageMessage(playerid, "/sha256 [text] [salt]");
    }
    SHA256_Hash(text, salt, hash);
    SendInfoMessage(playerid, "SHA256_Hash: %s", hash);
    return 1;
}
