# Variables Module

All data about a player. The array is `static` in `api.inc`, so every read and write goes through a getter or setter.

## File Layout

- `enum.inc`: the `PLAYER_DATA` enum (saved account fields + session flags).
- `api.inc`: the data and every getter and setter.
- `main.inc`: resets data on connect, tracks spawned state, kills and deaths.

## Public API

| Value          | Get | Set | Notes |
|----------------|-----|-----|-------|
| Account ID     | `Player_GetAccountID` | `Player_SetAccountID` | Row `id` in `accounts` |
| Admin level    | `Player_GetAdminLevel` | `Player_SetAdminLevel` | `Player_IsAdmin(playerid, level)` also accepts RCON admins |
| Money          | `Player_GetMoney` | `Player_SetMoney`, `Player_GiveMoney` | Also updates the money on screen |
| Score          | `Player_GetScore` | `Player_SetScore`, `Player_GiveScore` | Also updates the scoreboard |
| Skin           | `Player_GetSkin` | `Player_SetSkin` | Also changes the skin if spawned |
| Kills / deaths | `Player_GetKills`, `Player_GetDeaths` | `Player_SetKills`, `Player_SetDeaths` | Counted automatically |
| Saved position | `Player_GetSavedPos`, `Player_HasSavedPos` | `Player_SetSavedPos` | x, y, z, angle |
| Saved interior | `Player_GetSavedInterior` | `Player_SetSavedInterior` | |
| Logged in      | `Player_IsLoggedIn` | `Player_SetLoggedIn` | |
| Spawned        | `Player_IsSpawned` | `Player_SetSpawned` | Set automatically |

`PlayerVariables_Reset(playerid)` clears everything (done on connect).

## Adding a stat

1. Add it to the enum in `enum.inc`.
2. Add a getter and setter in `api.inc`.
3. Add a column to the `accounts` table in `accounts/main.inc`. For an existing database, also run an `ALTER TABLE` yourself.
4. Load it in `Account_LoadData` and save it in `Account_Save` (`accounts/api.inc`).
