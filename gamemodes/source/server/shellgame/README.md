# Shell Game Module

Eight shell game tables in a circle in Los Santos (near Grove Street). Walk up to one, type `/shell`, watch the ball and pick a shell. Each win doubles the bet and the next round gets faster.

The game itself is [neufox's shell game include](https://github.com/itsneufox/neufox-s-shell-game) (`dependencies/shellgame.inc`, which needs the Streamer plugin). This module creates the tables, connects the game to account money and shows every event in a log on the right of the screen.

## Money

Bets and winnings use the player's account money (`Player_GetMoney` / `Player_GiveMoney`), so they're saved to MySQL like everything else.

If a player leaves while the shells are being revealed, the include still pays out the round, but only after the accounts module has saved them. Those payouts are added straight to the database (`UPDATE ... SET money = money + X`) so nothing is lost. This works because this module is loaded before the accounts module (server modules come first in `entry.inc`).

## File Layout

- `api.inc`: the table spots, money (`ShellMoney_`), the event log (`ShellLog_`).
- `main.inc`: the `OnShellGame...` publics, the hooks and the commands.
- `tests.inc`: checks the tables, every money rule and the log (run by CI).

The `OnShellGame...` callbacks are real publics, not hooks: the include only calls them if a public with that name exists, and it reads what they return.

## Commands

| Command | What it does |
|---------|--------------|
| `/table [0-7]`, `/table0` ... `/table7` | Go to a table |
| `/shell` | Start (or continue) a game at the table you're at |
| `/left`, `/centre` (`/center`), `/right` | Pick a shell |
| `/shellstop` | Stop playing (a running round is lost) |
| `/shellstatus` | Your game state, table, level and money |
| `/togglelog` | Show or hide the event log |

## Public API

- Tables: `ShellTable_GetCount()`, `ShellTable_Get(index)`, `ShellTable_GetSpot(index, &x, &y, &z, &angle)`, `ShellTable_FindNear(playerid)`, `ShellTable_MoveTo(playerid, index)`, `ShellTable_CreateAll()`.
- Money: `ShellMoney_CanPay(playerid, amount)`, `ShellMoney_Pay(playerid, amount)`, `ShellMoney_Credit(playerid, amount)`, `ShellMoney_IsLeaving(playerid)`.
- Log: `ShellLog_Add(text[])` (everyone), `ShellLog_AddForPlayer(playerid, text[])`, `ShellLog_GetLine(playerid, line, text[])`, `ShellLog_Toggle(playerid)`, `ShellLog_IsVisible(playerid)`.

Move or add tables in `ShellTable_Spots` in `api.inc`.
