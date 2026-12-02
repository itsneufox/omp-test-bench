// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/session/components/functions/textdraw/textdraw.inc



/*

                    .oooooo..o ooooooooooooo   .oooooo.     .oooooo.   oooo    oooo  .oooooo..o
                    d8P'    `Y8 8'   888   `8  d8P'  `Y8b   d8P'  `Y8b  `888   .8P'  d8P'    `Y8
                    Y88bo.           888      888      888 888           888  d8'    Y88bo.
                    `"Y8888o.       888      888      888 888           88888[       `"Y8888o.
                        `"Y88b      888      888      888 888           888`88b.         `"Y88b
                    oo     .d8P      888      `88b    d88' `88b    ooo   888  `88b.  oo     .d8P
                    8""88888P'      o888o      `Y8bood8P'   `Y8bood8P'  o888o  o888o 8""88888P'

*/

// Port: upstream created the global textdraw here and applied every
// property to it. The data is already loaded; render.inc builds each
// member's player textdraws from it.
stock SessionTextDraw_Create(index) {

    if(SessionRounded_IsRounded(index)) {
        new Float:size[2];
        SessionTextDrawData_GetSize(index, size[0], size[1]);
        if(size[0] < ROUNDED_MIN_SIZE) e_SessionDraw[index][E_SESSIONDRAW_SIZE][0] = ROUNDED_MIN_SIZE;
        if(size[1] < ROUNDED_MIN_SIZE) e_SessionDraw[index][E_SESSIONDRAW_SIZE][1] = ROUNDED_MIN_SIZE;
    }

    SessionTextDrawData_Show(index);
}

stock SessionTextDraw_Destroy(index, bool:resetHeader = true) {

    Render_DestroyElement(index);

    new session = Session_OfDraw(index);
    e_Session[session][E_SESSION_PIECES] -= e_SessionDraw[index][E_SESSIONDRAW_PIECES];
    e_SessionDraw[index][E_SESSIONDRAW_PIECES] = 0;

    if(resetHeader) {

        Session_LoopMembers(i, session) {
            if(TaskBarTextDraw_GetSelected(i) == index)
                TaskBarTextDraw_UnSelect(i);
            SessionPlayer_RemoveDraw(i, index);
        }

        SessionGroup_RemoveAllByDrawIndex(index, false);

        static const e_Clear[E_SESSIONDRAW];
        e_SessionDraw[index] = e_Clear;
    }
}

stock SessionTextDraw_DestroyAll(session) {

    SessionDraws_Loop(i, session)
        SessionTextDraw_Destroy(i);

    Session_LoopMembers(i, session)
        TaskBarEventUpdate_Buttons(i);
}

// Members whose selected element is `index` get their taskbar icons refreshed.
stock SessionTextDraw_UpdateButton(index) {

    Session_LoopMembers(i, Session_OfDraw(index))
        if(TaskBarTextDraw_GetSelected(i) == index)
            TaskBarEventUpdate_Sprite(i, index);
}

stock SessionTextDraw_UpdateButtonAll(session) {

    Session_LoopMembers(i, session)
        TaskBarEventUpdate_Buttons(i);
}

stock SessionTextDraw_ShowAllForPlayer(playerid)
    Render_SetHidden(playerid, false);

stock SessionTextDraw_HideAllForPlayer(playerid)
    Render_SetHidden(playerid, true);

stock bool:SessionTextDraw_IsEmpty(session) {
    SessionDraws_Loop(i, session)
        return false;
    return true;
}

stock SessionTextDraw_GetFree(session) {
    if(!Session_Has(session))
        return ITER_NONE;
    for(new i = Session_DrawBase(session); i < Session_DrawBase(session) + TDS_MAX_ELEMENTS; i++)
        if(!SessionTextDrawData_Has(i))
            return i;
    return ITER_NONE;
}

stock SessionTextDraw_First(session) {
    if(session < 0 || session >= TDS_MAX_SESSIONS)
        return ITER_NONE;
    for(new i = Session_DrawBase(session); i < Session_DrawBase(session) + TDS_MAX_ELEMENTS; i++)
        if(SessionTextDrawData_Has(i))
            return i;
    return ITER_NONE;
}

// Previous/next element in layer order, ITER_NONE at either end.
stock SessionTextDraw_GetPrevious(byIndex) {
    for(new i = byIndex - 1; i >= Session_DrawBase(Session_OfDraw(byIndex)); i--)
        if(SessionTextDrawData_Has(i))
            return i;
    return ITER_NONE;
}

stock SessionTextDraw_GetNext(byIndex) {
    for(new i = byIndex + 1; i < Session_DrawBase(Session_OfDraw(byIndex)) + TDS_MAX_ELEMENTS; i++)
        if(SessionTextDrawData_Has(i))
            return i;
    return ITER_NONE;
}

stock SessionTextDraw_GetCount(session) {
    new count = 0;
    SessionDraws_Loop(i, session)
        count++;
    return count;
}

stock SessionTextDraw_GetLast(session) {
    for(new i = Session_DrawBase(session) + TDS_MAX_ELEMENTS - 1; i >= Session_DrawBase(session); i--)
        if(SessionTextDrawData_Has(i))
            return i;
    return ITER_NONE;
}

stock SessionTextDraw_GetMax()
    return MAX_TEXTDRAWS_STUDIO;
