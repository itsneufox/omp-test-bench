/*
    !        neufox's Base Script: Database API
    *        Created by itsneufox

    ?        Description:
             Connects to MySQL and runs queries.

             The usual MySQL plugin style splits every query into two places:
             the line that sends it and a separate callback that reads the
             result. With PawnPlus we can wait for the result on the same line
             instead, so the code reads top to bottom:

                 new query[128];
                 mysql_format(Database_GetHandle(), query, sizeof(query),
                     "SELECT `money` FROM `accounts` WHERE `id` = %d", account_id);

                 new Cache:result = Database_Query(query);   // waits here
                 if (result == MYSQL_INVALID_CACHE) return 0; // the query failed

                 new money;
                 if (cache_num_rows()) cache_get_value_name_int(0, "money", money);
                 cache_delete(result);                         // always free it

             While a query is running the server does NOT freeze. Only the
             function that called Database_Query pauses; everything else keeps
             going and the function resumes when MySQL answers.

             Because of that pause, the player you were working with may have
             left by the time the result comes back. Always re-check with
             IsPlayerConnected (or a session check, see accounts/api.inc).
*/
// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static MySQL:Database_Handle = MYSQL_INVALID_HANDLE;
static bool:Database_Online = false;

// Queries that were sent and haven't answered yet, oldest first. MySQL answers
// them in the order they were sent, which lets OnQueryError figure out which
// waiting function to wake up when one of them fails.
static List:Database_PendingTasks = INVALID_LIST;

forward Database_OnQueryFinished(Task:task);

// ==============================================================================================================================================================
// Connection
// ==============================================================================================================================================================
stock bool:Database_Connect()
{
    mysql_log(ERROR | WARNING);

    // Reads host, user, password and database from mysql.ini in the server folder.
    Database_Handle = mysql_connect_file("mysql.ini");

    if (Database_Handle == MYSQL_INVALID_HANDLE || mysql_errno(Database_Handle) != 0)
    {
        print(" ");
        print("  [DATABASE] Could not connect to MySQL.");
        print("  [DATABASE] Check that MySQL is running and that mysql.ini has the right details.");
        print("  [DATABASE] (No mysql.ini yet? Copy mysql.ini.example to mysql.ini and edit it.)");
        print(" ");

        if (Database_Handle != MYSQL_INVALID_HANDLE)
        {
            mysql_close(Database_Handle);
            Database_Handle = MYSQL_INVALID_HANDLE;
        }

        // Without a database nobody can log in: keep everyone out.
        Server_Lock("Database offline");
        return false;
    }

    Database_PendingTasks = list_new();
    Database_Online = true;
    print("  [DATABASE] Connected to MySQL.");
    return true;
}

stock bool:Database_IsConnected()
{
    return Database_Handle != MYSQL_INVALID_HANDLE && Database_Online;
}

stock Database_Close()
{
    Database_Online = false;
    if (Database_Handle != MYSQL_INVALID_HANDLE)
    {
        mysql_close(Database_Handle);
        Database_Handle = MYSQL_INVALID_HANDLE;
    }

    if (list_valid(Database_PendingTasks))
    {
        list_delete(Database_PendingTasks);
        Database_PendingTasks = INVALID_LIST;
    }
    return 1;
}

stock Database_MarkOffline()
{
    Database_Online = false;
    Server_Lock("Database offline");
    return 1;
}

// Needed by mysql_format, which escapes text safely for this connection.
stock MySQL:Database_GetHandle()
{
    return Database_Handle;
}

// ==============================================================================================================================================================
// Queries
// ==============================================================================================================================================================

// Sends a query and does not wait for it. Use it for INSERT/UPDATE/DELETE
// when you don't need anything back.
//
// Unlike Database_Query, this still sends while the database is marked
// offline. When MySQL drops, the server locks and kicks everyone, and their
// last saves go through here. The plugin reconnects on its own, so if MySQL
// is back those saves still land instead of being thrown away.
stock Database_Execute(const query[])
{
    if (Database_Handle == MYSQL_INVALID_HANDLE)
    {
        return 0;
    }
    return mysql_tquery(Database_Handle, query);
}

// Sends a query and waits for the result (see the example at the top).
// Returns MYSQL_INVALID_CACHE if the query failed. Otherwise the result is
// already active, so cache_* functions read from it straight away.
// You must call cache_delete(result) when you are done with it.
stock Cache:Database_Query(const query[])
{
    // Not connected: nothing would ever answer, so fail straight away
    // instead of waiting forever.
    if (!Database_IsConnected())
    {
        return MYSQL_INVALID_CACHE;
    }

    new Task:task = task_new();
    list_add(Database_PendingTasks, task);

    if (!mysql_tquery(Database_Handle, query, "Database_OnQueryFinished", "i", _:task))
    {
        // The plugin refused the query (an empty one, say).
        list_remove(Database_PendingTasks, list_size(Database_PendingTasks) - 1);
        task_delete(task);
        return MYSQL_INVALID_CACHE;
    }

    // Pause this function until Database_OnQueryFinished (or OnQueryError)
    // gives the task its result.
    task_wait(task);

    new Cache:result = Cache:task_get_result(task);
    if (task_valid(task))
    {
        task_delete(task);
    }

    if (result != MYSQL_INVALID_CACHE)
    {
        cache_set_active(result);
    }
    return result;
}

public Database_OnQueryFinished(Task:task)
{
    new const index = list_find(Database_PendingTasks, task);
    if (index != -1)
    {
        list_remove(Database_PendingTasks, index);
    }

    // The plugin throws the result away when this callback ends, so keep a copy
    // and hand it to whoever is waiting.
    task_set_result(task, _:cache_save());
    return 1;
}

// Called from OnQueryError (database/main.inc). A failed query never reaches
// Database_OnQueryFinished, so wake up the function that is waiting for it.
stock Database_FailOldestPendingQuery()
{
    if (!list_valid(Database_PendingTasks) || list_size(Database_PendingTasks) == 0)
    {
        return 0;
    }

    new Task:task = Task:list_get(Database_PendingTasks, 0);
    list_remove(Database_PendingTasks, 0);
    task_set_result(task, _:MYSQL_INVALID_CACHE);
    return 1;
}
