# Database Module

The MySQL connection, with queries you can wait for.

## File Layout

- `api.inc`: connection, `Database_Query`, `Database_Execute`.
- `main.inc`: connects on startup, logs failed queries.
- `close.inc`: closes the connection on shutdown. It's included **last** in `entry.inc`, so every module saves its data before the connection closes.

## Runtime Flow

1. `OnGameModeInit` connects using `mysql.ini` in the server folder. On failure the server is locked with `Database offline`.
2. Other modules create their tables in their own `OnGameModeInit` hook with `Database_Execute`. The database module is included before them, so it's already connected.
3. `Database_Query` sends a threaded query and pauses the calling function (only that function) until MySQL answers.
4. If a query fails, or the database isn't connected, the waiting function gets `MYSQL_INVALID_CACHE` instead of hanging.
5. On shutdown, `close.inc` closes the connection after everything else has saved. Queued queries finish first.

A failed setup query keeps startup locked. A heartbeat runs every 10 seconds;
connection-loss errors mark the database offline and lock the server, which
kicks everyone. Their last saves are still sent (`Database_Execute` keeps
going while offline, and the plugin reconnects by itself), so they don't lose
their progress. Fix the database and restart the server before allowing
players back in.

## Public API

- `Cache:Database_Query(query[])`: waits, then returns the result (already active) or `MYSQL_INVALID_CACHE`. **Call `cache_delete(result)` when done.**
- `Database_Execute(query[])`: fire and forget, for INSERT, UPDATE and DELETE. Still sends while the database is marked offline, so final saves aren't lost.
- `MySQL:Database_GetHandle()`: for `mysql_format`. Use `%e` for text from players; it escapes it safely.
- `bool:Database_IsConnected()`.

## Example

```pawn
new query[128];
mysql_format(Database_GetHandle(), query, sizeof(query), "SELECT `money` FROM `accounts` WHERE `name` = '%e'", name);

new Cache:result = Database_Query(query);
if (result == MYSQL_INVALID_CACHE) return 0;

new money;
if (cache_num_rows()) cache_get_value_name_int(0, "money", money);
cache_delete(result);
```
