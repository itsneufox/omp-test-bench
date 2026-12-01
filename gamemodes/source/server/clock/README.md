# Clock Module

One shared in-game clock. One real second is one game minute.

## File Layout

- `api.inc`: clock state, timer, getters and setters.
- `main.inc`: starts and stops the clock, shows it to players when they spawn.

## Public API

- `Clock_GetHour()`, `Clock_GetMinute()`, `Clock_GetTime(&hour, &minute)`.
- `Clock_SetTime(hour, minute = 0)`: returns `false` for an invalid time.
- `Clock_SyncPlayer(playerid)`, `Clock_SyncAll()`.
- `Clock_Start()`, `Clock_Stop()`.

Change `CLOCK_TICK_MS` in `api.inc` to make days longer or shorter.
