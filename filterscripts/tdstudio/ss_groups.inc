// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/session/components/functions/groups/groups.inc



/*

                    .oooooo..o ooooooooooooo   .oooooo.     .oooooo.   oooo    oooo  .oooooo..o
                    d8P'    `Y8 8'   888   `8  d8P'  `Y8b   d8P'  `Y8b  `888   .8P'  d8P'    `Y8
                    Y88bo.           888      888      888 888           888  d8'    Y88bo.
                    `"Y8888o.       888      888      888 888           88888[       `"Y8888o.
                        `"Y88b      888      888      888 888           888`88b.         `"Y88b
                    oo     .d8P      888      `88b    d88' `88b    ooo   888  `88b.  oo     .d8P
                    8""88888P'      o888o      `Y8bood8P'   `Y8bood8P'  o888o  o888o 8""88888P'

*/

stock SessionGroup_LoadAll(session) {

    new uniqueId = Session_GetId(session);
    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT \
                                                            id \
                                                        FROM groups \
                                                        WHERE project_id = %i",

                                                        uniqueId
                                                    );

    if(cache)
    {
        if(DB_GetRowCount(cache))
        {
            new id;
            do
            {
                id = DB_GetFieldIntByName(cache, "id");
                SessionGroup_Load(session, id);
            }
            while(DB_SelectNextRow(cache));
        }

        DB_FreeResultSet(cache);
    }
}

stock SessionGroup_Create(session, const name[]) {

    if(!Session_Has(session))
        return -1;

    new uniqueId = Session_GetId(session);
    new index = ITER_NONE;
    for(new i = Session_GroupBase(session); i < Session_GroupBase(session) + MAX_STUDIO_GROUPS; i++) {
        if(!SessionGroup_IsValid(i)) {
            index = i;
            break;
        }
    }
    if(index == ITER_NONE)
        return -1;

    Undo_Touch(session);

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "INSERT INTO groups (project_id, name, indexGroup) VALUES (%i, '%q', %i)", uniqueId, name, Session_LocalGroup(index));
    if(cache)
        DB_FreeResultSet(cache);

    new insertId = SessionGroup_GetGenId(uniqueId);
    if(insertId > 0)
        SessionGroup_Load(session, insertId);

    return index;
}

stock SessionGroup_Destroy(index, bool:execute_query = true) {

    if(!SessionGroup_IsValid(index))
        return;

    if(execute_query) {
        Undo_Touch(Session_OfGroup(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "DELETE FROM groups WHERE id = %i", SessionGroup_GetUniqueId(index))
        );
    }

    SessionGroup_RemoveAll(index, false);

    static const e_Clear[E_SESSIONGROUP];
    e_SessionGroup[index] = e_Clear;
}

static stock SessionGroup_Load(session, groupId) {

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT \
                                                            name, \
                                                            indexGroup \
                                                        FROM groups \
                                                        WHERE id = %i",

                                                        groupId
                                                    );

    if(cache)
    {
        if(DB_GetRowCount(cache))
        {
            new index = DB_GetFieldIntByName(cache, "indexGroup");
            if(index < 0 || index >= MAX_STUDIO_GROUPS)
            {
                DB_FreeResultSet(cache);
                return;
            }

            index += Session_GroupBase(session);
            e_SessionGroup[index][E_SESSIONGROUP_VALID] = true;
            e_SessionGroup[index][E_SESSIONGROUP_UNIQUE_ID] = groupId;
            DB_GetFieldStringByName(cache, "name", e_SessionGroup[index][E_SESSIONGROUP_NAME], 30 + 1);

            new DBResult:cacheEx = DB_ExecuteQuery(IDConnection, "SELECT \
                                                                    t.indexDraw \
                                                                FROM groups_textdraws gt \
                                                                JOIN textdraws t ON t.id = gt.draw_id \
                                                                WHERE gt.group_id = %i",

                                                                groupId
                                                            );

            if(cacheEx)
            {
                if(DB_GetRowCount(cacheEx))
                {
                    new drawId;
                    do
                    {
                        drawId = DB_GetFieldIntByName(cacheEx, "indexDraw");
                        if(0 <= drawId < TDS_MAX_ELEMENTS)
                            SessionGroup_AddDraw(index, Session_DrawBase(session) + drawId, false);
                    }
                    while(DB_SelectNextRow(cacheEx));
                }

                DB_FreeResultSet(cacheEx);
            }
        }

        DB_FreeResultSet(cache);
    }
}

stock SessionGroup_AddDraw(indexGroup, indexDraw, bool:execute_query = true) {

    if(!SessionGroup_IsValid(indexGroup) || !SessionTextDrawData_Has(indexDraw) || Session_OfGroup(indexGroup) != Session_OfDraw(indexDraw) || SessionGroup_HasDrawId(indexGroup, indexDraw))
        return;

    if(execute_query) {
        Undo_Touch(Session_OfGroup(indexGroup));
        DB_FreeResultSet(
            DB_ExecuteQuery(
                IDConnection,
                "INSERT INTO groups_textdraws (group_id, draw_id) VALUES (%i, %i)",

                    SessionGroup_GetUniqueId(indexGroup),
                    SessionTextDrawData_GetUniqueId(indexDraw)
            )
        );
    }

    SessionGroupsDraws[indexGroup][Session_LocalDraw(indexDraw)] = true;
}

stock SessionGroup_RemoveDraw(indexGroup, indexDraw, bool:execute_query = true) {

    if(!SessionGroup_HasDrawId(indexGroup, indexDraw))
        return;

    if(execute_query) {
        Undo_Touch(Session_OfGroup(indexGroup));
        DB_FreeResultSet(
            DB_ExecuteQuery(
                IDConnection,
                "DELETE FROM groups_textdraws WHERE group_id = %i AND draw_id = %i",

                    SessionGroup_GetUniqueId(indexGroup),
                    SessionTextDrawData_GetUniqueId(indexDraw)
            )
        );
    }

    SessionGroupsDraws[indexGroup][Session_LocalDraw(indexDraw)] = false;
}

stock SessionGroup_RemoveAll(indexGroup, bool:execute_query = true) {

    new session = Session_OfGroup(indexGroup);
    Undo_Begin(session);

    SessionGroupDraws_Loop(i, indexGroup)
        SessionGroup_RemoveDraw(indexGroup, i, execute_query);

    Undo_End(session);
}

stock SessionGroup_DestroyDraws(indexGroup) {

    new session = Session_OfGroup(indexGroup);
    Undo_Begin(session);

    SessionGroupDraws_Loop(i, indexGroup) {
        SessionGroup_RemoveDraw(indexGroup, i, false);
        SessionTextDrawData_Destroy(i);
    }

    Undo_End(session);
}

stock SessionGroup_RemoveAllByDrawIndex(indexDraw, bool:execute_query = true) {

    new session = Session_OfDraw(indexDraw);
    Undo_Begin(session);

    SessionGroups_Loop(i, session)
        if(SessionGroup_HasDrawId(i, indexDraw))
            SessionGroup_RemoveDraw(i, indexDraw, execute_query);

    Undo_End(session);
}

stock SessionGroup_CloneAll(playerid, indexGroup, bool:choose = false) {

    new
        index,
        bool:tempGroups[TDS_MAX_ELEMENTS],
        session = Session_OfGroup(indexGroup)
    ;

    if(choose)
        SessionPlayer_ResetLocalGroup(playerid);

    Undo_Begin(session);

    SessionGroupDraws_Loop(i, indexGroup) {
        index = SessionTextDrawData_Copy(i);
        if(index == -1)
            break;

        if(choose)
            tempGroups[Session_LocalDraw(index)] = true;
    }

    Undo_End(session);

    if(choose) {
        for(new i = 0; i < TDS_MAX_ELEMENTS; i++)
            if(tempGroups[i])
                SessionPlayer_AddDraw(playerid, Session_DrawBase(session) + i);
    }
}

stock SessionGroup_DestroyAll(session) {

    SessionGroups_Loop(i, session)
        SessionGroup_Destroy(i, false);
}

stock bool:SessionGroup_IsValid(indexGroup)
    return 0 <= indexGroup < TDS_TOTAL_GROUPS && e_SessionGroup[indexGroup][E_SESSIONGROUP_VALID];

stock bool:SessionGroup_HasDrawId(indexGroup, indexDraw) {
    if(indexGroup < 0 || indexGroup >= TDS_TOTAL_GROUPS || indexDraw < 0 || indexDraw >= MAX_TEXTDRAWS_STUDIO || Session_OfGroup(indexGroup) != Session_OfDraw(indexDraw))
        return false;
    return SessionGroupsDraws[indexGroup][Session_LocalDraw(indexDraw)];
}

stock SessionGroup_First(session) {
    if(session < 0 || session >= TDS_MAX_SESSIONS)
        return ITER_NONE;
    for(new i = Session_GroupBase(session); i < Session_GroupBase(session) + MAX_STUDIO_GROUPS; i++)
        if(SessionGroup_IsValid(i))
            return i;
    return ITER_NONE;
}

stock SessionGroup_Next(indexGroup) {
    for(new i = indexGroup + 1; i < Session_GroupBase(Session_OfGroup(indexGroup)) + MAX_STUDIO_GROUPS; i++)
        if(SessionGroup_IsValid(i))
            return i;
    return ITER_NONE;
}

stock SessionGroup_FirstDraw(indexGroup)
    return SessionGroup_NextDraw(indexGroup, ITER_NONE);

stock SessionGroup_NextDraw(indexGroup, after) {
    if(indexGroup < 0 || indexGroup >= TDS_TOTAL_GROUPS)
        return ITER_NONE;
    new base = Session_DrawBase(Session_OfGroup(indexGroup));
    for(new i = (after == ITER_NONE ? base : after + 1); i < base + TDS_MAX_ELEMENTS; i++)
        if(SessionGroup_HasDrawId(indexGroup, i))
            return i;
    return ITER_NONE;
}

stock SessionGroup_Count(session) {
    new count = 0;
    SessionGroups_Loop(i, session)
        count++;
    return count;
}

stock SessionGroup_DrawCount(indexGroup) {
    new count = 0;
    SessionGroupDraws_Loop(i, indexGroup)
        count++;
    return count;
}

stock SessionGroup_GetUniqueId(index)
    return SessionGroup_IsValid(index) ? e_SessionGroup[index][E_SESSIONGROUP_UNIQUE_ID] : 0;

stock SessionGroup_GetString(index, dest[], maxLength = sizeof dest) {
    if(SessionGroup_IsValid(index))
        strcat(dest, e_SessionGroup[index][E_SESSIONGROUP_NAME], maxLength);
}

static stock SessionGroup_GetGenId(uniqueId) {

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT  \
                                                            id \
                                                        FROM groups \
                                                        WHERE project_id = %i \
                                                        ORDER BY id DESC \
                                                        LIMIT 1",

                                                        uniqueId
                                                    );

    if(cache)
    {
        new id = DB_GetRowCount(cache) ? DB_GetFieldIntByName(cache, "id") : -1;
        DB_FreeResultSet(cache);
        return id;
    }

    return -1;
}

stock SessionGroup_GetIdByName(projectId, const name[]) {
    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT id FROM groups WHERE project_id = %i AND name = '%q' LIMIT 1", projectId, name);
    if(cache) {
        new uniqueId = DB_GetRowCount(cache) ? DB_GetFieldIntByName(cache, "id") : -1;
        DB_FreeResultSet(cache);
        return uniqueId;
    }
    return -1;
}

stock bool:SessionGroup_Exists(projectId, const name[])
    return SessionGroup_GetIdByName(projectId, name) != -1;
