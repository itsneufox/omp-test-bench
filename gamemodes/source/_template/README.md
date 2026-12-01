# Template Module

A small, complete module to copy when you make your own. It gives every player a **coins** balance, saved in its own MySQL table, with `/coins` and `/givecoins`.

It isn't included in `entry.inc`, so it does nothing until you copy it.

## Make it yours

1. Copy this folder to `source/server/coins/`.
2. In `main.inc`, change `#include "source/_template/api"` to `#include "source/server/coins/api"`.
3. In `entry.inc`, add `#include "source/server/coins/main"` under **Server systems**.
4. Compile and join. `/coins` works.
5. Rename `Coins_` and `coins` to whatever your feature is.

## What it shows

| Where | What you learn |
|-------|----------------|
| `static Coins_Amount[MAX_PLAYERS]` | Private data that only this module can touch |
| `Coins_Get` / `Coins_Set` / `Coins_Give` | Getters and setters for other modules to use |
| `hook OnGameModeInit` | Creating your table when the server starts |
| `hook OnPlayerConnect` | Resetting data for a new player |
| `hook OnPlayerLogin` | Loading data after login |
| `hook OnPlayerDisconnect` | Saving data when the player leaves |
| `Coins_Load` | `Database_Query`, waiting for MySQL, checking the player afterwards |
| `Coins_Save` | `Database_Execute`, saving without waiting |
| `CMD:coins`, `flags:givecoins` | A player command and an admin-only command |
