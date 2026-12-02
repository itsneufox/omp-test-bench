// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/taskbar/components/events/buttons/rollback.inc

            // Includes

stock taskbar_buttons_rollback_OnPlayerTaskBarButton(playerid, E_TYPETASKBUTTON:type) {

    if(type != E_TYPETASKBUTTON_ROLLBACK)
        return Y_HOOKS_CONTINUE_RETURN_1;

    Undo_Perform(playerid);
    return Y_HOOKS_BREAK_RETURN_1;
}
