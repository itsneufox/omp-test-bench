// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/taskbar/taskbar.inc

            // Includes

stock taskbar_taskbar_OnUserLogin(playerid) {

    TaskBar_Create(playerid);
    return Y_HOOKS_CONTINUE_RETURN_1;
}

stock taskbar_taskbar_OnUserLogout(playerid) {

    TaskBar_Reset(playerid);
    return Y_HOOKS_CONTINUE_RETURN_1;
}


/*

                    .oooooo.   ooooo        ooooo   .oooooo.   oooo    oooo  .oooooo..o
                    d8P'  `Y8b  `888'        `888'  d8P'  `Y8b  `888   .8P'  d8P'    `Y8
                    888           888          888  888           888  d8'    Y88bo.
                    888           888          888  888           88888[       `"Y8888o.
                    888           888          888  888           888`88b.         `"Y88b
                    `88b    ooo   888       o  888  `88b    ooo   888  `88b.  oo     .d8P
                    `Y8bood8P'  o888ooooood8 o888o  `Y8bood8P'  o888o  o888o 8""88888P'

*/

PlayerTextDrawClick:TaskBar_Buttons(playerid, E_TYPETASKBUTTON:type) {

    if(Dialog_Created(playerid)) return;
    if(!TaskBarButton_Enabled(playerid, type)) return;
    if(!TaskBarButton_IsDisplayed(playerid, type)) return;

    TdsEvent_OnPlayerTaskBarButton(playerid, type);
}



/*

                    .oooooo..o ooooooooooooo   .oooooo.     .oooooo.   oooo    oooo  .oooooo..o
                    d8P'    `Y8 8'   888   `8  d8P'  `Y8b   d8P'  `Y8b  `888   .8P'  d8P'    `Y8
                    Y88bo.           888      888      888 888           888  d8'    Y88bo.
                    `"Y8888o.       888      888      888 888           88888[       `"Y8888o.
                        `"Y88b      888      888      888 888           888`88b.         `"Y88b
                    oo     .d8P      888      `88b    d88' `88b    ooo   888  `88b.  oo     .d8P
                    8""88888P'      o888o      `Y8bood8P'   `Y8bood8P'  o888o  o888o 8""88888P'

*/

stock TaskBar_Create(playerid) {
    TaskBarView_Create(playerid);
    TaskBarEventSettings_SetMax(playerid, 413);
    TaskBar_Cursor(playerid, true);
}

// Port: the taskbar's player textdraws are destroyed when the player leaves the studio.
stock TaskBar_Destroy(playerid) {
    if(TaskBarKey_Enabled(playerid))
        TaskBarKey_Set(playerid, E_TYPEKEY_DISABLED);
    TaskBarView_Destroy(playerid);
    TaskBar_Cursor(playerid, false);
}

stock TaskBar_Cursor(playerid, bool:status) {

    if(status)
        SelectTextDraw(playerid, TEXTDRAW_HOVER);
    else
        CancelSelectTextDraw(playerid);

    e_TaskBar[playerid][E_TASKBAR_CURSOR] = status;
}

stock bool:TaskBar_GetCursor(playerid)
    return e_TaskBar[playerid][E_TASKBAR_CURSOR];

stock TaskBar_CursorToggle(playerid)
    TaskBar_Cursor(playerid, !TaskBar_GetCursor(playerid));

static stock TaskBar_Reset(playerid) {

    SessionPlayer_ResetLocalGroup(playerid);

    static const e_Clear[E_TASKBAR];
    e_TaskBar[playerid] = e_Clear;
}
