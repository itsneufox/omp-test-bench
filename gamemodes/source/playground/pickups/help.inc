/*
    !        neufox's OMP Test Bench: Pickups Help
    *        Created by itsneufox

    ?        Description:
             /pickuphelp [page]. When you add a pickup command, add a line to
             its page here too.
*/
static const PickupHelp_Titles[][] =
{
    "Pickup help 1/2: global pickups",
    "Pickup help 2/2: player pickups"
};

static const PickupHelp_Page1[] =
    "/pickupcreate [model] [type] [world]\tCreatePickup next to you (max 5)\n\
/pickupstatic [model] [type] [world]\tAddStaticPickup next to you\n\
/pickupdestroy [id] /pickuplist\tDestroy one / list yours\n\
/pickupinfo [id]\tModel, type, world, position, streamed in, hidden\n\
/pickuppos [id] [x y z]\tMove it (no position: next to you)\n\
/pickupmodel [id] [model]\tChange the model\n\
/pickuptype [id] [type]\tChange the type\n\
/pickupworld [id] [world]\tChange the virtual world\n\
/pickuphide [id] /pickupshow [id]\tHide / show it for you only\n\
/pickupcleanup\tDestroy all your pickups";

static const PickupHelp_Page2[] =
    "/ppickupcreate [model] [type] [world]\tA pickup only you see (max 5)\n\
/ppickupdestroy [id] /ppickuplist\tDestroy one / list yours\n\
/ppickupinfo [id]\tModel, type, world, position, streamed in\n\
/ppickuppos [id] [x y z]\tMove it (no position: next to you)\n\
/ppickupmodel [id] [model]\tChange the model\n\
/ppickuptype [id] [type]\tChange the type\n\
/ppickupworld [id] [world]\tChange the virtual world";

stock PickupHelp_GetPageCount()
{
    return sizeof(PickupHelp_Titles);
}

stock bool:PickupHelp_Show(const playerid, const page)
{
    switch (page)
    {
        case 1: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PickupHelp_Titles[0], PickupHelp_Page1, "Close");
        case 2: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PickupHelp_Titles[1], PickupHelp_Page2, "Close");
        default: return false;
    }
    return true;
}

CMD:pickuphelp(playerid, params[])
{
    new page;
    if (sscanf(params, "I(1)", page) || !PickupHelp_Show(playerid, page))
    {
        return SendUsageMessage(playerid, "/pickuphelp [1-%d]", PickupHelp_GetPageCount());
    }
    if (page < PickupHelp_GetPageCount())
    {
        SendInfoMessage(playerid, "More: /pickuphelp %d", page + 1);
    }
    return 1;
}
