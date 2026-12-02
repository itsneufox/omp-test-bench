/*
    Textdraw Studio port: start-up self-test.

    Runs once at start-up, before anyone can enter the studio, against its
    own database file (scriptfiles/tdstudio_selftest.db, removed after), so
    the real projects are never touched.

    1. TdsSelfTest_Run: loads a throwaway project into a session, creates
       one element of every kind, edits, copies, deletes, groups and reloads
       them, and checks the parsers.
    2. TdsSelfTest_Fuzz: a simulated editor (a player ID nobody can have)
       enters the studio and presses random taskbar buttons, answers the
       dialogs that open with random rows and input, creates elements,
       moves them, joins and leaves. Natives that need a client do nothing
       for it, but everything else runs, so crashdetect reports any runtime
       error in the log (tests/run.py --smoke fails on those).

    The result line is checked by tests/run.py --smoke.
*/

#define TDS_SELFTEST_DB         "tdstudio_selftest.db"
#define TDS_FUZZ_STEPS          (250)       // timer ticks
#define TDS_FUZZ_ACTIONS        (8)         // actions per tick

#define TDS_SELFTEST_PROJECT    "__tdstudio_selftest__"

static TdsSelfTest_Checks, TdsSelfTest_Failed, bool:TdsSelfTest_Done;

stock bool:TdsSelfTest_Running()
    return !TdsSelfTest_Done;

stock TdsSelfTest_SetDone()
    TdsSelfTest_Done = true;

// A step died: take the simulated editor out and count it as a failure.
stock TdsSelfTest_Abort()
{
    TdsSelfTest_Failed++;
    printf(TDS_LOADED_TAG " self-test FAILED: a step stopped early");
    if (Studio_IsIn(MAX_PLAYERS - 1))
        Studio_Leave(MAX_PLAYERS - 1);
    TdsSelfTest_Done = true;
}

static stock TdsSelfTest_Check(bool:condition, const description[])
{
    TdsSelfTest_Checks++;
    if (!condition)
    {
        TdsSelfTest_Failed++;
        printf(TDS_LOADED_TAG " self-test FAILED: %s", description);
    }
}

static stock TdsSelfTest_DropProject()
{
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "DELETE FROM projects WHERE name = '%q'", TDS_SELFTEST_PROJECT));
}

stock TdsSelfTest_Run()
{
    TdsSelfTest_Checks = 0;
    TdsSelfTest_Failed = 0;

    // Parsers and formatting
    new Float:fx, Float:fy, value;
    TdsSelfTest_Check(Util_ParseColor("#FF0000") == 0xFF0000FF, "colour #RRGGBB");
    TdsSelfTest_Check(Util_ParseColor("0x11223344") == 0x11223344, "colour 0xRRGGBBAA");
    TdsSelfTest_Check(Util_ParseColor("rgba(1, 2, 3, 4)") == 0x01020304, "colour rgba()");
    TdsSelfTest_Check(Util_ParseColor("10 20 30") == 0x0A141EFF, "colour r g b");
    TdsSelfTest_Check(!Util_ScanFloat2("12.5 -3", fx, fy) && fx == 12.5 && fy == -3.0, "two floats");
    TdsSelfTest_Check(Util_ScanInt("abc", value) == 1 && !Util_ScanInt(" 42", value) && value == 42, "integers");
    TdsSelfTest_Check(!strcmp(va_return("%d-%s-%.1f", 7, "x", 1.25), "7-x-1.3") || !strcmp(va_return("%d-%s-%.1f", 7, "x", 1.25), "7-x-1.2"), "va_return");

    // A throwaway project in a free session
    new session = Session_FindFree();
    TdsSelfTest_Check(session != -1, "a free session");
    if (session == -1)
        return -TdsSelfTest_Failed;

    new start = GetTickCount();

    // One transaction: the test makes a few hundred small writes
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "BEGIN TRANSACTION"));

    TdsSelfTest_DropProject();
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "INSERT INTO projects (name, `date`, owner) VALUES ('%q', 'selftest', '')", TDS_SELFTEST_PROJECT));

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT id FROM projects WHERE name = '%q'", TDS_SELFTEST_PROJECT), projectId;
    if (cache)
    {
        projectId = DB_GetRowCount(cache) ? DB_GetFieldIntByName(cache, "id") : 0;
        DB_FreeResultSet(cache);
    }
    TdsSelfTest_Check(projectId > 0, "project row");
    TdsSelfTest_Check(Session_Create(session, projectId), "session loads the project");

    static const E_TYPEITEM:types[] = { E_TYPEITEM_TEXT, E_TYPEITEM_SPRITE, E_TYPEITEM_MODEL, E_TYPEITEM_CIRCLE, E_TYPEITEM_TRIANGLE, E_TYPEITEM_ROUNDED };
    new index[sizeof types];
    for (new i = 0; i < sizeof types; i++)
    {
        index[i] = SessionTextDrawData_Create(session, types[i]);
        TdsSelfTest_Check(SessionTextDrawData_Has(index[i]) && Session_OfDraw(index[i]) == session, "create every kind of element");
    }
    TdsSelfTest_Check(SessionTextDraw_GetCount(session) == sizeof types, "element count");
    TdsSelfTest_Check(Session_GetPieces(session) > sizeof types && Session_GetPieces(session) <= TDS_MAX_PIECES, "player textdraw budget counts shape dots");
    TdsSelfTest_Check(SessionRounded_CountPieces(index[5]) == ROUNDED_MAX_PIECES, "rounded box pieces");

    // Edits reach the database: reload and compare
    SessionTextDrawData_SetString(index[0], "it's 100% ~r~red");
    SessionTextDrawData_SetPosition(index[0], 123.5, 45.25);
    SessionTextDrawData_SetColor(index[0], 0x11223344);
    SessionCircle_SetValue(index[3], 30);
    Session_ReloadAll(session);

    new text[TDS_TEXT_SIZE];
    SessionTextDrawData_GetString(index[0], text);
    SessionTextDrawData_GetPosition(index[0], fx, fy);
    TdsSelfTest_Check(!strcmp(text, "it's 100% ~r~red"), "text with a quote survives the database");
    TdsSelfTest_Check(floatabs(fx - 123.5) < 0.01 && floatabs(fy - 45.25) < 0.01, "position survives the database");
    TdsSelfTest_Check(SessionTextDrawData_GetColor(index[0]) == 0x11223344, "colour survives the database");
    TdsSelfTest_Check(SessionCircle_GetValue(index[3]) == 30, "progress value survives the database");
    TdsSelfTest_Check(Undo_Has(session), "edits are undoable");

    // Copy, delete (to the trash), groups
    new copy = SessionTextDrawData_Copy(index[0]);
    TdsSelfTest_Check(SessionTextDrawData_Has(copy) && copy != index[0], "copy");
    SessionTextDrawData_Destroy(copy);
    TdsSelfTest_Check(!SessionTextDrawData_Has(copy) && SessionTrash_Count(session) == 1, "delete goes to the trash");

    new group = SessionGroup_Create(session, "it's a group");
    TdsSelfTest_Check(SessionGroup_IsValid(group), "group");
    SessionGroup_AddDraw(group, index[1]);
    SessionGroup_AddDraw(group, index[2]);
    Session_ReloadAll(session);
    TdsSelfTest_Check(SessionGroup_IsValid(group) && SessionGroup_HasDrawId(group, index[1]) && SessionGroup_DrawCount(group) == 2, "group survives the database");

    // Layers: move the text element to the last slot and back
    SessionTextDrawData_SetIndex(index[0], index[5]);
    text[0] = EOS;
    SessionTextDrawData_GetString(index[5], text);
    TdsSelfTest_Check(!strcmp(text, "it's 100% ~r~red"), "change layer");

    // Project management (rename refuses a taken name)
    TdsSelfTest_Check(TaskBarEventProjectLoad_RenameProject(projectId, "it's renamed"), "rename project");
    TdsSelfTest_Check(!TaskBarEventProjectLoad_RenameProject(projectId, "it's renamed"), "rename refuses a taken name");
    TdsSelfTest_Check(TaskBarEventProjectLoad_RenameProject(projectId, TDS_SELFTEST_PROJECT), "rename back");

    // The last member leaving destroys the session
    Session_Destroy(session);
    TdsSelfTest_Check(!Session_Has(session) && Session_GetPieces(session) == 0 && SessionTextDraw_GetCount(session) == 0 && SessionGroup_Count(session) == 0, "session destroyed");

    TdsSelfTest_DropProject();
    cache = DB_ExecuteQuery(IDConnection, "SELECT \
        (SELECT COUNT(*) FROM textdraws WHERE project_id = %i) + \
        (SELECT COUNT(*) FROM trash WHERE project_id = %i) + \
        (SELECT COUNT(*) FROM undo_steps WHERE project_id = %i) AS left", projectId, projectId, projectId);
    if (cache)
    {
        TdsSelfTest_Check(DB_GetFieldIntByName(cache, "left") == 0, "deleting the project removes its rows");
        DB_FreeResultSet(cache);
    }

    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "COMMIT"));
    TdsSelfTest_Check(GetTickCount() - start < 3000, "self-test finishes within 3 seconds");

    return TdsSelfTest_Result();
}



/*
    Simulated editor
*/

static TdsFuzz_Seed = 723104, TdsFuzz_Actions, TdsFuzz_Buttons, TdsFuzz_Dialogs;

static stock TdsFuzz_Next(max)
{
    TdsFuzz_Seed = (TdsFuzz_Seed * 1103515245 + 12345) & 0x7FFFFFFF;
    return (TdsFuzz_Seed >> 8) % max;
}

static stock TdsFuzz_Player()
    return MAX_PLAYERS - 1;

static stock TdsFuzz_Input(dest[], size)
{
    static const inputs[][] = {
        "", "1", "0", "-5", "3", "12.5", "abc", "999999", "#FF00FF", "0x11223344", "rgba(1, 2, 3, 4)",
        "10 20", "12.5 -4", "it's 100% ~r~red~n~", "LD_SPAC:white", "411", "fuzz group", "{FFFFFF}x", "%s%d"
    };
    if (TdsFuzz_Next(12) == 0)
    {
        // longer than any buffer it goes into
        dest[0] = EOS;
        for (new i = 0; i < size - 1 && i < 300; i++)
            dest[i] = 'a' + TdsFuzz_Next(26), dest[i + 1] = EOS;
        return;
    }
    dest[0] = EOS;
    strcat(dest, inputs[TdsFuzz_Next(sizeof inputs)], size);
}

stock TdsSelfTest_FuzzBegin()
{
    new playerid = TdsFuzz_Player();
    TdsSelfTest_Check(!IsPlayerConnected(playerid), "fuzz player ID is free");
    TdsSelfTest_Check(Studio_Enter(playerid) == 1, "simulated editor enters the studio");
    TaskBarEventProjectLoad_OpenProjectName(playerid, "fuzz project");
    TdsSelfTest_Check(Studio_GetSession(playerid) != -1, "simulated editor opens a project");
}

stock TdsSelfTest_FuzzStep()
{
    new playerid = TdsFuzz_Player(), input[400];

    for (new n = 0; n < TDS_FUZZ_ACTIONS; n++)
    {
        TdsFuzz_Actions++;

        if (!Studio_IsIn(playerid))
            Studio_Enter(playerid);

        if (Studio_GetSession(playerid) == -1 && TdsFuzz_Next(3))
            TaskBarEventProjectLoad_OpenProjectName(playerid, TdsFuzz_Next(2) ? ("fuzz project") : ("fuzz project 2"));

        new session = Studio_GetSession(playerid);

        if (Dialog_Created(playerid) && TdsFuzz_Next(10))
        {
            // answer the open dialog: usually a real row, sometimes anything
            new rows = Dialog_GetRows(playerid);
            TdsFuzz_Input(input, sizeof input);
            TdsFuzz_Dialogs++;
            Dialog_HandleResponse(playerid, TDS_DIALOG_ID, TdsFuzz_Next(6) != 0, (rows > 0 && TdsFuzz_Next(5)) ? TdsFuzz_Next(rows) : TdsFuzz_Next(45) - 1, input);
            continue;
        }

        // most buttons need a selected element
        if (session != -1 && !TaskBarTextDraw_Selected(playerid) && TdsFuzz_Next(3))
        {
            new index = SessionTextDraw_First(session);
            if (index == ITER_NONE || TdsFuzz_Next(3) == 0)
                index = SessionTextDrawData_Create(session, E_TYPEITEM:TdsFuzz_Next(_:E_TYPEITEM_ROUNDED + 1));
            if (index != ITER_NONE)
                TaskBarTextDraw_Select(playerid, index);
        }

        switch (TdsFuzz_Next(20))
        {
            case 0..9:
            {
                // a taskbar button (as the click handler does)
                new E_TYPETASKBUTTON:type = E_TYPETASKBUTTON:TdsFuzz_Next(_:E_TYPETASKBUTTON_MAX);
                Dialog_Reset(playerid);
                if (TaskBarKey_Enabled(playerid))
                    TaskBarKey_Set(playerid, E_TYPEKEY_DISABLED);
                TdsFuzz_Buttons++;
                // the click handler only passes enabled buttons; sometimes skip that check
                if (TaskBarButton_Enabled(playerid, type) || TdsFuzz_Next(4) == 0)
                    TdsEvent_OnPlayerTaskBarButton(playerid, type);
            }
            case 10..12:
            {
                if (session != -1)
                {
                    new index = SessionTextDrawData_Create(session, E_TYPEITEM:TdsFuzz_Next(_:E_TYPEITEM_ROUNDED + 1));
                    if (index != -1)
                        TaskBarTextDraw_Select(playerid, index);
                }
            }
            case 13, 14:
            {
                // arrow/key editing ticks
                if (TaskBarKey_Enabled(playerid))
                    OnTaskBarMovimentUpdate(playerid);
                else if (TaskBarTextDraw_Selected(playerid))
                    TaskBarKey_Set(playerid, E_TYPEKEY:(1 + TdsFuzz_Next(_:E_TYPEKEY_SELECT_INDEX)));
            }
            case 15:
            {
                TdsEvent_OnPlayerClickPlayerTD(playerid, PlayerText:TdsFuzz_Next(300));
                TdsEvent_OnPlayerClickTextDraw(playerid, INVALID_TEXT_DRAW);
            }
            case 16:
            {
                if (session != -1)
                {
                    new index = Session_DrawBase(session) + TdsFuzz_Next(TDS_MAX_ELEMENTS);
                    if (SessionTextDrawData_Has(index))
                        TaskBarTextDraw_Select(playerid, index);
                }
            }
            case 17: Undo_Perform(playerid);
            case 18: SpriteBrowser_Show(playerid);
            case 19:
            {
                if (TdsFuzz_Next(4))
                    continue;
                if (TdsFuzz_Next(3) == 0)
                    Studio_Leave(playerid);
                else
                    Session_Leave(playerid);
            }
        }
    }
}

stock TdsSelfTest_FuzzEnd()
{
    new playerid = TdsFuzz_Player(), session = Studio_GetSession(playerid);

    if (session != -1)
    {
        new pieces = 0;
        SessionDraws_Loop(i, session)
            pieces += e_SessionDraw[i][E_SESSIONDRAW_PIECES];
        TdsSelfTest_Check(pieces == Session_GetPieces(session) && pieces <= TDS_MAX_PIECES, "piece budget adds up after the fuzz");
    }

    Studio_Leave(playerid);
    TdsSelfTest_Check(!Studio_IsIn(playerid) && Studio_Count() == 0, "simulated editor left");

    new open = 0;
    for (new s = 0; s < TDS_MAX_SESSIONS; s++)
        if (Session_Has(s))
            open++;
    TdsSelfTest_Check(open == 0, "every session is unloaded when its last member leaves");
    TdsSelfTest_Check(TdsFuzz_Buttons > 0 && TdsFuzz_Dialogs > 0, "fuzz pressed buttons and answered dialogs");
}

stock TdsSelfTest_Result()
    return TdsSelfTest_Failed ? -TdsSelfTest_Failed : TdsSelfTest_Checks;

stock TdsSelfTest_FuzzActions()
    return TdsFuzz_Actions;
