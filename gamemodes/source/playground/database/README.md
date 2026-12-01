# Database Playground

Every open.mp SQLite native (`omp_database.inc`) as a command, and tests that check each one against its docs page. `/dbhelp` lists the commands. This is SQLite only; the gamemode's MySQL connection (`server/database`) isn't touched.

## Rules

- Each player gets one in-memory database (`SQLITE_OPEN_MEMORY`): nothing is written to `scriptfiles/`, and it's gone on `/dbclose`, `/cleanup` or leaving.
- It has one table, `items (id INTEGER PRIMARY KEY, name TEXT, amount INTEGER, price REAL)`, at most 50 rows.
- Players can't send their own SQL: `ATTACH` would write files anywhere on the host and a recursive query would hang the server. Text goes through `%q`.

## Commands

All commands are level 0 (everyone).

| Command | Natives |
|---------|---------|
| `/dbhelp` | |
| `/dbopen` | `DB_Open`, `DB_ExecuteQuery`, `DB_FreeResultSet`, `DB_GetDatabaseConnectionCount` |
| `/dbinsert [name] [amount] [price]` | `DB_ExecuteQuery` (formatted, `%q`) |
| `/dbselect [name or *]` | `DB_GetRowCount`, `DB_GetFieldCount`, `DB_GetFieldName`, `DB_GetFieldString/Int/Float`, `DB_SelectNextRow`, `DB_GetLegacyDBResult` |
| `/dbget [id]` | `DB_GetFieldStringByName`, `DB_GetFieldIntByName`, `DB_GetFieldFloatByName` |
| `/dbdelete [id]` | `DB_ExecuteQuery` |
| `/dbinfo` | `DB_GetMemHandle`, `DB_GetDatabaseConnectionCount`, `DB_GetDatabaseResultSetCount` |
| `/dbclose` | `DB_Close` |

The `db_*` names (`db_open`, `db_query`, `db_get_field_assoc`, ...) are deprecated `= DB_...` aliases of the same natives. Calling them by name is warning 234 (an error with `-E`), so `tests.inc` calls them through `__emit(sysreq.c ...)` on a file of their own.

## Public API

- `Db_OpenFor(playerid)` (opens or returns the player's database), `Db_GetHandle(playerid)`, `Db_CloseFor(playerid)`, `Db_ReleaseAll(playerid)`.
- `Db_Insert(playerid, name[], amount, Float:price)` returns the row id or 0, `Db_Delete(playerid, id)`, `Db_CountRows(playerid)` (-1 without a database).

## Docs vs open.mp 1.6.7

- The docs warn that invalid handles other than 0 crash the server (SA-MP). open.mp checks them: every function returns false/0/0.0 for closed, freed and made-up handles.
- `DB_Open` returns 0 when it can't open (for example `SQLITE_OPEN_READONLY` on a missing file); the docs only give the success value.
- No docs pages named `DB_Open` / `DB_Close` (they're `DB_Open_Modern` / `DB_Close_Modern`).
