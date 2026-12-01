/*
    !        neufox's OMP Test Bench: Actors Help
    *        Created by itsneufox

    ?        Description:
             /actorhelp [page]. One page per commands_ file. When you add an
             actor command, add a line to its page here too.
*/
static const PgActorHelp_Titles[][] =
{
    "Actor help 1/2: make, pick, destroy",
    "Actor help 2/2: your selected actor (nothing after a command shows it)"
};

static const PgActorHelp_Page1[] =
    "/actorcreate [skin]\tCreateActor next to you (at most 3)\n\
/actorselect [id]\tPick the actor commands act on\n\
/actorlist\tYour actors, GetActors\n\
/actordestroy [id or all]\tDestroyActor (only your playground actors)\n\
/actorcleanup\tDestroy all your playground actors";

static const PgActorHelp_Page2[] =
    "/actorpos [x y z or here]\tGet/SetActorPos\n\
/actorangle [angle]\tGet/SetActorFacingAngle\n\
/actorhealth [hp]\tGet/SetActorHealth\n\
/actorinvulnerable [1 or 0]\tSetActorInvulnerable, IsActorInvulnerable\n\
/actorskin [skin]\tGet/SetActorSkin\n\
/actorvw [world]\tGet/SetActorVirtualWorld\n\
/actoranim [lib] [name] [delta] [loop] [lockx] [locky] [freeze] [time]\tApplyActorAnimation, GetActorAnimation\n\
/actorclearanim\tClearActorAnimations\n\
/actorinfo\tIsValidActor, IsActorStreamedIn, GetActorSpawnInfo";

stock PgActorHelp_GetPageCount()
{
    return sizeof(PgActorHelp_Titles);
}

// Shows help page `page` (1 to PgActorHelp_GetPageCount()). False if there's no such page.
stock bool:PgActorHelp_Show(const playerid, const page)
{
    switch (page)
    {
        case 1: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PgActorHelp_Titles[0], PgActorHelp_Page1, "Close");
        case 2: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PgActorHelp_Titles[1], PgActorHelp_Page2, "Close");
        default: return false;
    }
    return true;
}

CMD:actorhelp(playerid, params[])
{
    new page;
    if (sscanf(params, "I(1)", page) || !PgActorHelp_Show(playerid, page))
    {
        return SendUsageMessage(playerid, "/actorhelp [1-%d]", PgActorHelp_GetPageCount());
    }
    if (page < PgActorHelp_GetPageCount())
    {
        SendInfoMessage(playerid, "More: /actorhelp %d", page + 1);
    }
    return 1;
}
