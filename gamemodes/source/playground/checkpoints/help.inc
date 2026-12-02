/*
    !        neufox's OMP Test Bench: Checkpoints Help
    *        Created by itsneufox

    ?        Description:
             /cphelp [page]. When you add a checkpoint command, add a line to
             its page here too.
*/
static const CpHelp_Titles[][] =
{
    "Checkpoint help 1/1"
};

static const CpHelp_Page1[] =
    "/cpset [radius] [x y z]\tSet your checkpoint (default 10 m east of you)\n\
/cpdisable\tDisable it\n\
/cpinfo\tActive? In it? Position and radius\n\
/racecpset [type 0-8] [radius]\tSet your race checkpoint 10 m east of you\n\
/racecpdisable\tDisable it\n\
/racecpinfo\tActive? In it? Position, next and radius\n\
/cpcleanup\tDisable both";

stock CpHelp_GetPageCount()
{
    return sizeof(CpHelp_Titles);
}

stock bool:CpHelp_Show(const playerid, const page)
{
    switch (page)
    {
        case 1: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, CpHelp_Titles[0], CpHelp_Page1, "Close");
        default: return false;
    }
    return true;
}

CMD:cphelp(playerid, params[])
{
    new page;
    if (sscanf(params, "I(1)", page) || !CpHelp_Show(playerid, page))
    {
        return SendUsageMessage(playerid, "/cphelp [1-%d]", CpHelp_GetPageCount());
    }
    if (page < CpHelp_GetPageCount())
    {
        SendInfoMessage(playerid, "More: /cphelp %d", page + 1);
    }
    return 1;
}
