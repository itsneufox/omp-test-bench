// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/session/components/functions/history.inc

            // Definers
#define UNDO_TEXTDRAW_COLUMNS   "id, project_id, position, size, letter_size, `text`, font, align, proportion, outline, shadow, color, colorBackground, colorBox, selectable, mode, indexDraw, itemType, model, model_rotation, model_colors, box, variable, invert"
#define UNDO_TRASH_COLUMNS      "project_id, position, size, letter_size, `text`, font, align, proportion, outline, shadow, color, colorBackground, colorBox, selectable, mode, indexDraw, itemType, model, model_rotation, model_colors, box, variable, invert"

#define UNDO_MAX_STEPS          (30)    // port: older snapshots are dropped

// Port: undo state is per session (upstream had one session).
static
    gUndoCount[TDS_MAX_SESSIONS],
    gUndoDepth[TDS_MAX_SESSIONS],
    bool:gUndoBatchSnapped[TDS_MAX_SESSIONS],
    bool:gUndoLock[TDS_MAX_SESSIONS]
;



/*

                    .oooooo..o ooooooooooooo   .oooooo.     .oooooo.   oooo    oooo  .oooooo..o
                    d8P'    `Y8 8'   888   `8  d8P'  `Y8b   d8P'  `Y8b  `888   .8P'  d8P'    `Y8
                    Y88bo.           888      888      888 888           888  d8'    Y88bo.
                    `"Y8888o.       888      888      888 888           88888[       `"Y8888o.
                        `"Y88b      888      888      888 888           888`88b.         `"Y88b
                    oo     .d8P      888      `88b    d88' `88b    ooo   888  `88b.  oo     .d8P
                    8""88888P'      o888o      `Y8bood8P'   `Y8bood8P'  o888o  o888o 8""88888P'

*/

stock Undo_Init(session)
{
    gUndoLock[session] = false;
    gUndoDepth[session] = 0;
    gUndoBatchSnapped[session] = false;
    gUndoCount[session] = 0;

    if(!Session_Has(session))
        return;

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT COUNT(*) AS count FROM undo_steps WHERE project_id = %i", Session_GetId(session));

    if(cache)
    {
        gUndoCount[session] = DB_GetFieldIntByName(cache, "count");
        DB_FreeResultSet(cache);
    }
}

stock Undo_Reset(session)
{
    gUndoLock[session] = false;
    gUndoDepth[session] = 0;
    gUndoBatchSnapped[session] = false;
    gUndoCount[session] = 0;
}

stock Undo_Count(session)
    return gUndoCount[session];

stock bool:Undo_Has(session)
    return gUndoCount[session] > 0;

stock Undo_Begin(session)
{
    if(gUndoLock[session]) return;

    if(gUndoDepth[session] == 0)
        gUndoBatchSnapped[session] = false;

    gUndoDepth[session]++;
}

stock Undo_End(session)
{
    if(gUndoLock[session]) return;

    if(gUndoDepth[session] > 0)
        gUndoDepth[session]--;

    if(gUndoDepth[session] == 0)
        gUndoBatchSnapped[session] = false;
}

stock Undo_Touch(session)
{
    if(gUndoLock[session])
        return;

    if(gUndoDepth[session] > 0)
    {
        if(gUndoBatchSnapped[session])
            return;

        gUndoBatchSnapped[session] = true;
    }

    Undo_Snapshot(session);
}

stock bool:Undo_Perform(playerid)
{
    new session = Studio_GetSession(playerid);
    if(!Session_Has(session))
        return false;

    if(gUndoCount[session] <= 0)
    {
        SendLang(playerid, -1, E_LANG_UNDO_EMPTY);
        return false;
    }

    new projectId = Session_GetId(session);
    new step = Undo_GetLastStep(projectId);

    if(step <= 0)
    {
        Undo_Init(session);
        SendLang(playerid, -1, E_LANG_UNDO_EMPTY);
        return false;
    }

    gUndoLock[session] = true;
    Undo_RestoreStep(session, step);

    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "DELETE FROM undo_steps WHERE id = %i", step));

    gUndoCount[session]--;
    if(gUndoCount[session] < 0) gUndoCount[session] = 0;

    Session_ReloadAll(session);
    gUndoLock[session] = false;

    SendLang(playerid, -1, E_LANG_UNDO_DONE);
    return true;
}



/*

                    ooooooooo.   ooooo     ooo oooooooooo.  ooooo        ooooo   .oooooo.
                    `888   `Y88. `888'     `8' `888'   `Y8b `888'        `888'  d8P'  `Y8b
                    888   .d88'  888       8   888     888  888          888  888
                    888ooo88P'   888       8   888oooo888'  888          888  888
                    888          888       8   888    `88b  888          888  888
                    888          `88.    .8'   888    .88P  888       o  888  `88b    ooo
                    o888o           `YbodP'    o888bood8P'  o888ooooood8 o888o  `Y8bood8P'

*/

static stock Undo_GetLastStep(projectId)
{
    new step = 0;
    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT id FROM undo_steps WHERE project_id = %i ORDER BY id DESC LIMIT 1", projectId);

    if(cache)
    {
        if(DB_GetRowCount(cache))
            step = DB_GetFieldIntByName(cache, "id");

        DB_FreeResultSet(cache);
    }

    return step;
}

static stock Undo_Snapshot(session)
{
    if(gUndoLock[session] || !Session_Has(session))
        return 0;

    new projectId = Session_GetId(session);

    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "INSERT INTO undo_steps (project_id) VALUES (%i)", projectId));

    new step = Undo_GetLastStep(projectId);
    if(step <= 0)
        return 0;

    DB_FreeResultSet(
        DB_ExecuteQuery(
            IDConnection,
            "INSERT INTO undo_textdraws (step_id, "#UNDO_TEXTDRAW_COLUMNS") \
             SELECT %i, "#UNDO_TEXTDRAW_COLUMNS" \
             FROM textdraws \
             WHERE project_id = %i",

            step,
            projectId
        )
    );

    DB_FreeResultSet(
        DB_ExecuteQuery(
            IDConnection,
            "INSERT INTO undo_groups (step_id, id, project_id, name, indexGroup) \
             SELECT %i, id, project_id, name, indexGroup \
             FROM groups \
             WHERE project_id = %i",

            step,
            projectId
        )
    );

    DB_FreeResultSet(
        DB_ExecuteQuery(
            IDConnection,
            "INSERT INTO undo_groups_textdraws (step_id, draw_id, group_id) \
             SELECT %i, gt.draw_id, gt.group_id \
             FROM groups_textdraws gt \
             JOIN textdraws t ON t.id = gt.draw_id \
             WHERE t.project_id = %i",

            step,
            projectId
        )
    );

    DB_FreeResultSet(
        DB_ExecuteQuery(
            IDConnection,
            "INSERT INTO undo_trash (step_id, "#UNDO_TRASH_COLUMNS") \
             SELECT %i, "#UNDO_TRASH_COLUMNS" \
             FROM trash \
             WHERE project_id = %i",

            step,
            projectId
        )
    );

    gUndoCount[session]++;

    // Port: keep the last UNDO_MAX_STEPS snapshots of a project
    if(gUndoCount[session] > UNDO_MAX_STEPS)
    {
        DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "DELETE FROM undo_steps WHERE project_id = %i AND id NOT IN (SELECT id FROM undo_steps WHERE project_id = %i ORDER BY id DESC LIMIT %i)", projectId, projectId, UNDO_MAX_STEPS));
        gUndoCount[session] = UNDO_MAX_STEPS;
    }

    Session_LoopMembers(i, session)
        TaskBarEventUpdate_Buttons(i);

    return step;
}

static stock Undo_RestoreStep(session, step)
{
    new projectId = Session_GetId(session);

    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "BEGIN TRANSACTION"));

    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "DELETE FROM textdraws WHERE project_id = %i", projectId));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "DELETE FROM groups WHERE project_id = %i", projectId));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "DELETE FROM trash WHERE project_id = %i", projectId));

    DB_FreeResultSet(
        DB_ExecuteQuery(
            IDConnection,
            "INSERT INTO textdraws ("#UNDO_TRASH_COLUMNS") \
             SELECT "#UNDO_TRASH_COLUMNS" \
             FROM undo_textdraws \
             WHERE step_id = %i",

            step
        )
    );

    DB_FreeResultSet(
        DB_ExecuteQuery(
            IDConnection,
            "INSERT INTO groups (project_id, name, indexGroup) \
             SELECT project_id, name, indexGroup \
             FROM undo_groups \
             WHERE step_id = %i",

            step
        )
    );

    DB_FreeResultSet(
        DB_ExecuteQuery(
            IDConnection,
            "INSERT INTO groups_textdraws (draw_id, group_id) \
             SELECT nt.id, ng.id \
             FROM undo_groups_textdraws ugt \
             JOIN undo_textdraws ut ON ut.step_id = ugt.step_id AND ut.id = ugt.draw_id \
             JOIN undo_groups ug ON ug.step_id = ugt.step_id AND ug.id = ugt.group_id \
             JOIN textdraws nt ON nt.project_id = %i AND nt.indexDraw = ut.indexDraw \
             JOIN groups ng ON ng.project_id = %i AND ng.indexGroup = ug.indexGroup \
             WHERE ugt.step_id = %i",

            projectId,
            projectId,
            step
        )
    );

    DB_FreeResultSet(
        DB_ExecuteQuery(
            IDConnection,
            "INSERT INTO trash ("#UNDO_TRASH_COLUMNS") \
             SELECT "#UNDO_TRASH_COLUMNS" \
             FROM undo_trash \
             WHERE step_id = %i",

            step
        )
    );

    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "COMMIT"));
}
