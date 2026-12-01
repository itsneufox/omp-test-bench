# Operation Module

Keeps players out while the server isn't ready.

## File Layout

- `api.inc`: lock state, startup check timer, `OnServerReady`.
- `main.inc`: starts the lock in `OnGameModeInit`.

## Runtime Flow

1. On startup it remembers the real password and hostname from `config.json`, then locks: the password becomes random and the hostname shows `[Starting]`.
2. Every 500 ms it checks whether the database is connected and has finished its setup queries.
3. When it has, it unlocks (restoring the real password and name) and calls `OnServerReady`.
4. If something calls `Server_Lock(reason)` (the database module does when MySQL is unreachable), the server stays locked with that reason in the name, and online players are told why and kicked.
5. If startup takes longer than 30 seconds, it locks with `Startup timeout`.

## Public API

- `Server_Lock(reason[], bool:kick_players = true)`: lock because something is broken. Pass `false` to let online players stay.
- `Server_Unlock()`: let players join again; returns 0 if startup is incomplete or the database is offline.
- `Server_IsLocked()`, `Server_IsReady()`.
- `hook OnServerReady()`: runs once, when players are first allowed in.
