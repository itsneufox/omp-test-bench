/*
    !        neufox's OMP Test Bench: Menus Playground API
    *        Created by itsneufox

    ?        Description:
             The menus players made with /menucreate. Menus are global (one
             pool of 127 for the whole server), so a player owns at most
             MENU_MAX_PER_PLAYER and the playground at most MENU_MAX_TOTAL.
             The "selected" menu is the one the /menu commands change.
             They're destroyed when the owner leaves, types /menucleanup or /cleanup.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================
#define MENU_MAX_PER_PLAYER         (3)
#define MENU_MAX_TOTAL              (32)

// Menu items and titles longer than this aren't shown properly (docs: 31).
#define MENU_MAX_TEXT               (31)

// Where /menucreate puts a menu, and its column widths.
#define MENU_DEFAULT_X              (200.0)
#define MENU_DEFAULT_Y              (150.0)
#define MENU_DEFAULT_WIDTH1         (150.0)
#define MENU_DEFAULT_WIDTH2         (100.0)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================

// Who made each menu ID (MAX_MENUS = 128), or INVALID_PLAYER_ID.
static Menu_Owner[_:MAX_MENUS] = { INVALID_PLAYER_ID, ... };
static Menu:Menu_Selected[MAX_PLAYERS] = { INVALID_MENU, ... };
static Menu_Total;

static stock bool:Menu_IsPlayerIndex(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS;
}

static stock bool:Menu_IsIndex(const Menu:menuid)
{
    return 0 <= _:menuid < _:MAX_MENUS;
}

// ==============================================================================================================================================================
// Owned menus
// ==============================================================================================================================================================

// Who made the menu with /menucreate, or INVALID_PLAYER_ID.
stock Menu_GetOwner(const Menu:menuid)
{
    if (!Menu_IsIndex(menuid))
    {
        return INVALID_PLAYER_ID;
    }
    return Menu_Owner[_:menuid];
}

stock bool:Menu_IsOwned(const playerid, const Menu:menuid)
{
    return Menu_IsPlayerIndex(playerid) && Menu_GetOwner(menuid) == playerid;
}

// How many menus the player made.
stock Menu_GetCount(const playerid)
{
    new count;
    for (new i; i < _:MAX_MENUS; i++)
    {
        if (Menu_Owner[i] == playerid)
        {
            count++;
        }
    }
    return count;
}

// How many menus the playground holds (all players).
stock Menu_GetTotal()
{
    return Menu_Total;
}

stock Menu:Menu_GetSelected(const playerid)
{
    if (!Menu_IsPlayerIndex(playerid))
    {
        return INVALID_MENU;
    }
    return Menu_Selected[playerid];
}

// Selects one of the player's own menus. False if it isn't theirs.
stock bool:Menu_Select(const playerid, const Menu:menuid)
{
    if (!Menu_IsOwned(playerid, menuid))
    {
        return false;
    }
    Menu_Selected[playerid] = menuid;
    return true;
}

// The selected menu, or INVALID_MENU after telling the player they have none.
stock Menu:Menu_RequireSelected(const playerid)
{
    new const Menu:menuid = Menu_GetSelected(playerid);
    if (menuid == INVALID_MENU)
    {
        SendErrorMessage(playerid, "You have no menu selected. /menucreate makes one, /menuselect picks one.");
    }
    return menuid;
}

// Makes a menu with `columns` (1 or 2) and selects it. `title` is shown as it
// is (never used as a format). Returns its ID or INVALID_MENU.
stock Menu:Menu_Create(const playerid, const columns, const title[])
{
    if (!Menu_IsPlayerIndex(playerid) || !(1 <= columns <= 2) || Menu_Total >= MENU_MAX_TOTAL || Menu_GetCount(playerid) >= MENU_MAX_PER_PLAYER)
    {
        return INVALID_MENU;
    }
    new const Menu:menuid = CreateMenu("%s", columns, MENU_DEFAULT_X, MENU_DEFAULT_Y, MENU_DEFAULT_WIDTH1, columns == 2 ? MENU_DEFAULT_WIDTH2 : 0.0, title);
    if (!Menu_IsIndex(menuid) || !IsValidMenu(menuid))
    {
        return INVALID_MENU;
    }
    Menu_Owner[_:menuid] = playerid;
    Menu_Selected[playerid] = menuid;
    Menu_Total++;
    return menuid;
}

// Destroys one of the player's own menus. Another of theirs becomes selected.
stock bool:Menu_Destroy(const playerid, const Menu:menuid)
{
    if (!Menu_IsOwned(playerid, menuid))
    {
        return false;
    }
    if (GetPlayerMenu(playerid) == menuid)
    {
        HideMenuForPlayer(menuid, playerid);
    }
    DestroyMenu(menuid);
    Menu_Owner[_:menuid] = INVALID_PLAYER_ID;
    Menu_Total--;
    if (Menu_Selected[playerid] == menuid)
    {
        Menu_Selected[playerid] = INVALID_MENU;
        for (new i; i < _:MAX_MENUS; i++)
        {
            if (Menu_Owner[i] == playerid)
            {
                Menu_Selected[playerid] = Menu:i;
            }
        }
    }
    return true;
}

// Destroys every menu the player made.
stock Menu_ReleaseAll(const playerid)
{
    if (!Menu_IsPlayerIndex(playerid))
    {
        return 0;
    }
    for (new i; i < _:MAX_MENUS; i++)
    {
        if (Menu_Owner[i] == playerid)
        {
            Menu_Destroy(playerid, Menu:i);
        }
    }
    Menu_Selected[playerid] = INVALID_MENU;
    return 1;
}
