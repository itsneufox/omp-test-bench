/*
    !        neufox's OMP Test Bench: Database Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp SQLite database native as something you can try in game.
             /dbhelp lists the commands. Each player gets their own in-memory
             database (see api.inc).
*/
// ==============================================================================================================================================================
#include "source/playground/database/api"

#include <pp_hooks>

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlaygroundCleanup(playerid)
{
    Db_ReleaseAll(playerid);
    return 0;
}

hook OnGameModeExit()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        Db_ReleaseAll(playerid);
    }
    return 0;
}

// ==============================================================================================================================================================
// Commands
// ==============================================================================================================================================================

// The player's database, or DB:0 after telling them to open one.
static stock DB:Db_Require(const playerid)
{
    new const DB:db = Db_GetHandle(playerid);
    if (!db)
    {
        SendErrorMessage(playerid, "Open your database first: /dbopen");
    }
    return db;
}

CMD:dbhelp(playerid, params[])
{
    ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, "Database help (your own in-memory SQLite database)",
        "/dbopen\tOpen it, with an items table (DB_Open, DB_ExecuteQuery)\n\
/dbinsert [name] [amount] [price]\tAdd a row (DB_ExecuteQuery, DB_FreeResultSet)\n\
/dbselect [name or *]\tShow rows (DB_GetRowCount, DB_GetFieldCount/Name, DB_SelectNextRow, DB_GetField...)\n\
/dbget [id]\tOne row by column name (DB_GetFieldStringByName/IntByName/FloatByName)\n\
/dbdelete [id]\tDelete a row\n\
/dbinfo\tHandles and counts (DB_GetMemHandle, DB_GetLegacyDBResult, DB_GetDatabase...Count)\n\
/dbclose\tClose it, and everything in it is gone (DB_Close; /cleanup does too)",
        "Close"
    );
    return 1;
}

CMD:dbopen(playerid, params[])
{
    if (Db_GetHandle(playerid))
    {
        return SendErrorMessage(playerid, "Your database is already open (handle %d). /dbclose first.", _:Db_GetHandle(playerid));
    }
    new const DB:db = Db_OpenFor(playerid);
    if (!db)
    {
        return SendErrorMessage(playerid, "DB_Open failed.");
    }
    SendSuccessMessage(playerid, "Database open: handle %d, %d connections open on the server. /dbinsert [name] [amount] [price]", _:db, DB_GetDatabaseConnectionCount());
    return 1;
}

CMD:dbclose(playerid, params[])
{
    new const DB:db = Db_Require(playerid);
    if (!db)
    {
        return 1;
    }
    new const bool:closed = Db_CloseFor(playerid);
    SendSuccessMessage(playerid, "DB_Close(%d) returned %d. Your rows are gone.", _:db, closed);
    return 1;
}

CMD:dbinsert(playerid, params[])
{
    new name[32], amount, Float:price;
    if (sscanf(params, "s[32]if", name, amount, price) || strlen(name) > DB_PG_MAX_NAME)
    {
        return SendUsageMessage(playerid, "/dbinsert [name, up to %d characters] [amount] [price]", DB_PG_MAX_NAME);
    }
    if (!Db_Require(playerid))
    {
        return 1;
    }
    if (Db_CountRows(playerid) >= DB_PG_MAX_ROWS)
    {
        return SendErrorMessage(playerid, "Your table is full (%d rows). /dbdelete some.", DB_PG_MAX_ROWS);
    }
    new const id = Db_Insert(playerid, name, amount, price);
    if (!id)
    {
        return SendErrorMessage(playerid, "The insert failed.");
    }
    SendSuccessMessage(playerid, "Row %d added. /dbselect *", id);
    return 1;
}

CMD:dbselect(playerid, params[])
{
    new filter[32];
    if (sscanf(params, "s[32]", filter))
    {
        return SendUsageMessage(playerid, "/dbselect [name, or * for every row]");
    }
    new const DB:db = Db_Require(playerid);
    if (!db)
    {
        return 1;
    }
    new DBResult:result;
    if (!strcmp(filter, "*"))
    {
        result = DB_ExecuteQuery(db, "SELECT id, name, amount, price FROM items ORDER BY id");
    }
    else
    {
        result = DB_ExecuteQuery(db, "SELECT id, name, amount, price FROM items WHERE name = '%q' ORDER BY id", filter);
    }
    if (!result)
    {
        return SendErrorMessage(playerid, "The query failed.");
    }

    new const rows = DB_GetRowCount(result), fields = DB_GetFieldCount(result);
    new list[2048], field_name[32], value[64];
    for (new field; field < fields; field++)
    {
        DB_GetFieldName(result, field, field_name);
        format(list, sizeof(list), "%s%s%s", list, field ? ("\t") : (""), field_name);
    }
    if (rows > 0)
    {
        do
        {
            // The text column by index, the numbers with their own functions.
            DB_GetFieldString(result, 1, value);
            format(list, sizeof(list), "%s\n%d\t%s\t%d\t%.2f", list, DB_GetFieldInt(result, 0), value, DB_GetFieldInt(result, 2), DB_GetFieldFloat(result, 3));
        }
        while (DB_SelectNextRow(result));
    }
    SendInfoMessage(playerid, "Result %d: %d rows, %d fields (memory handle %d).", _:result, rows, fields, DB_GetLegacyDBResult(result));
    DB_FreeResultSet(result);
    if (rows > 0)
    {
        ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST_HEADERS, "Your items", list, "Close");
    }
    return 1;
}

CMD:dbget(playerid, params[])
{
    new id;
    if (sscanf(params, "i", id))
    {
        return SendUsageMessage(playerid, "/dbget [id]");
    }
    new const DB:db = Db_Require(playerid);
    if (!db)
    {
        return 1;
    }
    new const DBResult:result = DB_ExecuteQuery(db, "SELECT name, amount, price FROM items WHERE id = %d", id);
    if (!result)
    {
        return SendErrorMessage(playerid, "The query failed.");
    }
    if (DB_GetRowCount(result) == 0)
    {
        DB_FreeResultSet(result);
        return SendErrorMessage(playerid, "There's no row %d.", id);
    }
    new name[32];
    DB_GetFieldStringByName(result, "name", name);
    SendInfoMessage(playerid, "Row %d: name \"%s\", amount %d, price %.2f", id, name, DB_GetFieldIntByName(result, "amount"), DB_GetFieldFloatByName(result, "price"));
    DB_FreeResultSet(result);
    return 1;
}

CMD:dbdelete(playerid, params[])
{
    new id;
    if (sscanf(params, "i", id))
    {
        return SendUsageMessage(playerid, "/dbdelete [id]");
    }
    if (!Db_Require(playerid))
    {
        return 1;
    }
    if (!Db_Delete(playerid, id))
    {
        return SendErrorMessage(playerid, "There's no row %d.", id);
    }
    SendSuccessMessage(playerid, "Row %d deleted.", id);
    return 1;
}

CMD:dbinfo(playerid, params[])
{
    new const DB:db = Db_GetHandle(playerid);
    SendInfoMessage(playerid, "Server: %d SQLite connections and %d result sets open.", DB_GetDatabaseConnectionCount(), DB_GetDatabaseResultSetCount());
    if (!db)
    {
        return SendInfoMessage(playerid, "Your database isn't open (/dbopen).");
    }
    SendInfoMessage(playerid, "Yours: handle %d, memory handle %d, %d rows.", _:db, DB_GetMemHandle(db), Db_CountRows(playerid));
    return 1;
}
