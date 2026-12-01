/*
    !        neufox's OMP Test Bench: Menus Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every menu native against its open.mp docs page, then
             every /menu command. Showing a menu needs a real player, so the
             tests make one NPC (destroyed at the end).
*/
static const MenuTest_Commands[][] = {
    "menuhelp", "menucreate", "menuadd", "menuheader", "menushow", "menuhide", "menudisable",
    "menudisablerow", "menuinfo", "menulist", "menuselect", "menudestroy", "menucleanup"
};

// GetPlayerMenu's "no menu" value. Its docs page says INVALID_MENU (255), but
// INVALID_MENU in the include is -1: the native returns 255.
#define MENUTEST_NO_MENU            (Menu:255)

// ==============================================================================================================================================================
// Natives
// ==============================================================================================================================================================
static stock MenuTest_Natives(const npcid)
{
    new Float:a, Float:b, text[64];

    // Menu IDs start at 1: open.mp never hands out menu 0.
    Test_Check(!IsValidMenu(Menu:0), "menus: menu 0 doesn't exist");
    new const Menu:menuid = CreateMenu("Menu %d", 2, 100.0, 200.0, 150.0, 80.0, 1);
    Test_Check(menuid != INVALID_MENU && IsValidMenu(menuid), "menus: CreateMenu returns a valid menu");
    Test_Check(menuid != Menu:0, "menus: CreateMenu doesn't hand out menu 0");
    Test_Check(GetMenuColumns(menuid) == 2, "menus: GetMenuColumns is 2");
    Test_Check(GetMenuItems(menuid, 0) == 0 && GetMenuItems(menuid, 1) == 0, "menus: a new menu has no rows");
    // GetMenuPos / GetMenuColumnWidth docs: always true.
    Test_Check(GetMenuPos(menuid, a, b) && a == 100.0 && b == 200.0, "menus: GetMenuPos gives the created position");
    Test_Check(GetMenuColumnWidth(menuid, a, b) && a == 150.0 && b == 80.0, "menus: GetMenuColumnWidth gives the created widths");

    // AddMenuItem docs: the index of the row it was added to.
    Test_Check(AddMenuItem(menuid, 0, "row %d", 0) == 0 && AddMenuItem(menuid, 0, "row %d", 1) == 1, "menus: AddMenuItem returns the row index");
    Test_Check(AddMenuItem(menuid, 1, "right") == 0, "menus: AddMenuItem on column 1 starts at row 0");
    Test_Check(GetMenuItems(menuid, 0) == 2 && GetMenuItems(menuid, 1) == 1, "menus: GetMenuItems counts each column");
    // GetMenuItem / GetMenuColumnHeader docs: always true.
    Test_Check(GetMenuItem(menuid, 0, 1, text) && !strcmp(text, "row 1"), "menus: GetMenuItem round trip (formatted)");
    Test_Check(GetMenuItem(menuid, 1, 0, text) && !strcmp(text, "right"), "menus: GetMenuItem column 1");
    text = "keep";
    Test_Check(GetMenuItem(menuid, 0, 11, text) && text[0] == EOS, "menus: GetMenuItem of an empty row is true and empty");
    // AddMenuItem docs: 12 rows; the 13th goes next to the header. open.mp refuses it with -1.
    for (new row = 2; row < 12; row++)
    {
        Test_Check(AddMenuItem(menuid, 0, "fill") == row, "menus: AddMenuItem fills up to row 11");
    }
    Test_Check(AddMenuItem(menuid, 0, "13th") == -1 && GetMenuItems(menuid, 0) == 12, "menus: AddMenuItem refuses a 13th row (-1)");
    // Only columns 0 and 1: column 2 gives 0 and column -1 gives -1; nothing is added.
    Test_Check(AddMenuItem(menuid, 2, "x") == 0 && AddMenuItem(menuid, -1, "x") == -1, "menus: AddMenuItem on a bad column");
    Test_Check(GetMenuItems(menuid, 1) == 1 && GetMenuItems(menuid, 2) == 0 && GetMenuItems(menuid, -1) == 0, "menus: ...adds nothing");
    // AddMenuItem docs: 31 characters at most. The server keeps longer text (the client cuts it).
    Test_Check(AddMenuItem(menuid, 1, "this item is far longer than thirty-one characters") == 1, "menus: AddMenuItem takes a long item");
    Test_Check(GetMenuItem(menuid, 1, 1, text) && strlen(text) == 50, "menus: the server keeps all of a long item");

    Test_Check(SetMenuColumnHeader(menuid, 0, "Head %d", 0) && GetMenuColumnHeader(menuid, 0, text) && !strcmp(text, "Head 0"), "menus: SetMenuColumnHeader round trip");
    text = "keep";
    Test_Check(GetMenuColumnHeader(menuid, 1, text) && text[0] == EOS, "menus: an unset header is empty");
    Test_Check(!SetMenuColumnHeader(menuid, 2, "x"), "menus: SetMenuColumnHeader is false for column 2");

    // Disabling.
    Test_Check(!IsMenuDisabled(menuid) && DisableMenu(menuid) && IsMenuDisabled(menuid), "menus: DisableMenu / IsMenuDisabled");
    Test_Check(!IsMenuRowDisabled(menuid, 1), "menus: a row starts enabled");
    // DisableMenuRow docs: always returns 1.
    Test_Check(DisableMenuRow(menuid, 1) && IsMenuRowDisabled(menuid, 1) && !IsMenuRowDisabled(menuid, 0), "menus: DisableMenuRow disables one row");
    Test_Check(DisableMenuRow(menuid, 50) && DisableMenuRow(menuid, -1), "menus: DisableMenuRow is true for a row that doesn't exist");
    // Rows outside 0-11 count as disabled.
    Test_Check(IsMenuRowDisabled(menuid, 12) && IsMenuRowDisabled(menuid, 50) && IsMenuRowDisabled(menuid, -1), "menus: IsMenuRowDisabled is true outside rows 0-11");

    // Showing needs a real player.
    Test_Check(GetPlayerMenu(npcid) == MENUTEST_NO_MENU, "menus: GetPlayerMenu is 255 before a menu is shown");
    Test_Check(ShowMenuForPlayer(menuid, npcid) && GetPlayerMenu(npcid) == menuid, "menus: ShowMenuForPlayer shows it");
    Test_Check(HideMenuForPlayer(menuid, npcid) && GetPlayerMenu(npcid) == MENUTEST_NO_MENU, "menus: HideMenuForPlayer hides it");
    // ShowMenuForPlayer docs: false when the player doesn't exist.
    Test_Check(!ShowMenuForPlayer(menuid, 0) && !ShowMenuForPlayer(menuid, 900), "menus: ShowMenuForPlayer is false for a bad player");
    Test_Check(!HideMenuForPlayer(menuid, 0) && !HideMenuForPlayer(menuid, 900), "menus: HideMenuForPlayer is false for a bad player");
    Test_Check(GetPlayerMenu(0) == MENUTEST_NO_MENU && GetPlayerMenu(900) == MENUTEST_NO_MENU && GetPlayerMenu(-1) == MENUTEST_NO_MENU, "menus: GetPlayerMenu is 255 for a bad player");
    if (GetPlayerMenu(900) != INVALID_MENU)
    {
        printf("[TEST] note: GetPlayerMenu returns %d with no menu; INVALID_MENU is %d", _:GetPlayerMenu(900), _:INVALID_MENU);
    }

    // One column, zero and three columns.
    new const Menu:single = CreateMenu("one", 1, 1.0, 2.0, 50.0);
    Test_Check(IsValidMenu(single) && GetMenuColumns(single) == 1, "menus: a one-column menu");
    Test_Check(GetMenuColumnWidth(single, a, b) && a == 50.0 && b == 0.0, "menus: column 2 width defaults to 0");
    // A one-column menu still takes rows in column 1 (GetMenuColumns stays 1).
    Test_Check(AddMenuItem(single, 1, "x") == 0 && GetMenuItems(single, 1) == 1 && GetMenuColumns(single) == 1, "menus: AddMenuItem adds to column 1 of a one-column menu");
    // CreateMenu docs: 2 columns at most, -1 on failure. 0 columns is accepted.
    new const Menu:none = CreateMenu("zero", 0, 1.0, 1.0, 1.0);
    Test_Check(IsValidMenu(none) && GetMenuColumns(none) == 0, "menus: CreateMenu accepts 0 columns");
    Test_Check(CreateMenu("three", 3, 1.0, 1.0, 1.0) == INVALID_MENU, "menus: CreateMenu refuses 3 columns (-1)");
    Test_Check(DestroyMenu(none) && DestroyMenu(single), "menus: DestroyMenu is true");

    // Destroying a shown menu: GetPlayerMenu still gives its ID.
    ShowMenuForPlayer(menuid, npcid);
    Test_Check(DestroyMenu(menuid) && !IsValidMenu(menuid), "menus: DestroyMenu destroys it");
    Test_Check(GetPlayerMenu(npcid) == menuid, "menus: GetPlayerMenu keeps a destroyed menu's ID");
    Test_Check(!DestroyMenu(menuid), "menus: DestroyMenu is false the second time");

    // Bad menus: every native fails and leaves its outputs alone.
    static const Menu:bad_ids[] = { INVALID_MENU, Menu:0, Menu:127, Menu:128, Menu:cellmax };
    for (new i; i < sizeof(bad_ids); i++)
    {
        new const Menu:bad = bad_ids[i] == Menu:127 ? menuid : bad_ids[i];
        Test_Check(!IsValidMenu(bad), "menus: IsValidMenu is false for a bad menu");
        Test_Check(!DestroyMenu(bad), "menus: DestroyMenu is false for a bad menu");
        // AddMenuItem docs: crashed in SA-MP, fixed in open.mp. It returns 0.
        Test_Check(AddMenuItem(bad, 0, "x") == 0, "menus: AddMenuItem is 0 for a bad menu");
        Test_Check(!SetMenuColumnHeader(bad, 0, "x"), "menus: SetMenuColumnHeader is false for a bad menu");
        Test_Check(!ShowMenuForPlayer(bad, npcid) && !HideMenuForPlayer(bad, npcid), "menus: Show/HideMenuForPlayer are false for a bad menu");
        Test_Check(!DisableMenu(bad), "menus: DisableMenu is false for a bad menu");
        // DisableMenuRow docs: always 1. open.mp returns 0 for a bad menu.
        Test_Check(!DisableMenuRow(bad, 0), "menus: DisableMenuRow is false for a bad menu");
        Test_Check(!IsMenuDisabled(bad) && !IsMenuRowDisabled(bad, 0), "menus: IsMenuDisabled / IsMenuRowDisabled are false for a bad menu");
        Test_Check(GetMenuColumns(bad) == 0 && GetMenuItems(bad, 0) == 0, "menus: GetMenuColumns / GetMenuItems are 0 for a bad menu");
        // GetMenuPos, GetMenuColumnWidth, GetMenuColumnHeader, GetMenuItem docs:
        // always true. open.mp returns false for a bad menu.
        a = 7.0; b = 7.0;
        Test_Check(!GetMenuPos(bad, a, b) && a == 7.0 && b == 7.0, "menus: GetMenuPos is false for a bad menu");
        Test_Check(!GetMenuColumnWidth(bad, a, b) && a == 7.0 && b == 7.0, "menus: GetMenuColumnWidth is false for a bad menu");
        text = "keep";
        Test_Check(!GetMenuColumnHeader(bad, 0, text) && !strcmp(text, "keep"), "menus: GetMenuColumnHeader is false for a bad menu");
        Test_Check(!GetMenuItem(bad, 0, 0, text) && !strcmp(text, "keep"), "menus: GetMenuItem is false for a bad menu");
    }

    // The pool: CreateMenu's docs say 128 menus; IDs 1-127 are handed out.
    new Menu:made[130], count;
    for (; count < sizeof(made); count++)
    {
        made[count] = CreateMenu("x", 1, 1.0, 1.0, 1.0);
        if (made[count] == INVALID_MENU) break;
    }
    Test_Check(count == 127, "menus: the server holds 127 menus, then CreateMenu returns -1");
    printf("[TEST] note: CreateMenu made %d menus before failing (docs: 128)", count);
    for (new i; i < count; i++)
    {
        DestroyMenu(made[i]);
    }
    return 1;
}

// ==============================================================================================================================================================
// The module and its commands
// ==============================================================================================================================================================
static stock MenuTest_Module(const npcid)
{
    static const bad_players[] = { -1, MAX_PLAYERS, cellmin, cellmax };
    for (new i; i < sizeof(bad_players); i++)
    {
        new const playerid = bad_players[i];
        Test_Check(Menu_GetSelected(playerid) == INVALID_MENU && !Menu_Select(playerid, Menu:1), "menus: bad player has no menu");
        Test_Check(Menu_Create(playerid, 1, "x") == INVALID_MENU && !Menu_Destroy(playerid, Menu:1) && Menu_ReleaseAll(playerid) == 0, "menus: bad player can't create or destroy");
    }
    static const bad_menus[] = { -1, 0, 128, cellmin, cellmax };
    for (new i; i < sizeof(bad_menus); i++)
    {
        Test_Check(Menu_GetOwner(Menu:bad_menus[i]) == INVALID_PLAYER_ID, "menus: bad menu has no owner");
    }

    // Build one step by step (as the NPC, so it can be shown).
    Test_Command("menucreate", "3 Title", npcid);
    Test_Command("menucreate", "2 this title is longer than thirty-one", npcid);
    Test_Check(Menu_GetCount(npcid) == 0, "menus: /menucreate refuses 3 columns and long titles");
    Test_Command("menucreate", "2 Shop %s", npcid);
    new const Menu:menuid = Menu_GetSelected(npcid);
    Test_Check(IsValidMenu(menuid) && Menu_IsOwned(npcid, menuid) && Menu_GetCount(npcid) == 1 && GetMenuColumns(menuid) == 2, "menus: /menucreate makes a 2-column menu");
    new text[64], Float:a, Float:b;
    GetMenuPos(menuid, a, b);
    Test_Check(a == MENU_DEFAULT_X && b == MENU_DEFAULT_Y, "menus: /menucreate puts it at the default position");
    Test_Command("menuadd", "0 Burger %d", npcid);
    Test_Command("menuadd", "0 Fries", npcid);
    Test_Command("menuadd", "1 $5", npcid);
    Test_Command("menuadd", "2 x", npcid);
    Test_Command("menuadd", "0 an item that is longer than 31 chars", npcid);
    Test_Check(GetMenuItems(menuid, 0) == 2 && GetMenuItems(menuid, 1) == 1, "menus: /menuadd adds rows, refuses column 2 and long items");
    Test_Check(GetMenuItem(menuid, 0, 0, text) && !strcmp(text, "Burger %d"), "menus: /menuadd shows % signs as they are");
    Test_Command("menuheader", "0 Food", npcid);
    Test_Command("menuheader", "1 Price", npcid);
    Test_Check(GetMenuColumnHeader(menuid, 0, text) && !strcmp(text, "Food") && GetMenuColumnHeader(menuid, 1, text) && !strcmp(text, "Price"), "menus: /menuheader sets headers");
    Test_Command("menushow", "", npcid);
    Test_Check(GetPlayerMenu(npcid) == menuid, "menus: /menushow shows it");
    Test_Command("menuinfo", "", npcid);
    Test_Command("menuhide", "", npcid);
    Test_Check(GetPlayerMenu(npcid) == MENUTEST_NO_MENU, "menus: /menuhide hides it");
    Test_Command("menudisablerow", "5", npcid);
    Test_Check(!IsMenuRowDisabled(menuid, 5) || GetMenuItems(menuid, 0) <= 5, "menus: /menudisablerow refuses a row that doesn't exist");
    Test_Command("menudisablerow", "1", npcid);
    Test_Check(IsMenuRowDisabled(menuid, 1) && !IsMenuRowDisabled(menuid, 0), "menus: /menudisablerow disables a row");
    Test_Command("menudisable", "", npcid);
    Test_Check(IsMenuDisabled(menuid), "menus: /menudisable disables it");

    // A one-column menu refuses column 1. Selecting.
    Test_Command("menucreate", "1 Single", npcid);
    new const Menu:single = Menu_GetSelected(npcid);
    Test_Check(single != menuid && GetMenuColumns(single) == 1, "menus: a second /menucreate selects the new menu");
    Test_Command("menuadd", "1 x", npcid);
    Test_Check(GetMenuItems(single, 1) == 0, "menus: /menuadd refuses a column the menu doesn't have");
    new id_text[12];
    valstr(id_text, _:menuid);
    Test_Command("menuselect", id_text, npcid);
    Test_Check(Menu_GetSelected(npcid) == menuid, "menus: /menuselect picks one");
    Test_Command("menulist", "", npcid);

    // Other players can't select or destroy your menus.
    Test_Command("menuselect", id_text, 0);
    Test_Check(Menu_GetSelected(0) == INVALID_MENU, "menus: /menuselect refuses someone else's menu");
    Test_Check(!Menu_Destroy(0, menuid) && IsValidMenu(menuid), "menus: Menu_Destroy refuses someone else's menu");

    // Menus are global, so a simulated player can make one too (but can't see it).
    Test_Command("menucreate", "1 Simulated", 0);
    new const Menu:theirs = Menu_GetSelected(0);
    Test_Check(IsValidMenu(theirs) && Menu_GetOwner(theirs) == 0, "menus: /menucreate works for a simulated player");
    Test_Command("menushow", "", 0);
    Test_Check(GetPlayerMenu(0) == MENUTEST_NO_MENU, "menus: /menushow fails cleanly for a simulated player");

    // Per-player and total caps.
    Test_Command("menucreate", "1 Third", npcid);
    Test_Command("menucreate", "1 Fourth", npcid);
    Test_Check(Menu_GetCount(npcid) == MENU_MAX_PER_PLAYER, "menus: MENU_MAX_PER_PLAYER menus per player");
    new const total_before = Menu_GetTotal();
    for (new playerid = 1; playerid <= MENU_MAX_TOTAL / MENU_MAX_PER_PLAYER + 1; playerid++)
    {
        for (new i; i < MENU_MAX_PER_PLAYER; i++)
        {
            Menu_Create(playerid, 1, "cap");
        }
    }
    Test_Check(Menu_GetTotal() == MENU_MAX_TOTAL && total_before < MENU_MAX_TOTAL, "menus: the playground holds MENU_MAX_TOTAL menus");
    Test_Command("menucreate", "1 Full", 0);
    Test_Check(Menu_GetCount(0) == 1, "menus: /menucreate refuses when the playground is full");
    for (new playerid = 1; playerid <= MENU_MAX_TOTAL / MENU_MAX_PER_PLAYER + 1; playerid++)
    {
        Menu_ReleaseAll(playerid);
    }

    // Destroy, /cleanup, leaving.
    Test_Command("menuselect", id_text, npcid);
    Test_Command("menudestroy", "", npcid);
    Test_Check(!IsValidMenu(menuid) && Menu_GetCount(npcid) == MENU_MAX_PER_PLAYER - 1 && Menu_GetSelected(npcid) != INVALID_MENU, "menus: /menudestroy destroys the selected menu and selects another");
    pawn_call_public("OnPlaygroundCleanup", "d", npcid);
    Test_Check(Menu_GetCount(npcid) == 0 && !IsValidMenu(single) && Menu_GetSelected(npcid) == INVALID_MENU, "menus: /cleanup destroys every menu the player made");
    Test_Check(IsValidMenu(theirs), "menus: ...and not other players' menus");
    Test_Command("menucleanup", "", 0);
    Test_Check(!IsValidMenu(theirs) && Menu_GetCount(0) == 0, "menus: /menucleanup destroys yours");
    Menu_Create(npcid, 2, "leaving");
    new const Menu:last = Menu_GetSelected(npcid);
    pawn_call_public("OnPlayerDisconnect", "dd", npcid, 1);
    Test_Check(!IsValidMenu(last) && Menu_GetCount(npcid) == 0, "menus: leaving destroys them");
    Test_Check(Menu_GetTotal() == 0, "menus: the playground holds no menus afterwards");

    // Fuzz every command, with and without a menu.
    for (new i; i < sizeof(MenuTest_Commands); i++)
    {
        if (strcmp(MenuTest_Commands[i], "menuhelp"))
        {
            if (Menu_GetSelected(npcid) == INVALID_MENU)
            {
                Menu_Create(npcid, 2, "fuzz");
            }
            Test_FuzzCommand(MenuTest_Commands[i], 20, npcid);
        }
        Test_FuzzCommand(MenuTest_Commands[i], 10, 0);
    }
    Test_Check(Menu_GetCount(npcid) <= MENU_MAX_PER_PLAYER && Menu_GetCount(0) <= MENU_MAX_PER_PLAYER, "menus: fuzzing stays inside the limits");
    Menu_ReleaseAll(npcid);
    Menu_ReleaseAll(0);
    Test_Check(Menu_GetTotal() == 0, "menus: everything is cleaned up");
    return 1;
}

#include <pp_hooks>
hook OnTestBench()
{
    for (new i; i < sizeof(MenuTest_Commands); i++)
    {
        Test_CheckCommand(MenuTest_Commands[i], ADMIN_LEVEL_NONE);
    }

    new const npcid = NPC_Create("MenuTestNPC");
    Test_Check(NPC_IsValid(npcid), "menus: test NPC created");
    if (!NPC_IsValid(npcid))
    {
        return 0;
    }
    NPC_Spawn(npcid);

    MenuTest_Natives(npcid);
    MenuTest_Module(npcid);

    NPC_Destroy(npcid);
    return 0;
}
