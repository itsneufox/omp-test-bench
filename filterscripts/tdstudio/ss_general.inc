// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/session/components/functions/general.inc



/*

                    .oooooo..o ooooooooooooo   .oooooo.     .oooooo.   oooo    oooo  .oooooo..o
                    d8P'    `Y8 8'   888   `8  d8P'  `Y8b   d8P'  `Y8b  `888   .8P'  d8P'    `Y8
                    Y88bo.           888      888      888 888           888  d8'    Y88bo.
                    `"Y8888o.       888      888      888 888           88888[       `"Y8888o.
                        `"Y88b      888      888      888 888           888`88b.         `"Y88b
                    oo     .d8P      888      `88b    d88' `88b    ooo   888  `88b.  oo     .d8P
                    8""88888P'      o888o      `Y8bood8P'   `Y8bood8P'  o888o  o888o 8""88888P'

*/

// Port: loads project `uniqueId` into session slot `session` (upstream: the one global session).
stock bool:Session_Create(session, uniqueId) {
    if(Session_Has(session))
        Session_Destroy(session);

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT \
                                                            name, \
                                                            globalVariable, \
                                                            playerVariable \
                                                        FROM projects \
                                                        WHERE id = %i",

                                                        uniqueId
                                                    );

    if(!cache)
        return false;

    if(!DB_GetRowCount(cache))
    {
        DB_FreeResultSet(cache);
        return false;
    }

    Session_SetId(session, uniqueId);
    DB_GetFieldStringByName(cache, "name", e_Session[session][E_SESSION_NAME], 30 + 1);
    DB_GetFieldStringByName(cache, "playerVariable", e_Session[session][E_SESSION_PLAYER_VARIABLE], 30 + 1);
    DB_GetFieldStringByName(cache, "globalVariable", e_Session[session][E_SESSION_GLOBAL_VARIABLE], 30 + 1);
    DB_FreeResultSet(cache);

    e_Session[session][E_SESSION_PIECES] = 0;
    SessionTextDrawData_LoadAll(session);
    SessionGroup_LoadAll(session);

    Undo_Init(session);
    return true;
}

stock Session_Destroy(session) {

    SessionTextDraw_DestroyAll(session);
    SessionGroup_DestroyAll(session);

    Undo_Reset(session);

    static const e_Clear[E_SESSION];
    e_Session[session] = e_Clear;
}

stock Session_ReloadAll(session) {

    if(!Session_Has(session))
        return;

    new selected[TDS_MAX_EDITORS];
    for(new i = 0; i < TDS_MAX_EDITORS; i++)
        selected[i] = ITER_NONE;

    Session_LoopMembers(i, session)
        selected[Studio_Slot(i)] = TaskBarTextDraw_GetSelected(i);

    SessionTextDraw_DestroyAll(session);
    SessionGroup_DestroyAll(session);

    // Every member's copies are rebuilt in layer order
    e_Session[session][E_SESSION_PIECES] = 0;
    SessionTextDrawData_LoadAll(session);
    SessionGroup_LoadAll(session);

    Session_LoopMembers(i, session) {

        // Drop any local selection that points to a textdraw that no longer exists
        for(new j = Session_DrawBase(session); j < Session_DrawBase(session) + TDS_MAX_ELEMENTS; j++)
            if(SessionPlayer_Has(i, j) && !SessionTextDrawData_Has(j))
                SessionPlayer_RemoveDraw(i, j);

        new sel = selected[Studio_Slot(i)];
        if(sel != ITER_NONE && SessionTextDrawData_Has(sel))
            TaskBarTextDraw_Select(i, sel, false);
        else
            TaskBarTextDraw_UnSelect(i);
    }

    SessionTextDraw_UpdateButtonAll(session);
}

stock Session_SetId(session, uniqueId)
    e_Session[session][E_SESSION_ID] = uniqueId;

stock Session_SetGlobalVariable(session, const string[]) {
    e_Session[session][E_SESSION_GLOBAL_VARIABLE][0] = EOS;
    strcat(e_Session[session][E_SESSION_GLOBAL_VARIABLE], string, 30 + 1);
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "UPDATE projects SET globalVariable = '%q' WHERE id = %i", e_Session[session][E_SESSION_GLOBAL_VARIABLE], Session_GetId(session)));
}

stock Session_SetPlayerVariable(session, const string[]) {
    e_Session[session][E_SESSION_PLAYER_VARIABLE][0] = EOS;
    strcat(e_Session[session][E_SESSION_PLAYER_VARIABLE], string, 30 + 1);
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "UPDATE projects SET playerVariable = '%q' WHERE id = %i", e_Session[session][E_SESSION_PLAYER_VARIABLE], Session_GetId(session)));
}

stock Session_GetGlobalVariable(session, dest[], maxLength = sizeof dest)
    strcat(dest, e_Session[session][E_SESSION_GLOBAL_VARIABLE], maxLength);

stock Session_GetPlayerVariable(session, dest[], maxLength = sizeof dest)
    strcat(dest, e_Session[session][E_SESSION_PLAYER_VARIABLE], maxLength);

stock Session_GetName(session, dest[], maxLength = sizeof dest)
    strcat(dest, e_Session[session][E_SESSION_NAME], maxLength);

stock Session_GetId(session)
    return (0 <= session < TDS_MAX_SESSIONS) ? e_Session[session][E_SESSION_ID] : 0;

stock bool:Session_Has(session)
    return Session_GetId(session) > 0;

stock Session_GetPieces(session)
    return (0 <= session < TDS_MAX_SESSIONS) ? e_Session[session][E_SESSION_PIECES] : 0;

stock Session_FindByProject(uniqueId) {
    for(new i = 0; i < TDS_MAX_SESSIONS; i++)
        if(e_Session[i][E_SESSION_ID] == uniqueId)
            return i;
    return -1;
}

stock Session_FindFree() {
    for(new i = 0; i < TDS_MAX_SESSIONS; i++)
        if(e_Session[i][E_SESSION_ID] == 0)
            return i;
    return -1;
}

stock Session_MemberCount(session) {
    new count = 0;
    Session_LoopMembers(i, session)
        count++;
    return count;
}
