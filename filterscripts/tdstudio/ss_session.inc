// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/session/session.inc
/*
    Port: joining and leaving sessions.

    Upstream had one session for the whole server: opening a project loaded
    it for everyone and closing it closed it for everyone. Here opening a
    project joins the session that already has it open, or loads it into a
    free session slot. Leaving only takes that player out; the last one out
    unloads the session and destroys everything it had created.
*/

// Opens (or joins) project uniqueId for playerid. Returns the session or -1.
stock Session_Open(playerid, uniqueId) {

    new session = Session_FindByProject(uniqueId);
    if(session != -1 && Studio_GetSession(playerid) == session)
        return session;

    if(Studio_GetSession(playerid) != -1)
        Session_Leave(playerid);

    if(session == -1) {
        session = Session_FindFree();
        if(session == -1) {
            SendLang(playerid, -1, E_LANG_ERR_NO_SESSION_SLOT, TDS_MAX_SESSIONS);
            return -1;
        }

        if(!Session_Create(session, uniqueId)) {
            static const e_Clear[E_SESSION];
            e_Session[session] = e_Clear;
            SendLang(playerid, -1, E_LANG_ERR_NO_PROJECT);
            return -1;
        }
    }
    else {
        new name[MAX_PLAYER_NAME + 1];
        GetPlayerName(playerid, name, sizeof name);
        Session_LoopMembers(i, session)
            SendLang(i, -1, E_LANG_MSG_SESSION_JOINED, name);
    }

    Studio_SetSession(playerid, session);
    SessionPlayer_ResetLocalGroup(playerid);
    Render_AllForPlayer(playerid);
    TaskBarEventUpdate_Buttons(playerid);
    return session;
}

stock Session_Leave(playerid) {

    new session = Studio_GetSession(playerid);
    if(session == -1)
        return;

    if(TaskBarKey_Enabled(playerid))
        TaskBarKey_Set(playerid, E_TYPEKEY_DISABLED);

    TaskBarTextDraw_UnSelect(playerid);
    SessionPlayer_ResetLocalGroup(playerid);
    Render_DestroyAllForPlayer(playerid);
    Studio_SetSession(playerid, -1);

    if(Session_MemberCount(session) == 0) {
        Session_Destroy(session);
    }
    else {
        new name[MAX_PLAYER_NAME + 1];
        GetPlayerName(playerid, name, sizeof name);
        Session_LoopMembers(i, session)
            SendLang(i, -1, E_LANG_MSG_SESSION_LEFT, name);
    }

    if(Studio_IsIn(playerid))
        TaskBarEventUpdate_Buttons(playerid);
}
