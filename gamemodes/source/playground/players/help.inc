/*
    !        neufox's OMP Test Bench: Players Help
    *        Created by itsneufox

    ?        Description:
             /playerhelp [page]. One page per commands_ file. When you add a
             command, add a line to its page here too.
*/
static const PlayersHelp_Titles[][] =
{
    "Player help 1/6: your character",
    "Player help 2/6: your world",
    "Player help 3/6: messages and players",
    "Player help 4/6: money, weapons, vehicles",
    "Player help 5/6: camera and spectating",
    "Player help 6/6: classes, spawning, dialogs"
};

static const PlayersHelp_Page1[] =
    "/myhealth [hp] /myarmour [armour]\tHealth / armour (no value: show it)\n\
/myskin [id]\tSkin, custom skin\n\
/mypos [x] [y] [z]\tPosition\n\
/myposfindz [x] [y] [z]\tPosition, the client finds the ground\n\
/myangle [angle]\tFacing angle\n\
/myinterior [id] /myworld [id]\tInterior / virtual world\n\
/myvelocity [x] [y] [z]\tVelocity\n\
/mydistance [x] [y] [z] [range]\tDistance to a point, in range?\n\
/myfightstyle [id]\tFighting style\n\
/myskill [skill] [level]\tWeapon skill level\n\
/myspecialaction [id]\tSpecial action (jetpack, dance, cuffed...)\n\
/myanim [lib] [name] [loop] /myclearanim\tApply / clear an animation\n\
/myaniminfo\tAnimation index and flags\n\
/mydrunk [level] /mygravity [value]\tDrunk level / gravity\n\
/mystate\tState, spawned, controllable, keys, aim, rotation, surfing...";

static const PlayersHelp_Page2[] =
    "/mywanted [0-6]\tWanted level\n\
/myweather [id] /mytime [h] [m]\tYour weather / time\n\
/myclock [1 or 0]\tThe clock on screen\n\
/myshopname [name]\tShop name (inside a shop interior)\n\
/myaudio [url] /mystopaudio\tPlay / stop an audio stream\n\
/myexplosion [type] [radius]\tAn explosion only you see\n\
/mysound [id]\tPlay a sound\n\
/mybounds [size] /mybounds clear\tWorld bounds around you\n\
/myremovebuilding [model] [radius]\tRemove buildings near you\n\
/mymapicon [slot] [marker] [colour]\tMap icon at your position\n\
/myremovemapicon [slot]\tRemove it\n\
/mystuntbonus [1 or 0]\tStunt bonus money\n\
/mycrimereport [crime]\tPolice radio crime report\n\
/mycollisions [1 or 0]\tDisable collisions with others' vehicles";

static const PlayersHelp_Page3[] =
    "/mymessage [text]\tSendClientMessage to you\n\
/mygametext [style] [ms] [text]\tGame text\n\
/mygametextf [style] [number]\tGame text with format arguments\n\
/mygametextinfo [style] /myhidegametext [style]\tRead / hide game text\n\
/mydeathmessage [reason]\tKill list entry\n\
/myplayermessage [player] [text]\tA chat line as if they said it\n\
/myteam [id] /myscore [score]\tTeam / scoreboard score\n\
/mycolour [hex]\tYour colour (default: the default one)\n\
/myname [name]\tYour name (/playerreset puts it back)\n\
/mychatbubble [text]\tChat bubble above you\n\
/mynametag [player] [1 or 0]\tTheir name tag, for you\n\
/mymarker [player] [hex]\tTheir marker, for you\n\
/mystreamed [player]\tStreamed in for you?\n\
/myplayers\tGetPlayers\n\
/mycontrol [1 or 0] /myghost [1 or 0]\tFreeze / ghost mode\n\
/myteleport [1 or 0]\tMap-click teleport\n\
/myweaponsallowed [1 or 0]\tWeapons allowed\n\
/myrecord [1 or 2] /myrecord stop\tRecord your movement";

static const PlayersHelp_Page4[] =
    "/mymoney give [amount] /mymoney reset\tMoney on screen\n\
/mygiveweapon [id] [ammo]\tGive a weapon\n\
/myremoveweapon [id] /myresetweapons\tRemove one / all\n\
/myammo [weapon] [ammo]\tSet ammo\n\
/myarmweapon [id]\tHold a weapon you have\n\
/myweapons\tWeapon, ammo, state, every slot\n\
/myenter [vehicle] [seat]\tPut you in a vehicle\n\
/myexit [force]\tRemove you from it\n\
/myseat\tVehicle and seat";

static const PlayersHelp_Page5[] =
    "/mycampos [x] [y] [z]\tCamera position (default: above you)\n\
/mycamlookat [x] [y] [z] [smooth]\tCamera look-at\n\
/mycambehind\tCamera back behind you\n\
/mycammove [ms]\tMove the camera smoothly\n\
/mycamobject [id] /mycamplayerobject [id]\tAttach it to an object\n\
/mycaminfo\tCamera position, mode, zoom, targets\n\
/mycamtarget [1 or 0]\tCamera target tracking\n\
/mywidescreen [1 or 0]\tWidescreen\n\
/myspectate player|vehicle [id] /myspectate off\tSpectate\n\
/myspectateinfo\tSpectate type and ID\n\
/mylastshot\tYour last shot";

static const PlayersHelp_Page6[] =
    "/myspawninfo /myspawninfo here\tRead / set your spawn info\n\
/myspawn\tSpawn now\n\
/myclassselection\tBack to class selection next death\n\
/myclass [id]\tA class's data\n\
/editclass [id] [skin] /editclass reset\tEdit a class for everyone / undo\n\
/mydialog [style]\tShowPlayerDialog\n\
/mydialoginfo\tDialog ID and data\n\
/myhidedialog\tHidePlayerDialog\n\
/playerreset\tUndo what these commands changed for you";

stock PlayersHelp_GetPageCount()
{
    return sizeof(PlayersHelp_Titles);
}

// Shows help page `page` (1 to PlayersHelp_GetPageCount()). Returns false if there's no such page.
stock bool:PlayersHelp_Show(const playerid, const page)
{
    switch (page)
    {
        case 1: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PlayersHelp_Titles[0], PlayersHelp_Page1, "Close");
        case 2: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PlayersHelp_Titles[1], PlayersHelp_Page2, "Close");
        case 3: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PlayersHelp_Titles[2], PlayersHelp_Page3, "Close");
        case 4: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PlayersHelp_Titles[3], PlayersHelp_Page4, "Close");
        case 5: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PlayersHelp_Titles[4], PlayersHelp_Page5, "Close");
        case 6: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PlayersHelp_Titles[5], PlayersHelp_Page6, "Close");
        default: return false;
    }
    return true;
}

CMD:playerhelp(playerid, params[])
{
    new page;
    if (sscanf(params, "I(1)", page) || !PlayersHelp_Show(playerid, page))
    {
        return SendUsageMessage(playerid, "/playerhelp [1-%d]", PlayersHelp_GetPageCount());
    }
    if (page < PlayersHelp_GetPageCount())
    {
        SendInfoMessage(playerid, "More: /playerhelp %d", page + 1);
    }
    return 1;
}
