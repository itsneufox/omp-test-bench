/*
    !        neufox's OMP Test Bench: Menus Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp menu native as something you can try in game:
             build a menu step by step (/menucreate, /menuadd, /menuheader),
             show it, pick a row, disable rows, read it back, destroy it.
             /menuhelp lists the commands.
*/
// ==============================================================================================================================================================
#include "source/playground/menus/api"

#include <pp_hooks>

#include "source/playground/menus/commands"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    Menu_ReleaseAll(playerid);
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    Menu_ReleaseAll(playerid);
    return 0;
}

hook OnGameModeExit()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        Menu_ReleaseAll(playerid);
    }
    return 0;
}

hook OnPlayerSelectedMenuRow(playerid, row)
{
    new const Menu:menuid = GetPlayerMenu(playerid);
    if (Menu_IsOwned(playerid, menuid))
    {
        new item[MENU_MAX_TEXT + 1];
        GetMenuItem(menuid, 0, row, item);
        SendInfoMessage(playerid, "You picked row %d (\"%s\") of menu %d.", row, item, _:menuid);
    }
    return 0;
}

hook OnPlayerExitedMenu(playerid)
{
    new const Menu:menuid = GetPlayerMenu(playerid);
    if (Menu_IsOwned(playerid, menuid))
    {
        SendInfoMessage(playerid, "You closed menu %d.", _:menuid);
    }
    return 0;
}
