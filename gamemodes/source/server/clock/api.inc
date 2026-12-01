/*
    !        neufox's Base Script: Clock API
    *        Created by itsneufox

    ?        Description:
             A shared in-game clock. One real second is one game minute, so a
             full day takes 24 real minutes. Every player sees the same time.

             It's also a small example of a repeating timer (SetTimer plus a
             public function).
*/
// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
#define CLOCK_TICK_MS               (1000) // Real milliseconds per game minute
#define CLOCK_START_HOUR            (12)

static Clock_Hour = CLOCK_START_HOUR;
static Clock_Minute = 0;
static Clock_Timer = INVALID_TIMER;

forward Clock_Tick();

// ==============================================================================================================================================================
// Getters and setters
// ==============================================================================================================================================================
stock Clock_GetHour()
{
    return Clock_Hour;
}

stock Clock_GetMinute()
{
    return Clock_Minute;
}

stock Clock_GetTime(&hour, &minute)
{
    hour = Clock_Hour;
    minute = Clock_Minute;
    return 1;
}

// Jumps the clock to a new time and shows it to everyone straight away.
stock bool:Clock_SetTime(const hour, const minute = 0)
{
    if (!(0 <= hour <= 23) || !(0 <= minute <= 59))
    {
        return false;
    }

    Clock_Hour = hour;
    Clock_Minute = minute;
    SetWorldTime(Clock_Hour);
    Clock_SyncAll();
    return true;
}

// ==============================================================================================================================================================
// Syncing
// ==============================================================================================================================================================
stock Clock_SyncPlayer(const playerid)
{
    SetPlayerTime(playerid, Clock_Hour, Clock_Minute);
    return 1;
}

stock Clock_SyncAll()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsPlayerConnected(playerid))
        {
            Clock_SyncPlayer(playerid);
        }
    }
    return 1;
}

// ==============================================================================================================================================================
// Timer
// ==============================================================================================================================================================
stock Clock_Start()
{
    Clock_Stop();
    SetWorldTime(Clock_Hour);
    Clock_Timer = SetTimer("Clock_Tick", CLOCK_TICK_MS, true);
    return 1;
}

stock Clock_Stop()
{
    if (Clock_Timer != INVALID_TIMER)
    {
        KillTimer(Clock_Timer);
        Clock_Timer = INVALID_TIMER;
    }
    return 1;
}

public Clock_Tick()
{
    if (++Clock_Minute == 60)
    {
        Clock_Minute = 0;

        if (++Clock_Hour == 24)
        {
            Clock_Hour = 0;
        }

        SetWorldTime(Clock_Hour);
    }

    Clock_SyncAll();
    return 1;
}
