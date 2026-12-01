/*
    !        neufox's OMP Test Bench: Labels Help
    *        Created by itsneufox

    ?        Description:
             /labelhelp [page]. One page per commands_ file. When you add a
             label command, add a line to its page here too.
*/
static const LabelsHelp_Titles[][] =
{
    "Label help 1/2: global labels (everyone sees them)",
    "Label help 2/2: player labels (only you see them)"
};

static const LabelsHelp_Page1[] =
    "/labelcreate [text]\tCreate a label where you stand (Create3DTextLabel)\n\
/labeldelete [slot]\tDelete it (Delete3DTextLabel, IsValid3DTextLabel)\n\
/labeltext [slot] [RRGGBBAA] [text]\tNew colour and text (Update3DTextLabelText)\n\
/labelinfo [slot]\tEverything about it (Get3DTextLabel..., Is3DTextLabelStreamedIn)\n\
/labeldrawdist [slot] [metres]\tDraw distance (Set/Get3DTextLabelDrawDistance)\n\
/labellos [slot] [1 or 0]\tLine-of-sight test (Set/Get3DTextLabelLOS)\n\
/labelworld [slot] [world]\tVirtual world (Set/Get3DTextLabelVirtualWorld)\n\
/labelattach [slot] [me/npc/vehicle] [z]\tAttach (Attach3DTextLabelToPlayer/Vehicle)\n\
/labellist\tYour labels and their text\n\
/labelcleanup\tDelete all your labels (/cleanup does too)";

static const LabelsHelp_Page2[] =
    "/plabelcreate [here/me/npc/vehicle] [text]\tCreate one, maybe attached (CreatePlayer3DTextLabel)\n\
/plabeldelete [slot]\tDelete it (DeletePlayer3DTextLabel, IsValidPlayer3DTextLabel)\n\
/plabeltext [slot] [RRGGBBAA] [text]\tNew colour and text (UpdatePlayer3DTextLabelText)\n\
/plabelinfo [slot]\tEverything about it (GetPlayer3DTextLabel...)\n\
/plabeldrawdist [slot] [metres]\tDraw distance (Set/GetPlayer3DTextLabelDrawDistance)\n\
/plabellos [slot] [1 or 0]\tLine-of-sight test (Set/GetPlayer3DTextLabelLOS)\n\
/labellist\tYour labels and their text";

stock LabelsHelp_GetPageCount()
{
    return sizeof(LabelsHelp_Titles);
}

// Shows help page `page` (1 to LabelsHelp_GetPageCount()). Returns false if there's no such page.
stock bool:LabelsHelp_Show(const playerid, const page)
{
    switch (page)
    {
        case 1: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, LabelsHelp_Titles[0], LabelsHelp_Page1, "Close");
        case 2: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, LabelsHelp_Titles[1], LabelsHelp_Page2, "Close");
        default: return false;
    }
    return true;
}

CMD:labelhelp(playerid, params[])
{
    new page;
    if (sscanf(params, "I(1)", page) || !LabelsHelp_Show(playerid, page))
    {
        return SendUsageMessage(playerid, "/labelhelp [1-%d]", LabelsHelp_GetPageCount());
    }
    if (page < LabelsHelp_GetPageCount())
    {
        SendInfoMessage(playerid, "More: /labelhelp %d", page + 1);
    }
    return 1;
}
