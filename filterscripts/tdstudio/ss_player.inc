// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/session/components/functions/player/player.inc

static enum E_DATA {
    E_DATA_MAX_INDEX,
    E_DATA_INDEX,
    E_DATA_NEW_INDEX
};

static e_Data[MAX_PLAYERS][E_DATA];



/*

                    .oooooo..o ooooooooooooo   .oooooo.     .oooooo.   oooo    oooo  .oooooo..o
                    d8P'    `Y8 8'   888   `8  d8P'  `Y8b   d8P'  `Y8b  `888   .8P'  d8P'    `Y8
                    Y88bo.           888      888      888 888           888  d8'    Y88bo.
                    `"Y8888o.       888      888      888 888           88888[       `"Y8888o.
                        `"Y88b      888      888      888 888           888`88b.         `"Y88b
                    oo     .d8P      888      `88b    d88' `88b    ooo   888  `88b.  oo     .d8P
                    8""88888P'      o888o      `Y8bood8P'   `Y8bood8P'  o888o  o888o 8""88888P'

*/

// Port: the multiple selection is kept per editor slot, by local index.
// Loop over it with:  SessionPlayer_Loop(i, playerid) { ... }
#define SessionPlayer_Loop(%0,%1) \
    for (new %0 = SessionPlayer_Next(%1, ITER_NONE); %0 != ITER_NONE; %0 = SessionPlayer_Next(%1, %0))

// Next selected element after `after` (ITER_NONE: from the start).
stock SessionPlayer_Next(playerid, after) {
    new session = Studio_GetSession(playerid);
    if(session == -1)
        return ITER_NONE;

    for(new i = (after == ITER_NONE ? Session_DrawBase(session) : after + 1); i < Session_DrawBase(session) + TDS_MAX_ELEMENTS; i++)
        if(SessionPlayer_Has(playerid, i))
            return i;
    return ITER_NONE;
}

stock SessionPlayer_AddDraw(playerid, indexDraw) {
    new slot = Studio_Slot(playerid);
    if(slot != -1 && Studio_GetSession(playerid) == Session_OfDraw(indexDraw) && SessionTextDrawData_Has(indexDraw))
        SessionPlayersGroups[slot][Session_LocalDraw(indexDraw)] = true;
}

stock SessionPlayer_RemoveDraw(playerid, indexDraw) {
    new slot = Studio_Slot(playerid);
    if(slot != -1 && 0 <= indexDraw < MAX_TEXTDRAWS_STUDIO)
        SessionPlayersGroups[slot][Session_LocalDraw(indexDraw)] = false;
}

stock bool:SessionPlayer_HasAny(playerid) {
    SessionPlayer_Loop(i, playerid)
        return true;
    return false;
}

stock bool:SessionPlayer_Has(playerid, indexDraw) {
    new slot = Studio_Slot(playerid);
    if(slot == -1 || indexDraw < 0 || indexDraw >= MAX_TEXTDRAWS_STUDIO || Studio_GetSession(playerid) != Session_OfDraw(indexDraw))
        return false;
    return SessionPlayersGroups[slot][Session_LocalDraw(indexDraw)];
}

stock SessionPlayer_OpenListGroups(playerid)
    SessionEventGroupList_Show(playerid, "OPEN_PROJECT");

stock SessionPlayer_AddWithSelected(playerid)
    SessionEventGroupList_Show(playerid, "SET_SELECTED_ON_GROUP");

stock SessionPlayer_ResetLocalGroup(playerid) {
    new slot = Studio_Slot(playerid);
    if(slot == -1)
        return;
    for(new i = 0; i < TDS_MAX_ELEMENTS; i++)
        SessionPlayersGroups[slot][i] = false;
}

stock SessionPlayer_SelectAll(playerid) {

    SessionDraws_Loop(i, Studio_GetSession(playerid))
        SessionPlayer_AddDraw(playerid, i);
}

stock SessionPlayer_DestroyAll(playerid) {

    new session = Studio_GetSession(playerid);
    Undo_Begin(session);

    SessionPlayer_Loop(i, playerid)
        SessionTextDrawData_Destroy(i);

    Undo_End(session);
}

stock SessionPlayer_CloneAll(playerid, bool:choose = false) {

    new
        index,
        bool:tempGroups[TDS_MAX_ELEMENTS],
        session = Studio_GetSession(playerid)
    ;

    Undo_Begin(session);

    SessionPlayer_Loop(i, playerid) {
        // copies land in free slots, which the loop may reach later: skip them
        if(tempGroups[Session_LocalDraw(i)])
            continue;

        index = SessionTextDrawData_Copy(i);
        if(index == -1)
            break;

        if(choose) {
            SessionPlayer_RemoveDraw(playerid, i);
            tempGroups[Session_LocalDraw(index)] = true;
        }
    }

    Undo_End(session);

    if(choose) {
        for(new i = 0; i < TDS_MAX_ELEMENTS; i++)
            if(tempGroups[i])
                SessionPlayer_AddDraw(playerid, Session_DrawBase(session) + i);
    }
}

stock SessionPlayer_MoveIndexInit(playerid, index) {

    e_Data[playerid][E_DATA_MAX_INDEX] = SessionTextDraw_GetLast(Session_OfDraw(index));
    e_Data[playerid][E_DATA_INDEX] = index;

    SessionPlayer_SetNextIndex(playerid, index);
    TaskBarKey_Set(playerid, E_TYPEKEY_MOVE_INDEX);
}

stock SessionPlayer_MoveIndex(playerid) {

    new
        indexDraw = SessionPlayer_GetIndex(playerid),
        newIndexToMove = SessionPlayer_GetNextIndex(playerid)
    ;

    if(indexDraw == newIndexToMove) return;
    SessionTextDrawData_SetIndex(indexDraw, newIndexToMove);
}

stock SessionPlayer_GetMaxIndex(playerid)
    return e_Data[playerid][E_DATA_MAX_INDEX];

stock SessionPlayer_GetNextIndex(playerid)
    return e_Data[playerid][E_DATA_NEW_INDEX];

stock SessionPlayer_GetIndex(playerid)
    return e_Data[playerid][E_DATA_INDEX];

stock SessionPlayer_SetNextIndex(playerid, index)
    e_Data[playerid][E_DATA_NEW_INDEX] = index;



/*

                    .oooooo.    ooooooooo.     .oooooo.   ooooo     ooo ooooooooo.
                    d8P'  `Y8b   `888   `Y88.  d8P'  `Y8b  `888'     `8' `888   `Y88.
                    888            888   .d88' 888      888  888       8   888   .d88'
                    888            888ooo88P'  888      888  888       8   888ooo88P'
                    888     ooooo  888`88b.    888      888  888       8   888
                    `88.    .88'   888  `88b.  `88b    d88'  `88.    .8'   888
                    `Y8bood8P'   o888o  o888o  `Y8bood8P'     `YbodP'    o888o

*/

Group:OPEN_PROJECT(playerid, indexGroup)
    SessionEventGroupItem_Show(playerid, indexGroup);

Group:SET_SELECTED_ON_GROUP(playerid, indexGroup) {

    SessionPlayer_Loop(i, playerid) {
        if(SessionGroup_HasDrawId(indexGroup, i))
            continue;

        SessionGroup_AddDraw(indexGroup, i);
    }

    SessionEventGroupItem_Show(playerid, indexGroup);
}