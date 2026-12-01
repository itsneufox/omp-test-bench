/*
    !        neufox's OMP Test Bench: Database Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every SQLite database native against its open.mp docs
             page, on a real file in scriptfiles/ (a temp folder per test
             run) and on in-memory databases. Everything opened is closed
             and the file is deleted. Simulated player 33 runs the commands.
*/

// The db_* names are deprecated spellings of the same natives: calling them by
// name is warning 234 (an error with -E). This calls them straight through SYSREQ.
#define DB_LEGACY0:%0() __emit(push.c 0, sysreq.c %0, stack 4)
#define DB_LEGACY1:%0(%1) __emit(push.s %1, push.c 4, sysreq.c %0, stack 8)
#define DB_LEGACY2:%0(%1,%2) __emit(push.s %2, push.s %1, push.c 8, sysreq.c %0, stack 12)
#define DB_LEGACY4:%0(%1,%2,%3,%4) __emit(push.s %4, push.s %3, push.s %2, push.s %1, push.c 16, sysreq.c %0, stack 20)

static stock DB:DbTest_LegacyOpen(const name[]) { return DB:DB_LEGACY1:db_open(name); }
static stock bool:DbTest_LegacyClose(DB:db) { return bool:DB_LEGACY1:db_close(db); }
static stock DBResult:DbTest_LegacyQuery(DB:db, const query[]) { return DBResult:DB_LEGACY2:db_query(db, query); }
static stock bool:DbTest_LegacyFree(DBResult:result) { return bool:DB_LEGACY1:db_free_result(result); }
static stock DbTest_LegacyNumRows(DBResult:result) { return DB_LEGACY1:db_num_rows(result); }
static stock bool:DbTest_LegacyNextRow(DBResult:result) { return bool:DB_LEGACY1:db_next_row(result); }
static stock DbTest_LegacyNumFields(DBResult:result) { return DB_LEGACY1:db_num_fields(result); }
static stock bool:DbTest_LegacyFieldName(DBResult:result, field, output[], size) { return bool:DB_LEGACY4:db_field_name(result, field, output, size); }
static stock bool:DbTest_LegacyGetField(DBResult:result, field, output[], size) { return bool:DB_LEGACY4:db_get_field(result, field, output, size); }
static stock DbTest_LegacyGetFieldInt(DBResult:result, field) { return DB_LEGACY2:db_get_field_int(result, field); }
static stock Float:DbTest_LegacyGetFieldFloat(DBResult:result, field) { return Float:DB_LEGACY2:db_get_field_float(result, field); }
static stock bool:DbTest_LegacyGetFieldAssoc(DBResult:result, const field[], output[], size) { return bool:DB_LEGACY4:db_get_field_assoc(result, field, output, size); }
static stock DbTest_LegacyGetFieldAssocInt(DBResult:result, const field[]) { return DB_LEGACY2:db_get_field_assoc_int(result, field); }
static stock Float:DbTest_LegacyGetFieldAssocFloat(DBResult:result, const field[]) { return Float:DB_LEGACY2:db_get_field_assoc_float(result, field); }
static stock DbTest_LegacyMemHandle(DB:db) { return DB_LEGACY1:db_get_mem_handle(db); }
static stock DbTest_LegacyResultMemHandle(DBResult:result) { return DB_LEGACY1:db_get_result_mem_handle(result); }
static stock DbTest_LegacyOpenFiles() { return DB_LEGACY0:db_debug_openfiles(); }
static stock DbTest_LegacyOpenResults() { return DB_LEGACY0:db_debug_openresults(); }

#define DB_TEST_FILE                "pgtest_database.db"
#define DB_TEST_LEGACY_FILE         "pgtest_legacy.db"

static stock DbTest_File()
{
    if (fexist(DB_TEST_FILE))
    {
        fremove(DB_TEST_FILE);
    }
    new const connections = DB_GetDatabaseConnectionCount(), results = DB_GetDatabaseResultSetCount();

    // docs: the index of the connection, starting at 1; the file is made in scriptfiles/.
    new const DB:db = DB_Open(DB_TEST_FILE);
    Test_Check(_:db >= 1, "database: DB_Open returns a handle from 1");
    Test_Check(fexist(DB_TEST_FILE) != 0, "database: DB_Open creates the file in scriptfiles/");
    Test_Check(DB_GetDatabaseConnectionCount() == connections + 1, "database: DB_GetDatabaseConnectionCount counts it");
    Test_Check(DB_GetMemHandle(db) != 0, "database: DB_GetMemHandle is non-zero for an open database");

    // docs: the result index (from 1) on success, 0 on failure.
    new DBResult:result = DB_ExecuteQuery(db, "CREATE TABLE t (id INTEGER PRIMARY KEY, name TEXT, amount INTEGER, price REAL)");
    Test_Check(_:result >= 1, "database: DB_ExecuteQuery returns a result for CREATE TABLE");
    Test_Check(DB_GetRowCount(result) == 0 && DB_GetFieldCount(result) == 0, "database: CREATE TABLE gives no rows or fields");
    Test_Check(DB_FreeResultSet(result), "database: DB_FreeResultSet is true for a result");
    Test_Check(!DB_FreeResultSet(result), "database: DB_FreeResultSet is false the second time");

    // It formats like format(); %q escapes text.
    result = DB_ExecuteQuery(db, "INSERT INTO t (name, amount, price) VALUES ('%q', %d, %f), ('b', -7, 0.25), ('c', %d, -1.5)", "O'Brien", 42, 3.5, cellmax);
    Test_Check(_:result >= 1, "database: DB_ExecuteQuery formats an INSERT");
    DB_FreeResultSet(result);
    Test_Check(DB_ExecuteQuery(db, "SELECT * FROM missing_table") == DBResult:0, "database: DB_ExecuteQuery is 0 for bad SQL");

    result = DB_ExecuteQuery(db, "SELECT id, name, amount, price FROM t ORDER BY id");
    Test_Check(DB_GetDatabaseResultSetCount() == results + 1, "database: DB_GetDatabaseResultSetCount counts the open result");
    Test_Check(DB_GetLegacyDBResult(result) != 0, "database: DB_GetLegacyDBResult is non-zero for a result");
    Test_Check(DB_GetRowCount(result) == 3, "database: DB_GetRowCount gives the rows");
    Test_Check(DB_GetFieldCount(result) == 4, "database: DB_GetFieldCount gives the fields");

    new text[32];
    Test_Check(DB_GetFieldName(result, 0, text) && !strcmp(text, "id"), "database: DB_GetFieldName field 0");
    Test_Check(DB_GetFieldName(result, 3, text) && !strcmp(text, "price"), "database: DB_GetFieldName last field");
    text = "unchanged";
    Test_Check(!DB_GetFieldName(result, 4, text) && !DB_GetFieldName(result, -1, text) && !strcmp(text, "unchanged"), "database: DB_GetFieldName is false out of range");

    // Row 1, by index and by name.
    Test_Check(DB_GetFieldString(result, 1, text) && !strcmp(text, "O'Brien"), "database: DB_GetFieldString gives the %q-escaped text back");
    Test_Check(DB_GetFieldInt(result) == 1 && DB_GetFieldInt(result, 2) == 42, "database: DB_GetFieldInt (field 0 by default)");
    Test_Check(DB_GetFieldFloat(result, 3) == 3.5, "database: DB_GetFieldFloat");
    Test_Check(DB_GetFieldString(result, 2, text) && !strcmp(text, "42"), "database: DB_GetFieldString of a number");
    Test_Check(DB_GetFieldStringByName(result, "name", text) && !strcmp(text, "O'Brien"), "database: DB_GetFieldStringByName");
    Test_Check(DB_GetFieldIntByName(result, "amount") == 42, "database: DB_GetFieldIntByName");
    Test_Check(DB_GetFieldFloatByName(result, "price") == 3.5, "database: DB_GetFieldFloatByName");
    text = "unchanged";
    Test_Check(!DB_GetFieldString(result, 4, text) && !DB_GetFieldString(result, -1, text) && !strcmp(text, "unchanged"), "database: DB_GetFieldString is false out of range");
    Test_Check(DB_GetFieldInt(result, 4) == 0 && DB_GetFieldFloat(result, -1) == 0.0, "database: DB_GetFieldInt/Float are 0 out of range");
    Test_Check(!DB_GetFieldStringByName(result, "nope", text) && DB_GetFieldIntByName(result, "nope") == 0 && DB_GetFieldFloatByName(result, "nope") == 0.0, "database: ...ByName with an unknown column gives false/0/0.0");

    // docs: DB_SelectNextRow is true while the last row isn't reached yet.
    Test_Check(DB_SelectNextRow(result) && DB_GetFieldInt(result, 2) == -7 && DB_GetFieldFloat(result, 3) == 0.25, "database: DB_SelectNextRow moves to row 2");
    Test_Check(DB_SelectNextRow(result) && DB_GetFieldInt(result, 2) == cellmax && DB_GetFieldFloatByName(result, "price") == -1.5, "database: ... and row 3");
    Test_Check(!DB_SelectNextRow(result), "database: DB_SelectNextRow is false after the last row");
    Test_Check(DB_FreeResultSet(result), "database: the SELECT result is freed");
    Test_Check(DB_GetDatabaseResultSetCount() == results, "database: DB_GetDatabaseResultSetCount is back where it was");

    // Empty result.
    result = DB_ExecuteQuery(db, "SELECT id FROM t WHERE id = -1");
    Test_Check(_:result >= 1 && DB_GetRowCount(result) == 0 && !DB_SelectNextRow(result), "database: an empty SELECT has 0 rows and no next row");
    DB_FreeResultSet(result);

    // docs: DB_Close is true, then the handle is invalid.
    Test_Check(DB_Close(db), "database: DB_Close is true");
    Test_Check(!DB_Close(db), "database: DB_Close is false the second time");
    Test_Check(DB_ExecuteQuery(db, "SELECT 1") == DBResult:0 && DB_GetMemHandle(db) == 0, "database: a closed handle can't be used");
    Test_Check(DB_GetDatabaseConnectionCount() == connections, "database: DB_GetDatabaseConnectionCount is back where it was");

    // The file stays after closing; open it again read-only and the rows are there.
    new const DB:readonly = DB_Open(DB_TEST_FILE, SQLITE_OPEN_READONLY);
    Test_Check(_:readonly >= 1, "database: DB_Open SQLITE_OPEN_READONLY opens the existing file");
    result = DB_ExecuteQuery(readonly, "SELECT COUNT(*) FROM t");
    Test_Check(DB_GetFieldInt(result) == 3, "database: the rows were saved to the file");
    DB_FreeResultSet(result);
    Test_Check(DB_ExecuteQuery(readonly, "INSERT INTO t (name) VALUES ('x')") == DBResult:0, "database: a read-only database refuses an INSERT");
    DB_Close(readonly);
    Test_Check(fremove(DB_TEST_FILE) && !fexist(DB_TEST_FILE), "database: the test file is deleted");

    // A read-only open of a file that isn't there fails and makes no file.
    Test_Check(DB_Open("pgtest_missing.db", SQLITE_OPEN_READONLY) == DB:0 && !fexist("pgtest_missing.db"), "database: DB_Open fails (0) for a missing read-only file");
    return 1;
}

static stock DbTest_Memory()
{
    // SQLITE_OPEN_MEMORY: nothing is written to scriptfiles/.
    new const DB:first = DB_Open("pgtest_memory", SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_MEMORY);
    new const DB:second = DB_Open(":memory:");
    Test_Check(_:first >= 1 && _:second >= 1 && first != second, "database: in-memory databases open");
    // Only the named one is checked: fexist() is true for any name with ':' in it.
    Test_Check(!fexist("pgtest_memory"), "database: an in-memory database makes no file");
    new DBResult:result = DB_ExecuteQuery(first, "CREATE TABLE m (v INTEGER)");
    DB_FreeResultSet(result);
    result = DB_ExecuteQuery(second, "SELECT name FROM sqlite_master WHERE name = 'm'");
    Test_Check(DB_GetRowCount(result) == 0, "database: two in-memory databases are separate");
    DB_FreeResultSet(result);
    Test_Check(DB_Close(first) && DB_Close(second), "database: in-memory databases close");
    return 1;
}

static stock DbTest_Invalid()
{
    // The docs warn that invalid handles other than 0 crash SA-MP; open.mp checks them.
    new const DB:bad_dbs[] = { DB:0, DB:-1, DB:9999, DB:cellmax };
    for (new i; i < sizeof(bad_dbs); i++)
    {
        Test_Check(!DB_Close(bad_dbs[i]), "database: DB_Close is false for a bad handle");
        Test_Check(DB_ExecuteQuery(bad_dbs[i], "SELECT 1") == DBResult:0, "database: DB_ExecuteQuery is 0 for a bad handle");
        Test_Check(DB_GetMemHandle(bad_dbs[i]) == 0, "database: DB_GetMemHandle is 0 for a bad handle");
    }
    new const DBResult:bad_results[] = { DBResult:0, DBResult:-1, DBResult:9999, DBResult:cellmin };
    new text[16];
    for (new i; i < sizeof(bad_results); i++)
    {
        new const DBResult:bad = bad_results[i];
        text = "unchanged";
        Test_Check(!DB_FreeResultSet(bad), "database: DB_FreeResultSet is false for a bad result");
        Test_Check(DB_GetRowCount(bad) == 0 && DB_GetFieldCount(bad) == 0, "database: row and field counts are 0 for a bad result");
        Test_Check(!DB_SelectNextRow(bad), "database: DB_SelectNextRow is false for a bad result");
        Test_Check(!DB_GetFieldName(bad, 0, text) && !DB_GetFieldString(bad, 0, text) && !DB_GetFieldStringByName(bad, "x", text) && !strcmp(text, "unchanged"), "database: field strings are false for a bad result");
        Test_Check(DB_GetFieldInt(bad) == 0 && DB_GetFieldFloat(bad) == 0.0 && DB_GetFieldIntByName(bad, "x") == 0 && DB_GetFieldFloatByName(bad, "x") == 0.0, "database: field numbers are 0 for a bad result");
        Test_Check(DB_GetLegacyDBResult(bad) == 0, "database: DB_GetLegacyDBResult is 0 for a bad result");
    }
    return 1;
}

// The deprecated db_* spellings (SA-MP's names) on a file of their own.
static stock DbTest_Legacy()
{
    if (fexist(DB_TEST_LEGACY_FILE))
    {
        fremove(DB_TEST_LEGACY_FILE);
    }
    new const files = DbTest_LegacyOpenFiles();
    Test_Check(files == DB_GetDatabaseConnectionCount(), "database: db_debug_openfiles is DB_GetDatabaseConnectionCount");
    new const DB:db = DbTest_LegacyOpen(DB_TEST_LEGACY_FILE);
    Test_Check(_:db >= 1 && fexist(DB_TEST_LEGACY_FILE), "database: db_open opens a file database");
    Test_Check(DbTest_LegacyOpenFiles() == files + 1, "database: db_debug_openfiles counts it");
    Test_Check(DbTest_LegacyMemHandle(db) == DB_GetMemHandle(db) && DbTest_LegacyMemHandle(db) != 0, "database: db_get_mem_handle");

    new DBResult:result = DbTest_LegacyQuery(db, "CREATE TABLE l (a TEXT, b INTEGER, c REAL)");
    Test_Check(_:result >= 1 && DbTest_LegacyFree(result), "database: db_query and db_free_result");
    Test_Check(!DbTest_LegacyFree(result), "database: db_free_result is false the second time");
    result = DbTest_LegacyQuery(db, "INSERT INTO l VALUES ('one', 1, 1.5), ('two', 2, 2.5)");
    DbTest_LegacyFree(result);

    new const results = DbTest_LegacyOpenResults();
    result = DbTest_LegacyQuery(db, "SELECT a, b, c FROM l ORDER BY b");
    Test_Check(DbTest_LegacyOpenResults() == results + 1 && DbTest_LegacyOpenResults() == DB_GetDatabaseResultSetCount(), "database: db_debug_openresults counts results");
    Test_Check(DbTest_LegacyResultMemHandle(result) == DB_GetLegacyDBResult(result) && DbTest_LegacyResultMemHandle(result) != 0, "database: db_get_result_mem_handle");
    Test_Check(DbTest_LegacyNumRows(result) == 2 && DbTest_LegacyNumFields(result) == 3, "database: db_num_rows and db_num_fields");
    new text[16];
    Test_Check(DbTest_LegacyFieldName(result, 2, text, sizeof(text)) && !strcmp(text, "c"), "database: db_field_name");
    Test_Check(DbTest_LegacyGetField(result, 0, text, sizeof(text)) && !strcmp(text, "one"), "database: db_get_field");
    Test_Check(DbTest_LegacyGetFieldInt(result, 1) == 1 && DbTest_LegacyGetFieldFloat(result, 2) == 1.5, "database: db_get_field_int and db_get_field_float");
    Test_Check(DbTest_LegacyNextRow(result), "database: db_next_row moves to row 2");
    Test_Check(DbTest_LegacyGetFieldAssoc(result, "a", text, sizeof(text)) && !strcmp(text, "two"), "database: db_get_field_assoc");
    Test_Check(DbTest_LegacyGetFieldAssocInt(result, "b") == 2 && DbTest_LegacyGetFieldAssocFloat(result, "c") == 2.5, "database: db_get_field_assoc_int and _float");
    Test_Check(!DbTest_LegacyNextRow(result), "database: db_next_row is false after the last row");
    DbTest_LegacyFree(result);

    Test_Check(DbTest_LegacyClose(db) && !DbTest_LegacyClose(db), "database: db_close is true, then false");
    Test_Check(DbTest_LegacyOpenFiles() == files, "database: db_debug_openfiles is back where it was");
    Test_Check(fremove(DB_TEST_LEGACY_FILE), "database: the legacy test file is deleted");
    return 1;
}

static stock DbTest_Api(const player)
{
    Test_Check(Db_GetHandle(player) == DB:0 && Db_CountRows(player) == -1, "database: a player starts without a database");
    Test_Check(Db_Insert(player, "x", 1, 1.0) == 0 && !Db_Delete(player, 1) && !Db_CloseFor(player), "database: nothing works before opening");
    new const connections = DB_GetDatabaseConnectionCount();
    new const DB:db = Db_OpenFor(player);
    Test_Check(_:db >= 1 && Db_GetHandle(player) == db && Db_OpenFor(player) == db, "database: Db_OpenFor opens one database per player");
    Test_Check(DB_GetDatabaseConnectionCount() == connections + 1 && !fexist("playground_33"), "database: it's in memory, no file");
    Test_Check(Db_CountRows(player) == 0, "database: the items table starts empty");

    new const first = Db_Insert(player, "it's", 5, 2.5);
    Test_Check(first == 1 && Db_CountRows(player) == 1, "database: Db_Insert returns the row id");
    new const DBResult:result = DB_ExecuteQuery(db, "SELECT name, amount, price FROM items WHERE id = %d", first);
    new name[16];
    DB_GetFieldStringByName(result, "name", name);
    Test_Check(!strcmp(name, "it's") && DB_GetFieldIntByName(result, "amount") == 5 && DB_GetFieldFloatByName(result, "price") == 2.5, "database: Db_Insert stores the values (quotes escaped)");
    DB_FreeResultSet(result);
    Test_Check(Db_Insert(player, "", 1, 1.0) == 0 && Db_Insert(player, "1234567890123456789012345", 1, 1.0) == 0, "database: Db_Insert refuses empty and long names");
    for (new i = 1; i < DB_PG_MAX_ROWS; i++)
    {
        Db_Insert(player, "fill", i, 0.0);
    }
    Test_Check(Db_CountRows(player) == DB_PG_MAX_ROWS && Db_Insert(player, "one more", 1, 1.0) == 0, "database: no more than DB_PG_MAX_ROWS rows");
    Test_Check(Db_Delete(player, first) && !Db_Delete(player, first), "database: Db_Delete deletes a row once");

    // Bad player IDs.
    new const bad_players[] = { -1, MAX_PLAYERS, cellmin };
    for (new i; i < sizeof(bad_players); i++)
    {
        Test_Check(Db_OpenFor(bad_players[i]) == DB:0 && Db_GetHandle(bad_players[i]) == DB:0 && !Db_CloseFor(bad_players[i]), "database: bad player IDs get no database");
    }

    pawn_call_public("OnPlaygroundCleanup", "d", player);
    Test_Check(Db_GetHandle(player) == DB:0 && !DB_Close(db) && DB_GetDatabaseConnectionCount() == connections, "database: OnPlaygroundCleanup closes the database");
    return 1;
}

static stock DbTest_Commands(const player)
{
    Test_Command("dbinsert", "a 1 1.0", player);
    Test_Check(Db_GetHandle(player) == DB:0, "database: /dbinsert doesn't open a database");
    Test_Command("dbopen", "", player);
    new const DB:db = Db_GetHandle(player);
    Test_Check(_:db >= 1, "database: /dbopen opens it");
    Test_Command("dbinsert", "apple 3 0.5", player);
    Test_Command("dbinsert", "%s');DROP--  1 2", player);
    Test_Check(Db_CountRows(player) == 2, "database: /dbinsert adds rows (quotes can't break out)");
    Test_Command("dbinsert", "pear x 1.0", player);
    Test_Check(Db_CountRows(player) == 2, "database: /dbinsert refuses a bad amount");
    new const results = DB_GetDatabaseResultSetCount();
    Test_Command("dbselect", "*", player);
    Test_Command("dbselect", "apple", player);
    Test_Command("dbget", "1", player);
    Test_Command("dbget", "99", player);
    Test_Check(DB_GetDatabaseResultSetCount() == results, "database: /dbselect and /dbget free their results");
    Test_Command("dbdelete", "1", player);
    Test_Check(Db_CountRows(player) == 1, "database: /dbdelete deletes a row");
    Test_Command("dbclose", "", player);
    Test_Check(Db_GetHandle(player) == DB:0 && !DB_Close(db), "database: /dbclose closes it");
    return 1;
}

static const Db_TestCommands[][] =
{
    "dbhelp", "dbopen", "dbclose", "dbinsert", "dbselect", "dbget", "dbdelete", "dbinfo"
};

#include <pp_hooks>
hook OnTestBench()
{
    new const player = Test_FreePlayerId(13);
    Test_ResetPlayer(player);

    DbTest_File();
    DbTest_Memory();
    DbTest_Invalid();
    DbTest_Legacy();
    DbTest_Api(player);
    DbTest_Commands(player);

    new const connections = DB_GetDatabaseConnectionCount(), results = DB_GetDatabaseResultSetCount();
    Test_Command("dbopen", "", 0);
    for (new i; i < sizeof(Db_TestCommands); i++)
    {
        Test_CheckCommand(Db_TestCommands[i], ADMIN_LEVEL_NONE);
        Test_FuzzCommand(Db_TestCommands[i]);
    }
    // The fuzzing ran as player 0 with an open database.
    Db_ReleaseAll(0);
    Test_Check(DB_GetDatabaseConnectionCount() == connections && DB_GetDatabaseResultSetCount() == results, "database: fuzzing left no connection or result open");

    Test_ResetPlayer(player);
    Test_Connected[player] = false;
    return 0;
}
