// In-memory SQL transport and result caches. This is a fault injector, not a SQL
// engine: it verifies production control flow, not MySQL compatibility.
#define TEST_DB_SLOTS (512)
forward MySQL:Database_GetHandle();
new bool:TestDb_ConnectFails = true;
new bool:TestDb_RejectNext;
new TestDb_NextError, TestDb_NextValue, TestDb_NextAffected = 1;
new bool:TestDb_DisconnectNext;
new TestDb_Unprocessed, TestDb_SavedCaches, TestDb_Active = -1;
new TestDb_Error[TEST_DB_SLOTS], TestDb_Value[TEST_DB_SLOTS], TestDb_Affected[TEST_DB_SLOTS];
new TestDb_Task[TEST_DB_SLOTS], TestDb_Callback[TEST_DB_SLOTS][48];
new bool:TestDb_Busy[TEST_DB_SLOTS], bool:TestDb_Cache[TEST_DB_SLOTS], bool:TestDb_Disconnect[TEST_DB_SLOTS];
new TestDb_Password[BCRYPT_HASH_LENGTH], TestDb_Promotions, TestDb_PasswordWrites;
new TestDb_Queries, TestDb_FormatTruncations;
new TestDb_LastQuery[1024];
new TestDb_RowCount = 1;

stock MySQL:TestDb_Connect(const filename[])
{
    #pragma unused filename
    if (TestDb_ConnectFails) return MYSQL_INVALID_HANDLE;
    return MySQL:1;
}
stock TestDb_Errno(MySQL:handle)
{
    #pragma unused handle
    return 0;
}
stock TestDb_Close(MySQL:handle)
{
    #pragma unused handle
    return 1;
}
stock TestDb_UnprocessedQueries(MySQL:handle)
{
    #pragma unused handle
    return TestDb_Unprocessed;
}

stock TestDb_Format(MySQL:handle, output[], size, const pattern[], {Float,_}:...)
{
    #pragma unused handle
    new arg = 4, used, piece[128];
    output[0] = EOS;
    for (new i; pattern[i]; i++)
    {
        if (pattern[i] != '%')
        {
            if (used + 1 < size) output[used++] = pattern[i];
            else TestDb_FormatTruncations++;
            continue;
        }
        i++;
        piece[0] = EOS;
        switch (pattern[i])
        {
            case 'd': format(piece, sizeof(piece), "%d", getarg(arg++));
            case 'f': format(piece, sizeof(piece), "%f", Float:getarg(arg++));
            case 'e':
            {
                new p;
                for (new j, c; (c = getarg(arg, j)) != 0; j++)
                {
                    if (c == '\'' || c == '\\' || c == '"') piece[p++] = '\\';
                    if (p + 2 >= sizeof(piece)) break;
                    piece[p++] = c;
                }
                piece[p] = EOS;
                arg++;
            }
        }
        for (new j; piece[j]; j++)
        {
            if (used + 1 < size) output[used++] = piece[j];
            else TestDb_FormatTruncations++;
        }
    }
    output[used] = EOS;
    return used;
}

stock TestDb_Query(MySQL:handle, const query[], const callback[] = "", const spec[] = "", task = 0)
{
    #pragma unused handle, spec
    if (TestDb_RejectNext || !query[0])
    {
        TestDb_RejectNext = false;
        return 0;
    }
    new slot = -1;
    for (new i; i < TEST_DB_SLOTS; i++)
        if (!TestDb_Busy[i] && !TestDb_Cache[i]) { slot = i; break; }
    if (slot == -1) return 0;
    TestDb_Busy[slot] = true;
    TestDb_Error[slot] = TestDb_NextError;
    TestDb_Value[slot] = TestDb_NextValue;
    TestDb_Affected[slot] = TestDb_NextAffected;
    TestDb_Disconnect[slot] = TestDb_DisconnectNext;
    TestDb_NextError = 0;
    TestDb_NextAffected = 1;
    TestDb_DisconnectNext = false;
    TestDb_Task[slot] = task;
    strcopy(TestDb_Callback[slot], callback);
    strcopy(TestDb_LastQuery, query);
    TestDb_Queries++;
    if (!strcmp(query, "UPDATE `accounts` SET `admin` = 3 WHERE `id` = 1")) TestDb_Promotions++;
    if (strfind(query, "SET `password`") != -1) TestDb_PasswordWrites++;
    TestDb_Unprocessed++;
    SetTimerEx("TestDb_Dispatch", 5, false, "d", slot);
    return 1;
}

forward TestDb_Dispatch(slot);
public TestDb_Dispatch(slot)
{
    TestDb_Unprocessed--;
    TestDb_Active = slot;
    if (TestDb_Disconnect[slot])
    {
        Test_Connected[0] = false;
        pawn_call_public("OnPlayerDisconnect", "dd", 0, 1);
        Test_Connected[0] = true;
        PlayerVariables_Reset(0);
        Account_StartSession(0);
    }
    if (TestDb_Error[slot])
        pawn_call_public("OnQueryError", "dsssd", TestDb_Error[slot], "injected error", TestDb_Callback[slot], "injected query", _:Database_GetHandle());
    else if (TestDb_Callback[slot][0])
        pawn_call_public(TestDb_Callback[slot], "d", TestDb_Task[slot]);
    TestDb_Busy[slot] = false;
    TestDb_Active = -1;
    return 1;
}

stock Cache:TestDb_Save()
{
    TestDb_Cache[TestDb_Active] = true;
    TestDb_SavedCaches++;
    return Cache:(TestDb_Active + 1);
}
stock TestDb_SetActive(Cache:cache)
{
    TestDb_Active = _:cache - 1;
    return 1;
}
stock TestDb_Delete(Cache:cache)
{
    new slot = _:cache - 1;
    if (!(0 <= slot < TEST_DB_SLOTS) || !TestDb_Cache[slot]) return 0;
    TestDb_Cache[slot] = false;
    TestDb_SavedCaches--;
    return 1;
}
stock TestDb_Rows() { return TestDb_RowCount; }
stock TestDb_AffectedRows() { return TestDb_Affected[TestDb_Active]; }
stock TestDb_InsertID() { return 1; }
stock TestDb_GetString(row, const field[], output[], size = sizeof(output))
{
    #pragma unused row, field
    strcopy(output, TestDb_Password, size);
    return 1;
}
stock TestDb_GetInt(row, const field[], &value)
{
    #pragma unused row
    value = 0;
    if (!strcmp(field, "value")) value = TestDb_Value[TestDb_Active];
    else if (!strcmp(field, "id")) value = 1;
    else if (!strcmp(field, "admin")) value = 3;
    else if (!strcmp(field, "skin")) value = 60;
    else if (!strcmp(field, "money")) value = 5000;
    return 1;
}
stock TestDb_GetFloat(row, const field[], &Float:value)
{
    #pragma unused row, field
    value = 0.0;
    return 1;
}

new Task:Test_DialogTask[MAX_PLAYERS] = { INVALID_TASK, ... };
new Test_DialogCount, Test_PasswordSuccesses;
stock Task:Test_ShowDialog(playerid, DIALOG_STYLE:style, const title[], const body[], const button1[], const button2[] = "")
{
    #pragma unused style, title, body, button1, button2
    if (task_valid(Test_DialogTask[playerid])) task_delete(Test_DialogTask[playerid]);
    Test_DialogTask[playerid] = task_new();
    Test_DialogCount++;
    return Test_DialogTask[playerid];
}
stock Test_Answer(playerid, bool:accept, const text[])
{
    new response[DIALOG_RESPONSE];
    response[DIALOG_RESPONSE_RESPONSE] = accept;
    strcopy(response[DIALOG_RESPONSE_INPUTTEXT], text);
    new Task:task = Test_DialogTask[playerid];
    Test_DialogTask[playerid] = INVALID_TASK;
    task_set_result_arr(task, response);
    return 1;
}
stock Test_Message(playerid, colour, const message[], {Float,_}:...)
{
    #pragma unused playerid, colour
    if (strfind(message, "Your password has been changed.") != -1) Test_PasswordSuccesses++;
    return 1;
}

#define mysql_connect_file TestDb_Connect
#define mysql_errno TestDb_Errno
#define mysql_close TestDb_Close
#define mysql_unprocessed_queries TestDb_UnprocessedQueries
#define mysql_format TestDb_Format
#define mysql_tquery TestDb_Query
#define cache_save TestDb_Save
#define cache_set_active TestDb_SetActive
#define cache_delete TestDb_Delete
#define cache_get_value_name TestDb_GetString
#define cache_get_value_name_int TestDb_GetInt
#define cache_get_value_name_float TestDb_GetFloat
#define cache_num_rows TestDb_Rows
#define cache_affected_rows TestDb_AffectedRows
#define cache_insert_id TestDb_InsertID
#define ShowAsyncDialog Test_ShowDialog
#define SendClientMessage Test_Message
