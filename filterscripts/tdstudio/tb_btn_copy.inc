// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/taskbar/components/events/buttons/copy.inc

            // Includes

stock taskbar_buttons_copy_OnPlayerTaskBarButton(playerid, E_TYPETASKBUTTON:type) {

    if(type != E_TYPETASKBUTTON_COPY)
        return Y_HOOKS_CONTINUE_RETURN_1;

    Dialog_Show(playerid, D_TASKCOPY, DIALOG_STYLE_MSGBOX, L(playerid, E_LANG_COPY), L(playerid, E_LANG_COPY_BODY), L(playerid, E_LANG_BTN_YES), L(playerid, E_LANG_BTN_CANCEL));
    return Y_HOOKS_BREAK_RETURN_1;
}



/*

                    oooooooooo.   ooooo       .o.       ooooo          .oooooo.     .oooooo.     .oooooo..o
                    `888'   `Y8b  `888'      .888.      `888'         d8P'  `Y8b   d8P'  `Y8b   d8P'    `Y8
                    888      888  888      .8"888.      888         888      888 888           Y88bo.
                    888      888  888     .8' `888.     888         888      888 888            `"Y8888o.
                    888      888  888    .88ooo8888.    888         888      888 888     ooooo      `"Y88b
                    888     d88'  888   .8'     `888.   888       o `88b    d88' `88.    .88'  oo     .d8P
                    o888bood8P'   o888o o88o     o8888o o888ooooood8  `Y8bood8P'   `Y8bood8P'   8""88888P'

*/

Dialog:D_TASKCOPY(playerid, response, listitem) {

    if(response) {
        new
            currentIndex = TaskBarTextDraw_GetSelected(playerid),
            index = SessionTextDrawData_Copy(currentIndex)
        ;

        if(index == -1)
            return SendLang(playerid, -1, E_LANG_ERR_ELEMENT_LIMIT, TDS_MAX_ELEMENTS, TDS_MAX_PIECES);

        TaskBarTextDraw_Select(playerid, index);
        SendLang(playerid, -1, E_LANG_MSG_TD_COPIED);
    }
    return true;
}