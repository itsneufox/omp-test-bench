// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/taskbar/components/events/buttons/projects/packages/management.inc

            // Includes

#define TDS_MAX_PROJECTS_PER_PLAYER     (10)
#define TDS_MAX_PROJECTS                (300)

// Port: export/import are not part of the port; "leave the studio" is added.
static enum {
    E_BUTTON_EXIT,
    E_BUTTON_NEW,
    E_BUTTON_OPEN,
    E_BUTTON_LEAVE_STUDIO
};

stock taskbar_buttons_projects_management_OnPlayerTaskBarButton(playerid, E_TYPETASKBUTTON:type) {

    if(type != E_TYPETASKBUTTON_PROJECT)
        return Y_HOOKS_CONTINUE_RETURN_1;

    TaskBarEventProjectLoad_Show(playerid);
    return Y_HOOKS_BREAK_RETURN_1;
}

stock TaskBarEventProjectLoad_Show(playerid) {

    DialogMod_Reset(playerid);
    {
        switch(Session_Has(Studio_GetSession(playerid)))
        {
            case true: {
                DialogMod_Add(playerid, L(playerid, E_LANG_PRJ_EXIT), E_BUTTON_EXIT);
            }
            case false: {
                DialogMod_Add(playerid, L(playerid, E_LANG_PRJ_NEW), E_BUTTON_NEW);
                DialogMod_Add(playerid, L(playerid, E_LANG_PRJ_OPEN), E_BUTTON_OPEN);
            }
        }
        DialogMod_Add(playerid, L(playerid, E_LANG_PRJ_LEAVE_STUDIO), E_BUTTON_LEAVE_STUDIO);
    }
    DialogMod_Create(playerid, DIALOG_STYLE_TABLIST, L(playerid, E_LANG_PROJECT), L(playerid, E_LANG_BTN_SELECT), L(playerid, E_LANG_BTN_CLOSE), "D_TASKBAR_PROJECTS");
}

stock TaskBarEventProjectLoad_OpenProjectName(playerid, const name[]) {

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT id FROM `projects` WHERE `name` = '%q'", name);
    if(cache) {
        new uniqueId = DB_GetRowCount(cache) ? DB_GetFieldIntByName(cache, "id") : 0;
        DB_FreeResultSet(cache);

        if(!uniqueId) {
            TaskBarEventProjectLoad_CreateProject(playerid, name);
            return;
        }

        TaskBarEventProjectLoad_OpenProject(playerid, uniqueId);
    }
}

// Port: projects belong to the player who created them; there are caps per
// player and in total so the database file stays small.
stock bool:TaskBarEventProjectLoad_CanCreate(playerid) {

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT \
                                                            (SELECT COUNT(*) FROM projects WHERE owner = '%q') AS mine, \
                                                            (SELECT COUNT(*) FROM projects) AS total",
                                                            Auth_GetName(playerid)
                                                        );
    if(!cache)
        return false;

    new mine = DB_GetFieldIntByName(cache, "mine"), total = DB_GetFieldIntByName(cache, "total");
    DB_FreeResultSet(cache);

    if(mine >= TDS_MAX_PROJECTS_PER_PLAYER || total >= TDS_MAX_PROJECTS) {
        SendLang(playerid, -1, E_LANG_ERR_PROJECT_LIMIT, TDS_MAX_PROJECTS_PER_PLAYER);
        return false;
    }
    return true;
}

stock bool:TaskBarEventProjectLoad_IsOwner(playerid, uniqueId) {

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT id FROM projects WHERE id = %i AND owner = '%q'", uniqueId, Auth_GetName(playerid));
    if(!cache)
        return false;

    new found = DB_GetRowCount(cache);
    DB_FreeResultSet(cache);
    return found > 0;
}

static stock TaskBarEventProjectLoad_CreateProject(playerid, const name[]) {

    if(strlen(name) > 30) {
        SendLang(playerid, -1, E_LANG_ERR_NAME_TOO_LARGE);
        return;
    }

    if(!TaskBarEventProjectLoad_CanCreate(playerid))
        return;

    new date[34 + 1];
    Util_ConvertTimestamp(gettime(), date, 0);

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "INSERT INTO projects (name, `date`, owner) VALUES ('%q', '%q', '%q')", name, date, Auth_GetName(playerid));
    if(cache) {
        DB_FreeResultSet(cache);
        TaskBarEventProjectLoad_OpenProjectName(playerid, name);
        SendLang(playerid, -1, E_LANG_MSG_PRJ_CREATED, name);
        return;
    }

    SendLang(playerid, -1, E_LANG_MSG_PRJ_CREATE_FAIL, name);
}

// Port: upstream renamed even when the name was taken.
stock bool:TaskBarEventProjectLoad_RenameProject(uniqueId, const name[]) {

    if(strlen(name) > 30)
        return false;

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT id FROM projects WHERE name = '%q'", name);
    if(!cache)
        return false;

    new taken = DB_GetRowCount(cache);
    DB_FreeResultSet(cache);
    if(taken)
        return false;

    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "UPDATE projects SET name = '%q' WHERE id = %i", name, uniqueId));

    new session = Session_FindByProject(uniqueId);
    if(session != -1) {
        e_Session[session][E_SESSION_NAME][0] = EOS;
        strcat(e_Session[session][E_SESSION_NAME], name, 30 + 1);
    }
    return true;
}

stock TaskBarEventProjectLoad_DeleteProject(uniqueId) {

    DB_FreeResultSet(
        DB_ExecuteQuery(
            IDConnection,
            "DELETE FROM projects WHERE id = %i",

                uniqueId
        )
    );
}

stock TaskBarEventProjectLoad_OpenProject(playerid, uniqueId) {

    if(Session_Open(playerid, uniqueId) == -1)
        return 0;

    SendLang(playerid, -1, E_LANG_MSG_PRJ_LOADED, uniqueId);
    return 1;
}

DialogMod:D_TASKBAR_PROJECTS(playerid, response, inputtext[], listitem) {

    if(response) {
        new session = Studio_GetSession(playerid);
        switch(listitem) {
            case -1: TaskBarEventProjectLoad_Show(playerid);
            case E_BUTTON_NEW: {
                if(Session_Has(session))
                    return SendLang(playerid, -1, E_LANG_ERR_PROJECT_OPEN);

                TaskBarEventProjectCreate_Show(playerid);
            }
            case E_BUTTON_OPEN: {
                if(Session_Has(session))
                    return SendLang(playerid, -1, E_LANG_ERR_PROJECT_OPEN);

                TaskBarEventProjectList_Show(playerid);
            }
            case E_BUTTON_EXIT: {
                if(!Session_Has(session))
                    return SendLang(playerid, -1, E_LANG_ERR_NO_PROJECT);

                Session_Leave(playerid);
                TaskBarEventProjectLoad_Show(playerid);
                SendLang(playerid, -1, E_LANG_MSG_PRJ_CLOSED);
            }
            case E_BUTTON_LEAVE_STUDIO: {
                Studio_Leave(playerid);
                SendLang(playerid, -1, E_LANG_MSG_STUDIO_LEAVE);
            }
        }
    }
    return true;
}
