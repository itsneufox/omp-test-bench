/*
    !        neufox's OMP Test Bench: Menus Commands
    *        Created by itsneufox

    ?        Description:
             /menuhelp and every menu command. Most act on your selected menu
             (see api.inc). When you add a command, add it to /menuhelp too.
*/

// Reads "[column] [text]" for /menuadd and /menuheader. False on bad input.
static stock bool:MenuCmd_ParseColumnText(const params[], &column, text[], const size = sizeof(text))
{
    new buffer[64];
    if (sscanf(params, "is[64]", column, buffer) || !(0 <= column <= 1) || strlen(buffer) > MENU_MAX_TEXT)
    {
        return false;
    }
    strcopy(text, buffer, size);
    return true;
}

CMD:menuhelp(playerid, params[])
{
    ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, "Menu help",
        "/menucreate [1-2] [title]\tMake a menu with 1 or 2 columns (selected)\n\
/menuadd [column] [text]\tAdd a row to column 0 or 1 (12 rows max)\n\
/menuheader [column] [text]\tColumn header\n\
/menushow /menuhide\tShow it to you / hide it\n\
/menudisable\tDisable the whole menu (can't be undone)\n\
/menudisablerow [row]\tDisable one row\n\
/menuinfo\tEvery value of the selected menu\n\
/menulist /menuselect [id]\tYour menus / pick one\n\
/menudestroy\tDestroy the selected menu\n\
/menucleanup\tDestroy all of yours\n\
/tdhelp /gzhelp\tTextdraws / gang zones",
        "Close"
    );
    return 1;
}

CMD:menucreate(playerid, params[])
{
    new columns, title[64];
    if (sscanf(params, "is[64]", columns, title) || !(1 <= columns <= 2))
    {
        return SendUsageMessage(playerid, "/menucreate [columns 1-2] [title]");
    }
    if (strlen(title) > MENU_MAX_TEXT)
    {
        return SendErrorMessage(playerid, "Titles can be %d characters at most.", MENU_MAX_TEXT);
    }
    if (Menu_GetCount(playerid) >= MENU_MAX_PER_PLAYER)
    {
        return SendErrorMessage(playerid, "You already have %d menus. /menudestroy or /menucleanup first.", MENU_MAX_PER_PLAYER);
    }
    if (Menu_GetTotal() >= MENU_MAX_TOTAL)
    {
        return SendErrorMessage(playerid, "The playground already has %d menus. Try again later.", MENU_MAX_TOTAL);
    }
    new const Menu:menuid = Menu_Create(playerid, columns, title);
    if (menuid == INVALID_MENU)
    {
        return SendErrorMessage(playerid, "CreateMenu failed.");
    }
    SendSuccessMessage(playerid, "Menu %d created and selected. /menuadd adds rows, /menushow shows it.", _:menuid);
    return 1;
}

CMD:menuadd(playerid, params[])
{
    new const Menu:menuid = Menu_RequireSelected(playerid);
    if (menuid == INVALID_MENU) return 1;
    new column, text[MENU_MAX_TEXT + 1];
    if (!MenuCmd_ParseColumnText(params, column, text))
    {
        return SendUsageMessage(playerid, "/menuadd [column 0-1] [text, %d characters max]", MENU_MAX_TEXT);
    }
    if (column >= GetMenuColumns(menuid))
    {
        return SendErrorMessage(playerid, "Menu %d only has %d column(s).", _:menuid, GetMenuColumns(menuid));
    }
    new const row = AddMenuItem(menuid, column, "%s", text);
    if (row < 0)
    {
        return SendErrorMessage(playerid, "AddMenuItem failed (returned %d): a column holds 12 rows.", row);
    }
    SendSuccessMessage(playerid, "Row %d added to column %d of menu %d.", row, column, _:menuid);
    return 1;
}

CMD:menuheader(playerid, params[])
{
    new const Menu:menuid = Menu_RequireSelected(playerid);
    if (menuid == INVALID_MENU) return 1;
    new column, text[MENU_MAX_TEXT + 1];
    if (!MenuCmd_ParseColumnText(params, column, text))
    {
        return SendUsageMessage(playerid, "/menuheader [column 0-1] [text, %d characters max]", MENU_MAX_TEXT);
    }
    if (!SetMenuColumnHeader(menuid, column, "%s", text))
    {
        return SendErrorMessage(playerid, "SetMenuColumnHeader failed.");
    }
    SendSuccessMessage(playerid, "Column %d header of menu %d set.", column, _:menuid);
    return 1;
}

CMD:menushow(playerid, params[])
{
    new const Menu:menuid = Menu_RequireSelected(playerid);
    if (menuid == INVALID_MENU) return 1;
    if (!ShowMenuForPlayer(menuid, playerid))
    {
        return SendErrorMessage(playerid, "ShowMenuForPlayer failed.");
    }
    SendSuccessMessage(playerid, "Menu %d shown. Pick a row with the arrow keys and Space, or close it with Enter.", _:menuid);
    return 1;
}

CMD:menuhide(playerid, params[])
{
    new const Menu:menuid = Menu_RequireSelected(playerid);
    if (menuid == INVALID_MENU) return 1;
    if (!HideMenuForPlayer(menuid, playerid))
    {
        return SendErrorMessage(playerid, "HideMenuForPlayer failed.");
    }
    SendSuccessMessage(playerid, "Menu %d hidden.", _:menuid);
    return 1;
}

CMD:menudisable(playerid, params[])
{
    new const Menu:menuid = Menu_RequireSelected(playerid);
    if (menuid == INVALID_MENU) return 1;
    if (!DisableMenu(menuid))
    {
        return SendErrorMessage(playerid, "DisableMenu failed.");
    }
    SendSuccessMessage(playerid, "Menu %d disabled. Show it again to see the change.", _:menuid);
    return 1;
}

CMD:menudisablerow(playerid, params[])
{
    new const Menu:menuid = Menu_RequireSelected(playerid);
    if (menuid == INVALID_MENU) return 1;
    new row;
    if (sscanf(params, "i", row) || !(0 <= row < GetMenuItems(menuid, 0)))
    {
        return SendUsageMessage(playerid, "/menudisablerow [row 0-%d]", GetMenuItems(menuid, 0) - 1);
    }
    DisableMenuRow(menuid, row);
    SendSuccessMessage(playerid, "Row %d of menu %d disabled. Show it again to see the change.", row, _:menuid);
    return 1;
}

CMD:menuinfo(playerid, params[])
{
    new const Menu:menuid = Menu_RequireSelected(playerid);
    if (menuid == INVALID_MENU) return 1;
    new Float:x, Float:y, Float:width1, Float:width2, header0[MENU_MAX_TEXT + 1], header1[MENU_MAX_TEXT + 1];
    GetMenuPos(menuid, x, y);
    GetMenuColumnWidth(menuid, width1, width2);
    GetMenuColumnHeader(menuid, 0, header0);
    GetMenuColumnHeader(menuid, 1, header1);
    new const columns = GetMenuColumns(menuid);
    SendInfoMessage(playerid, "Menu %d: valid %d, disabled %d, columns %d, shown to you %d", _:menuid, IsValidMenu(menuid), IsMenuDisabled(menuid), columns, GetPlayerMenu(playerid) == menuid);
    SendInfoMessage(playerid, "Pos %.1f, %.1f | widths %.1f, %.1f | headers \"%s\", \"%s\"", x, y, width1, width2, header0, header1);
    new const rows = GetMenuItems(menuid, 0);
    for (new row; row < rows; row++)
    {
        new item0[MENU_MAX_TEXT + 1], item1[MENU_MAX_TEXT + 1];
        GetMenuItem(menuid, 0, row, item0);
        if (columns == 2)
        {
            GetMenuItem(menuid, 1, row, item1);
        }
        SendInfoMessage(playerid, "Row %d: \"%s\" | \"%s\"%s", row, item0, item1, IsMenuRowDisabled(menuid, row) ? (" (disabled)") : (""));
    }
    return 1;
}

CMD:menulist(playerid, params[])
{
    if (Menu_GetCount(playerid) == 0)
    {
        return SendInfoMessage(playerid, "You have no menus. /menucreate makes one.");
    }
    SendInfoMessage(playerid, "Your menus (%d of %d, the playground holds %d of %d):", Menu_GetCount(playerid), MENU_MAX_PER_PLAYER, Menu_GetTotal(), MENU_MAX_TOTAL);
    for (new i; i < _:MAX_MENUS; i++)
    {
        if (Menu_IsOwned(playerid, Menu:i))
        {
            SendInfoMessage(playerid, "%s%d: %d column(s), %d row(s)", Menu:i == Menu_GetSelected(playerid) ? ("> ") : (""), i, GetMenuColumns(Menu:i), GetMenuItems(Menu:i, 0));
        }
    }
    return 1;
}

CMD:menuselect(playerid, params[])
{
    new id;
    if (sscanf(params, "i", id))
    {
        return SendUsageMessage(playerid, "/menuselect [menu ID] (/menulist shows yours)");
    }
    if (!Menu_Select(playerid, Menu:id))
    {
        return SendErrorMessage(playerid, "Menu %d isn't one of yours. /menulist shows yours.", id);
    }
    SendSuccessMessage(playerid, "Menu %d selected.", id);
    return 1;
}

CMD:menudestroy(playerid, params[])
{
    new const Menu:menuid = Menu_RequireSelected(playerid);
    if (menuid == INVALID_MENU) return 1;
    Menu_Destroy(playerid, menuid);
    SendSuccessMessage(playerid, "Menu %d destroyed.", _:menuid);
    return 1;
}

CMD:menucleanup(playerid, params[])
{
    new const count = Menu_GetCount(playerid);
    Menu_ReleaseAll(playerid);
    SendSuccessMessage(playerid, "Your %d menus were destroyed.", count);
    return 1;
}
