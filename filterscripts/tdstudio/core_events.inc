/*
    Textdraw Studio port: event dispatch.

    Upstream spread each callback over many files with y_hooks
    ("hook OnUserLogin(playerid)" in a dozen places). The port turned every
    hook into a stock named after its file (<file>_<callback>) and calls
    them here, in upstream's include order. A hook returning
    Y_HOOKS_BREAK_RETURN_1 stops the rest, as in y_hooks.

    OnUserLogin/OnUserLogout were upstream's connect/disconnect events (the
    whole server was the studio); here they are entering and leaving the
    studio (Studio_Enter / Studio_Leave).
*/

stock TdsEvent_OnUserLogin(playerid)
{
    taskbar_taskbar_OnUserLogin(playerid);      // creates the taskbar first
    taskbar_textdraw_OnUserLogin(playerid);
    taskbar_moviment_OnUserLogin(playerid);
    taskbar_update_OnUserLogin(playerid);
}

stock TdsEvent_OnUserLogout(playerid)
{
    taskbar_textdraw_OnUserLogout(playerid);
    taskbar_key_OnUserLogout(playerid);
    taskbar_message_OnUserLogout(playerid);
    taskbar_buttons_list_OnUserLogout(playerid);
    taskbar_buttons_trash_OnUserLogout(playerid);
    taskbar_buttons_settings_OnUserLogout(playerid);
    taskbar_moviment_OnUserLogout(playerid);
    taskbar_taskbar_OnUserLogout(playerid);
    session_textdraw_textdrawColorPick_OnUserLogout(playerid);
    spriteBrowser_spriteBrowser_OnUserLogout(playerid);
}

stock TdsEvent_OnPlayerTaskBarDrawSelected(playerid)
{
    taskbar_update_OnPlayerTaskBarDrawSelected(playerid);
}

stock TdsEvent_OnPlayerTaskBarDrawUnSelected(playerid)
{
    taskbar_moviment_OnPlayerTaskBarDrawUnSelected(playerid);
    taskbar_update_OnPlayerTaskBarDrawUnSelected(playerid);
}

#define TDS_BUTTON_HOOK(%0) if (%0_OnPlayerTaskBarButton(playerid, type) == Y_HOOKS_BREAK_RETURN_1) return

stock TdsEvent_OnPlayerTaskBarButton(playerid, E_TYPETASKBUTTON:type)
{
    // Buttons that act on an element need one selected; another member may
    // have deleted it since the taskbar was last refreshed.
    // Everything but the project and settings buttons needs an open project.
    if ((type != E_TYPETASKBUTTON_PROJECT && type != E_TYPETASKBUTTON_CONFIG && !Session_Has(Studio_GetSession(playerid)))
        || (type > E_TYPETASKBUTTON_CREATE && type != E_TYPETASKBUTTON_ROLLBACK && !SessionTextDrawData_Has(TaskBarTextDraw_GetSelected(playerid))))
    {
        TaskBarEventUpdate_Buttons(playerid);
        return;
    }

    TDS_BUTTON_HOOK(taskbar_buttons_projects_management);
    TDS_BUTTON_HOOK(taskbar_buttons_list);
    TDS_BUTTON_HOOK(taskbar_buttons_position_and_size);
    TDS_BUTTON_HOOK(taskbar_buttons_create);
    TDS_BUTTON_HOOK(taskbar_buttons_delete);
    TDS_BUTTON_HOOK(taskbar_buttons_trash);
    TDS_BUTTON_HOOK(taskbar_buttons_rollback);
    TDS_BUTTON_HOOK(taskbar_buttons_mode);
    TDS_BUTTON_HOOK(taskbar_buttons_font);
    TDS_BUTTON_HOOK(taskbar_buttons_text);
    TDS_BUTTON_HOOK(taskbar_buttons_align);
    TDS_BUTTON_HOOK(taskbar_buttons_proportion);
    TDS_BUTTON_HOOK(taskbar_buttons_box);
    TDS_BUTTON_HOOK(taskbar_buttons_selectable);
    TDS_BUTTON_HOOK(taskbar_buttons_colors);
    TDS_BUTTON_HOOK(taskbar_buttons_copy);
    TDS_BUTTON_HOOK(taskbar_buttons_outline);
    TDS_BUTTON_HOOK(taskbar_buttons_shadow);
    TDS_BUTTON_HOOK(taskbar_buttons_model);
    TDS_BUTTON_HOOK(taskbar_buttons_groups);
    TDS_BUTTON_HOOK(taskbar_buttons_settings);
    TDS_BUTTON_HOOK(session_textdraw_circleConfig);
}

// OnPlayerClickTextDraw (only INVALID_TEXT_DRAW matters: the studio has no
// global textdraws). Returns true when the click was handled here.
stock bool:TdsEvent_OnPlayerClickTextDraw(playerid, Text:clickedid)
    return libs_textdraws_interaction_OnPlayerClickTextDraw(playerid, clickedid) == Y_HOOKS_BREAK_RETURN_1;

stock bool:TdsEvent_OnPlayerClickPlayerTD(playerid, PlayerText:playertextid)
{
    // Clicks are ignored while a dialog is open or the cursor is off
    if (libs_textdraws_interaction_OnPlayerClickPlayerTD(playerid) == Y_HOOKS_BREAK_RETURN_1)
        return true;

    // Taskbar / sprite browser
    if (Click_Handle(playerid, playertextid))
        return true;

    // Port: a selectable element of the design selects it
    new index = Render_FindElement(playerid, playertextid);
    if (index == -1)
        return false;

    TaskBarTextDraw_Select(playerid, index);
    if (SessionCircle_IsCircle(index))
        SessionCircle_ShowConfig(playerid);
    return true;
}
