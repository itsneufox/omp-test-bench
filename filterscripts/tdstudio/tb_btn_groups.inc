// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/taskbar/components/events/buttons/groups.inc

            // Includes

stock taskbar_buttons_groups_OnPlayerTaskBarButton(playerid, E_TYPETASKBUTTON:type) {

    if(type != E_TYPETASKBUTTON_GROUP)
        return Y_HOOKS_CONTINUE_RETURN_1;

    SessionPlayer_OpenListGroups(playerid);
    return Y_HOOKS_BREAK_RETURN_1;
}