/*
    !        neufox's OMP Test Bench: Files Help
    *        Created by itsneufox

    ?        Description:
             /filehelp [page]. When you add a file command, add a line here too.
*/
static const FilesHelp_Titles[][] =
{
    "File help 1/2: reading and writing",
    "File help 2/2: managing files, folders and INI files"
};

static const FilesHelp_Page1[] =
    "/fwrite [name] [text]\tfopen (io_write), fwrite, fflush, flength, fclose\n\
/fappend [name] [text]\tfopen (io_append), fwrite\n\
/fread [name]\tfopen (io_read), fread, ftell, flength\n\
/fputchar [name] [code] [utf8]\tfputchar\n\
/fgetchar [name] [position] [utf8]\tfseek, fgetchar\n\
/fblockwrite [name] [numbers...]\tfblockwrite (.bin)\n\
/fblockread [name]\tfblockread\n\
/fseek [name] [position] [start, current, end]\tfseek, ftell\n\
/ftemp [text]\tftemp (deleted on fclose)\n\
\tFiles: scriptfiles/playground/p<id>_<name>.txt, 6 each";

static const FilesHelp_Page2[] =
    "/finfo [name]\tfexist, fstat, filecrc\n\
/fcopy [name] [new name]\tfcopy\n\
/frename [name] [new name]\tfrename\n\
/fremove [name] [txt, bin, ini]\tfremove\n\
/ftouch [name]\tftouch\n\
/fattrib [name] [timestamp] [attributes]\tfattrib\n\
/fdir create [name]\tfcreatedir (= dcreate)\n\
/fdir rename [name] [new name]\tdrename (= frename)\n\
/fdir remove [name]\tfremove on an empty folder\n\
/flist\tfmatch, ffind, dfind\n\
/cfg write [file] [section] [key] [text]\twritecfg (- = no section)\n\
/cfg writevalue [file] [section] [key] [number]\twritecfgvalue\n\
/cfg read [file] [section] [key]\treadcfg\n\
/cfg readvalue [file] [section] [key]\treadcfgvalue\n\
/cfg delete [file] [section] [key]\tdeletecfg (no key: the whole section)\n\
/filecleanup\tDelete all your files and folders";

stock FilesHelp_GetPageCount()
{
    return sizeof(FilesHelp_Titles);
}

// Shows help page `page` (1 to FilesHelp_GetPageCount()). Returns false if there's no such page.
stock bool:FilesHelp_Show(const playerid, const page)
{
    switch (page)
    {
        case 1: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, FilesHelp_Titles[0], FilesHelp_Page1, "Close");
        case 2: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, FilesHelp_Titles[1], FilesHelp_Page2, "Close");
        default: return false;
    }
    return true;
}

CMD:filehelp(playerid, params[])
{
    new page;
    if (sscanf(params, "I(1)", page) || !FilesHelp_Show(playerid, page))
    {
        return SendUsageMessage(playerid, "/filehelp [1-%d]", FilesHelp_GetPageCount());
    }
    if (page < FilesHelp_GetPageCount())
    {
        SendInfoMessage(playerid, "More: /filehelp %d", page + 1);
    }
    return 1;
}
