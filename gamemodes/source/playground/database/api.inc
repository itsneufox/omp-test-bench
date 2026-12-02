/*
    !        neufox's OMP Test Bench: Database Playground API
    *        Created by itsneufox

    ?        Description:
             Each player can open one SQLite database of their own. It's an
             in-memory database (SQLITE_OPEN_MEMORY), so nothing is written
             to scriptfiles/ and it's gone when it's closed, when the player
             leaves or on /cleanup. It has one table:

                 items (id INTEGER PRIMARY KEY, name TEXT, amount INTEGER, price REAL)

             Players can't send their own SQL (ATTACH would let them write
             files anywhere, and a recursive query would hang the server),
             only the fixed queries below. The gamemode's MySQL connection
             (server/database) has nothing to do with this.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================
#define DB_PG_MAX_ROWS              (50)
#define DB_PG_MAX_NAME              (24)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static DB:Db_Handle[MAX_PLAYERS];

stock DB:Db_GetHandle(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return DB:0;
    }
    return Db_Handle[playerid];
}

// Opens the player's database (or returns the one already open). DB:0 if it failed.
stock DB:Db_OpenFor(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return DB:0;
    }
    if (Db_Handle[playerid])
    {
        return Db_Handle[playerid];
    }
    new name[32];
    format(name, sizeof(name), "playground_%d", playerid);
    new const DB:db = DB_Open(name, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_MEMORY);
    if (!db)
    {
        return DB:0;
    }
    new const DBResult:result = DB_ExecuteQuery(db, "CREATE TABLE IF NOT EXISTS items (id INTEGER PRIMARY KEY, name TEXT NOT NULL, amount INTEGER NOT NULL, price REAL NOT NULL)");
    if (!result)
    {
        DB_Close(db);
        return DB:0;
    }
    DB_FreeResultSet(result);
    Db_Handle[playerid] = db;
    return db;
}

stock bool:Db_CloseFor(const playerid)
{
    new const DB:db = Db_GetHandle(playerid);
    if (!db)
    {
        return false;
    }
    Db_Handle[playerid] = DB:0;
    return DB_Close(db);
}

// Rows in the player's table, or -1 without a database.
stock Db_CountRows(const playerid)
{
    new const DB:db = Db_GetHandle(playerid);
    if (!db)
    {
        return -1;
    }
    new count = -1;
    new const DBResult:result = DB_ExecuteQuery(db, "SELECT COUNT(*) FROM items");
    if (result)
    {
        count = DB_GetFieldInt(result, 0);
        DB_FreeResultSet(result);
    }
    return count;
}

// Adds a row. Returns its id, or 0 (no database, full, bad name, failed).
stock Db_Insert(const playerid, const name[], const amount, const Float:price)
{
    new const DB:db = Db_GetHandle(playerid);
    new const length = strlen(name);
    if (!db || !(1 <= length <= DB_PG_MAX_NAME) || Db_CountRows(playerid) >= DB_PG_MAX_ROWS)
    {
        return 0;
    }
    // %q escapes the text for SQLite.
    new DBResult:result = DB_ExecuteQuery(db, "INSERT INTO items (name, amount, price) VALUES ('%q', %d, %f)", name, amount, price);
    if (!result)
    {
        return 0;
    }
    DB_FreeResultSet(result);
    new id;
    result = DB_ExecuteQuery(db, "SELECT last_insert_rowid()");
    if (result)
    {
        id = DB_GetFieldInt(result);
        DB_FreeResultSet(result);
    }
    return id;
}

// Deletes the row with this id. Returns false if there was none.
stock bool:Db_Delete(const playerid, const id)
{
    new const DB:db = Db_GetHandle(playerid);
    if (!db)
    {
        return false;
    }
    new const before = Db_CountRows(playerid);
    new const DBResult:result = DB_ExecuteQuery(db, "DELETE FROM items WHERE id = %d", id);
    if (!result)
    {
        return false;
    }
    DB_FreeResultSet(result);
    return Db_CountRows(playerid) < before;
}

stock Db_ReleaseAll(const playerid)
{
    return _:Db_CloseFor(playerid);
}
