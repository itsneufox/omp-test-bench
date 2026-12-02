// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/session/components/events/groups/draws.inc

            // Definers
static const        MAX_GROUP_ITEMS_VIEW = 20;

static enum {
    E_INTERACTION_ADD_PAGE = -999,
    E_INTERACTION_REMOVE_PAGE,
    E_INTERACTION_NEXT,
    E_INTERACTION_PREVIOUS
};

static enum E_DATA {
    E_DATA_PAGE,
    E_DATA_PAGES,
    E_DATA_INDEX_GROUP
};

static
    e_Data[MAX_PLAYERS][E_DATA]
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

stock SessionEventGroupDraws_Show(playerid, indexGroup) {

    e_Data[playerid][E_DATA_INDEX_GROUP] = indexGroup;
    SessionEventGroupDraws_SetPages(playerid, Util_GetPages(SessionTextDraw_GetCount(Studio_GetSession(playerid)), MAX_GROUP_ITEMS_VIEW));
    SessionEventGroupDraws_Page(playerid, 0);
}

// Port: rows come from memory; the value of each row is the element index.
static stock SessionEventGroupDraws_Page(playerid, page) {

    new pages = SessionEventGroupDraws_GetPages(playerid);

    if(page >= pages) page = pages - 1;
    if(page < 0 || pages <= 0) page = 0;

    SessionEventGroupDraws_SetPage(playerid, page);

    DialogMod_Reset(playerid);
    DialogMod_Add(playerid, L(playerid, E_LANG_GRP_HDR_ID));

    if(pages > 1 && page < (pages - 1)) DialogMod_Add(playerid, ">>", E_INTERACTION_NEXT);
    if(page) DialogMod_Add(playerid, "<<", E_INTERACTION_PREVIOUS);

    new
        string[TDS_TEXT_SIZE],
        indexGroup = SessionEventGroupDraws_GetIndexGroup(playerid),
        row = 0
    ;

    if(SessionTextDraw_GetCount(Studio_GetSession(playerid))) {
        DialogMod_Add(playerid, L(playerid, E_LANG_OPT_SEL_PAGE), E_INTERACTION_ADD_PAGE);
        DialogMod_Add(playerid, L(playerid, E_LANG_OPT_DESEL_PAGE), E_INTERACTION_REMOVE_PAGE);
    }

    SessionDraws_Loop(indexDraw, Studio_GetSession(playerid))
    {
        if(row++ < page * MAX_GROUP_ITEMS_VIEW)
            continue;
        if(row > (page + 1) * MAX_GROUP_ITEMS_VIEW)
            break;

        string[0] = EOS;
        SessionTextDrawData_GetString(indexDraw, string);
        Util_CutString(string, 24);
        DialogMod_Add(playerid, "%d\t%s%s", indexDraw, Session_LocalDraw(indexDraw), SessionGroup_HasDrawId(indexGroup, indexDraw) ? "{"#HEX_DEFAULT"}" : "{CCCCCC}", string);
    }

    DialogMod_Create(playerid, DIALOG_STYLE_TABLIST_HEADERS, L(playerid, E_LANG_TDRAWS_TITLE), L(playerid, E_LANG_BTN_ADD), L(playerid, E_LANG_BTN_PREVIOUS), "D_GROUP_DRAWLIST");
}

static stock SessionEventGroupDraw_Status(playerid, bool:status) {

    new
        page = SessionEventGroupDraws_GetPage(playerid),
        indexGroup = SessionEventGroupDraws_GetIndexGroup(playerid),
        row = 0
    ;

    SessionDraws_Loop(indexDraw, Studio_GetSession(playerid))
    {
        if(row++ < page * MAX_GROUP_ITEMS_VIEW)
            continue;
        if(row > (page + 1) * MAX_GROUP_ITEMS_VIEW)
            break;

        if(status)
            SessionGroup_AddDraw(indexGroup, indexDraw);
        else
            SessionGroup_RemoveDraw(indexGroup, indexDraw);
    }

    SessionEventGroupDraws_SamePage(playerid);
}

static stock SessionEventGroupDraws_SetPage(playerid, value)
    e_Data[playerid][E_DATA_PAGE] = value;

static stock SessionEventGroupDraws_SetPages(playerid, value)
    e_Data[playerid][E_DATA_PAGES] = value;

static stock SessionEventGroupDraws_GetPage(playerid)
    return e_Data[playerid][E_DATA_PAGE];

static stock SessionEventGroupDraws_GetPages(playerid)
    return e_Data[playerid][E_DATA_PAGES];

static stock SessionEventGroupDraws_GetIndexGroup(playerid)
    return e_Data[playerid][E_DATA_INDEX_GROUP];

static stock SessionEventGroupDraws_SamePage(playerid)
    SessionEventGroupDraws_Page(playerid, SessionEventGroupDraws_GetPage(playerid));



/*

                    oooooooooo.   ooooo       .o.       ooooo          .oooooo.     .oooooo.     .oooooo..o
                    `888'   `Y8b  `888'      .888.      `888'         d8P'  `Y8b   d8P'  `Y8b   d8P'    `Y8
                    888      888  888      .8"888.      888         888      888 888           Y88bo.
                    888      888  888     .8' `888.     888         888      888 888            `"Y8888o.
                    888      888  888    .88ooo8888.    888         888      888 888     ooooo      `"Y88b
                    888     d88'  888   .8'     `888.   888       o `88b    d88' `88.    .88'  oo     .d8P
                    o888bood8P'   o888o o88o     o8888o o888ooooood8  `Y8bood8P'   `Y8bood8P'   8""88888P'

                                                    .o8
                                                    "888
                    ooo. .oo.  .oo.    .ooooo.   .oooo888
                    `888P"Y88bP"Y88b  d88' `88b d88' `888
                    888   888   888  888   888 888   888
                    888   888   888  888   888 888   888
                    o888o o888o o888o `Y8bod8P' `Y8bod88P"

*/

DialogMod:D_GROUP_DRAWLIST(playerid, response, inputtext[], params) {

    if(response) {

        switch(params) {
            case -1: SessionEventGroupDraws_SamePage(playerid);
            case E_INTERACTION_NEXT: SessionEventGroupDraws_Page(playerid, SessionEventGroupDraws_GetPage(playerid) + 1);
            case E_INTERACTION_PREVIOUS: SessionEventGroupDraws_Page(playerid, SessionEventGroupDraws_GetPage(playerid) - 1);
            case E_INTERACTION_ADD_PAGE: SessionEventGroupDraw_Status(playerid, true);
            case E_INTERACTION_REMOVE_PAGE: SessionEventGroupDraw_Status(playerid, false);
            default:
            {
                new indexGroup = SessionEventGroupDraws_GetIndexGroup(playerid);

                if(SessionGroup_HasDrawId(indexGroup, params))
                    SessionGroup_RemoveDraw(indexGroup, params);
                else
                    SessionGroup_AddDraw(indexGroup, params);

                SessionEventGroupDraws_SamePage(playerid);
            }
        }
        return true;
    }

    SessionEventGroupItem_SamePage(playerid);
    return true;
}