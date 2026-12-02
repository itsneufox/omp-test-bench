# Core Playground

Every native in `core.inc`, `float.inc`, `string.inc`, `time.inc`, `console.inc` and `omp_core.inc` as a command, and tests that check them against the open.mp docs. `/corehelp [1-6]` lists the commands with the natives each one calls.

## Commands

All commands are level 0 (`ADMIN_LEVEL_NONE`): it's a test server.

| Page | Commands |
|------|----------|
| 1 core.inc | `/heapspace`, `/varargs`, `/charcase`, `/swapchars`, `/random`, `/minmax`, `/clamp`, `/property`, `/propertystr`, `/pubvar`, `/funcidx`, `/corecleanup` |
| 2 floats | `/float`, `/floatstr`, `/floatmath`, `/floatround`, `/floatsqroot`, `/floatlog`, `/trig`, `/arc`, `/atan2`, `/vectorsize` |
| 3 strings | `/strlen`, `/strpack`, `/strcat`, `/strmid`, `/strins`, `/strdel`, `/strval`, `/valstr`, `/strcmp`, `/strfind`, `/uucode`, `/memcpy` |
| 4 time | `/gettime`, `/cvttimestamp`, `/settimer`, `/delay`, `/timer`, `/callfunc`, `/print`, `/format`, `/sha256` |
| 5 server | `/serverinfo`, `/moderestart`, `/cvar`, `/serverrule`, `/gametextall`, `/hidegametextall`, `/msgall`, `/playermsgall`, `/deathmsg`, `/weaponinfo`, `/animname`, `/explosion`, `/nickname`, `/nickchar`, `/connectnpc` |
| 6 world | `/weather`, `/worldtime`, `/gravity`, `/gamemodetext`, `/nametagdistance`, `/chatradius`, `/markerradius`, `/playermarkers`, `/toggle`, `/coredefaults` |

## Rules

- Per player: 3 timers (`/timer`), 3 server rules (`/serverrule`, only new names; the build rules can't be touched), 5 properties (names get a `pg<id>_` prefix, string property IDs an offset). All released on `OnPlaygroundCleanup` (`/cleanup`, `/corecleanup`, disconnect).
- `/settimer` drives the script's single `@timer`; one player at a time, it stops after 5 calls.
- Global changes are announced with the player's name. `/coredefaults` restores the settings saved at startup; `/worldtime` goes through `Clock_SetTime` (server/clock owns the time).
- Inputs that raise runtime errors or crash are refused before the native is called: `clamp` with min > max, `strins` past the end, `floatsqroot`/`floatlog`/`floatpower` without a real result, `cvttimestamp` on 31 December of a leap year, `GetConsoleVarAsString` on names outside `/cvar`'s list.
- `/connectnpc` uses a fixed name (open.mp passes the name to a shell) and has a 30 s cooldown.
- `args.inc` (`argcount`, `argindex`, `argstr`, `argvalue`) has no command: every one of them crashes the server.

## Docs mismatches (open.mp 1.6.7.3218)

- `strcat` returns the number of characters appended, not the new length.
- `strcmp` returns only -1, 0 or 1 (not the character or length difference), and isn't 0 for an empty string.
- `strmid`/`strdel`: `end` is one past the last character (the docs' examples agree, the parameter tables don't).
- `uuencode` writes nothing and returns 0. `uudecode` works (bytes in memory order).
- `cvttimestamp` (include stock) never counts 29 February: dates after 28 February of a leap year are a day late, and 31 December of a leap year is an array index out of bounds.
- `getdate` counts 1 January as day 1.
- `setarg` doesn't check the argument number (it writes wherever that slot points); only negative addresses are refused.
- `clamp` with min > max is a runtime error.
- `KillTimer` returns true (false for a dead timer), not always 0. `SetTimer`/`SetTimerEx` return a timer for a public that doesn't exist.
- `GetWeaponName` returns the name's length, and "Invalid" (7) for unknown weapons, not true/false.
- `GetAnimationName` returns 1 with empty names for a bad index (docs: 0).
- `GetModeRestartTime` is declared `Float:` but returns whole seconds as an integer (12 comes back as `0x0000000C`).
- `GetConsoleVarAsString` returns the full length even when the buffer cuts it, and crashes the server for SA-MP names of non-string variables (`maxplayers`, `lanmode`). `GetConsoleVarAsInt` reads bools as 0/1 and `GetConsoleVarAsBool` reads non-zero ints as true (docs: 0).
- `SetGravity` takes values past ±50.
- Server rules need the network component: without it every rule native fails.
- `floatdiv` by zero is infinity, and `format` prints infinity as `0.000000`.

## Public API

- `Core_StartTimer(playerid, interval, repeating)`, `Core_KillTimer(playerid, timerid)`, `Core_KillTimers`, `Core_GetTimer(playerid, slot)`, `Core_CountTimers`, `Core_FindTimer`.
- `Core_SetScriptTimer(playerid, ms, singleshot)`, `Core_GetSetTimerOwner()`, `Core_GetSetTimerFires()`.
- `Core_AddRule`, `Core_SetRule`, `Core_RemoveRule(playerid, name)`, `Core_RemoveRules`, `Core_CountRules`, `Core_FindRule`.
- `Core_SetProperty`, `Core_GetProperty`, `Core_PropertyExists`, `Core_DeleteProperty(playerid, name)`, `Core_SetStringProperty`, `Core_GetStringProperty`, `Core_DeleteStringProperty(playerid, id)`, `Core_CountProperties`, `Core_DeleteProperties`.
- `Core_GetToggle(toggle)`, `Core_SetToggle(toggle, enable)`, `Core_FindToggle(name)`, `Core_GetToggleName`, `Core_GetToggleCount`, `Core_SetConsoleBool(name, value)`.
- `Core_FindCvar`, `Core_GetCvarName`, `Core_GetCvarType`, `Core_FormatCvar`, `Core_GetCvarCount`.
- `Core_SaveDefaults()`, `Core_RestoreDefaults()`, `Core_GetDefaultGravity`, `Core_GetDefaultWeather`, `Core_GetDefaultModeText`, `Core_GetModeRestartSeconds`, `Core_GetDefaultRestartSeconds`.
- `Core_IsValidName`, `Core_IsFinite`, `Core_FormatFloat`, `Core_IsSafeGameText`, `Core_IsLastDayOfLeapYear`, `Core_ConnectNPC`, `Core_GetConnectNPCCooldown`, `Core_ReleaseAll(playerid)`.
- `public Core_PublicValue` (for the pubvar natives), `public Core_Echo(playerid, value)` (returns value * 2, for CallLocal/RemoteFunction).

## Files

`api.inc`, `main.inc` (hooks), `commands_math.inc`, `commands_string.inc`, `commands_time.inc`, `commands_server.inc`, `commands_world.inc`, `help.inc`, `tests.inc` plus `tests_math.inc`, `tests_string.inc`, `tests_time.inc`, `tests_server.inc`.
