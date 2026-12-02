/*
    !        neufox's OMP Test Bench: Objects Help
    *        Created by itsneufox

    ?        Description:
             /objhelp [page]. One page per commands_ file. When you add an
             object command, add a line to its page here too.
*/
static const ObjHelp_Titles[][] =
{
    "Object help 1/4: global objects",
    "Object help 2/4: player objects",
    "Object help 3/4: attached objects",
    "Object help 4/4: custom models"
};

static const ObjHelp_Page1[] =
    "/objcreate [model] [draw distance]\tCreate an object next to you (max 5)\n\
/objdestroy [id] /objlist\tDestroy one / list yours\n\
/objinfo [id]\tModel, type, position, rotation, draw distance...\n\
/objpos [id] [x y z]\tShow / set the position\n\
/objrot [id] [rx ry rz]\tShow / set the rotation\n\
/objmove [id] [dx dy dz] [speed] [rx ry rz]\tMove it (MoveObject)\n\
/objstop [id] /objmoveinfo [id]\tStop it / speed and target\n\
/objmaterial [id] [slot] [model] [txd] [texture] [colour]\tRetexture a slot\n\
/objtext [id] [slot] [text]\tText on a slot\n\
/objslot [id] [slot]\tWhat a material slot holds\n\
/objnocamcol [id]\tTurn camera collision off\n\
/objdefaultcamcol [1 or 0]\tCamera collision of new objects (everyone)\n\
/objattach [id] [vehicle/object/player] [target] ...\tAttach it\n\
/objattachinfo [id]\tWhat it's attached to\n\
/objedit [id] /objselect /objendedit\tEdit / pick / stop editing\n\
/objcleanup\tRemove everything you made here";

static const ObjHelp_Page2[] =
    "/pobjcreate [model] [draw distance]\tA player object only you see (max 5)\n\
/pobjdestroy [id] /pobjlist\tDestroy one / list yours\n\
/pobjinfo [id]\tModel, type, position, rotation, draw distance...\n\
/pobjpos [id] [x y z]\tShow / set the position\n\
/pobjrot [id] [rx ry rz]\tShow / set the rotation\n\
/pobjmove [id] [dx dy dz] [speed] [rx ry rz]\tMove it (MovePlayerObject)\n\
/pobjstop [id] /pobjmoveinfo [id]\tStop it / speed and target\n\
/pobjmaterial [id] [slot] [model] [txd] [texture] [colour]\tRetexture a slot\n\
/pobjtext [id] [slot] [text]\tText on a slot\n\
/pobjslot [id] [slot]\tWhat a material slot holds\n\
/pobjnocamcol [id]\tTurn camera collision off\n\
/pobjattach [id] [vehicle/object/player] [target] ...\tAttach it\n\
/pobjattachinfo [id]\tWhat it's attached to\n\
/pobjedit [id]\tEdit it\n\
/pobjsurfing\tPlayer object you surf on / look at";

static const ObjHelp_Page3[] =
    "/attobj [slot] [model] [bone] [x y z] [rx ry rz] [sx sy sz] [c1] [c2]\tAttach a model to you\n\
/attobjremove [slot]\tRemove it\n\
/attobjinfo [slot]\tWhat a slot holds\n\
/attobjedit [slot]\tEdit it with the mouse";

static const ObjHelp_Page4[] =
    "/custommodel [id]\tIs it a custom model, and its files\n\
/addcharmodel [base] [new] [dff] [txd]\tAdd a custom skin (everyone)\n\
/addsimplemodel [world] [base] [new] [dff] [txd] [on] [off]\tAdd a custom object (everyone)\n\
/findmodelcrc [crc] /findtexturecrc [crc]\tFile name from a CRC\n\
/redirectdownload [url]\tRedirect your model download";

stock ObjHelp_GetPageCount()
{
    return sizeof(ObjHelp_Titles);
}

// Shows help page `page` (1 to ObjHelp_GetPageCount()). Returns false if there's no such page.
stock bool:ObjHelp_Show(const playerid, const page)
{
    switch (page)
    {
        case 1: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, ObjHelp_Titles[0], ObjHelp_Page1, "Close");
        case 2: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, ObjHelp_Titles[1], ObjHelp_Page2, "Close");
        case 3: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, ObjHelp_Titles[2], ObjHelp_Page3, "Close");
        case 4: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, ObjHelp_Titles[3], ObjHelp_Page4, "Close");
        default: return false;
    }
    return true;
}

CMD:objhelp(playerid, params[])
{
    new page;
    if (sscanf(params, "I(1)", page) || !ObjHelp_Show(playerid, page))
    {
        return SendUsageMessage(playerid, "/objhelp [1-%d]", ObjHelp_GetPageCount());
    }
    if (page < ObjHelp_GetPageCount())
    {
        SendInfoMessage(playerid, "More: /objhelp %d", page + 1);
    }
    return 1;
}
