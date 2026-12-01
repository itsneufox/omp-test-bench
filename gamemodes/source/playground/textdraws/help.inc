/*
    !        neufox's OMP Test Bench: Textdraws Help
    *        Created by itsneufox

    ?        Description:
             /tdhelp [page]. When you add a textdraw command, add a line here too.
*/
static const TdHelp_Titles[][] =
{
    "Textdraw help 1/2: make, show and read",
    "Textdraw help 2/2: change the selected textdraw"
};

static const TdHelp_Page1[] =
    "/tdcreate [text]\tMake a player textdraw (shown and selected)\n\
/tdlist\tYour textdraws\n\
/tdselect [id]\tPick the one the commands change\n\
/tdinfo\tEvery value of the selected one\n\
/tdshow /tdhide\tShow / hide it\n\
/tddestroy\tDestroy it\n\
/tdcleanup\tDestroy all of yours\n\
/tdmouse [colour]\tCursor on, to click /tdselectable ones\n\
/tdmouseoff\tCursor off\n\
/menuhelp /gzhelp\tMenus / gang zones";

static const TdHelp_Page2[] =
    "/tdtext [text]\tText\n\
/tdpos [x] [y]\tPosition (640x480 canvas)\n\
/tdlettersize [w] [h]\tLetter size\n\
/tdtextsize [w] [h]\tText (box) size\n\
/tdalign [1-3]\tLeft / centre / right\n\
/tdfont [0-5]\tFont (4 sprite, 5 model preview)\n\
/tdcolour [hex]\tText colour\n\
/tdbgcolour [hex]\tBackground colour\n\
/tdbox [1/0] /tdboxcolour [hex]\tBox / box colour\n\
/tdshadow [0-10] /tdoutline [0-10]\tShadow / outline\n\
/tdproportional [1/0]\tProportional spacing\n\
/tdselectable [1/0]\tClickable with /tdmouse\n\
/tdmodel [id]\tPreview model (font 5)\n\
/tdrot [rx] [ry] [rz] [zoom]\tPreview rotation\n\
/tdvehcol [c1] [c2]\tPreview vehicle colours";

stock TdHelp_GetPageCount()
{
    return sizeof(TdHelp_Titles);
}

// Shows help page `page` (1 to TdHelp_GetPageCount()). Returns false if there's no such page.
stock bool:TdHelp_Show(const playerid, const page)
{
    switch (page)
    {
        case 1: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, TdHelp_Titles[0], TdHelp_Page1, "Close");
        case 2: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, TdHelp_Titles[1], TdHelp_Page2, "Close");
        default: return false;
    }
    return true;
}

CMD:tdhelp(playerid, params[])
{
    new page;
    if (sscanf(params, "I(1)", page) || !TdHelp_Show(playerid, page))
    {
        return SendUsageMessage(playerid, "/tdhelp [1-%d]", TdHelp_GetPageCount());
    }
    if (page < TdHelp_GetPageCount())
    {
        SendInfoMessage(playerid, "More: /tdhelp %d", page + 1);
    }
    return 1;
}
