/*
    !        neufox's OMP Test Bench: Core Help
    *        Created by itsneufox

    ?        Description:
             /corehelp [page]. When you add a core command, add a line to its
             page here too.
*/
static const CoreHelp_Titles[][] =
{
    "Core help 1/6: core.inc",
    "Core help 2/6: floats and maths",
    "Core help 3/6: strings",
    "Core help 4/6: time, timers, functions, console",
    "Core help 5/6: server",
    "Core help 6/6: world settings (everyone sees these)"
};

static const CoreHelp_Page1[] =
    "/heapspace\theapspace\n\
/varargs [numbers...]\tnumargs, getarg, setarg (up to 5 numbers)\n\
/charcase [upper or lower] [text]\ttoupper, tolower\n\
/swapchars [value]\tswapchars\n\
/random [max]\trandom (0 to max - 1)\n\
/minmax [a] [b]\tmin, max\n\
/clamp [value] [min] [max]\tclamp\n\
/property [set, get, delete, exists] [name] [value]\tsetproperty, getproperty, deleteproperty, existproperty\n\
/propertystr [set, get, delete] [id] [text]\tString properties (packed)\n\
/pubvar [get, set, count] [value]\tgetpubvar, setpubvar, existpubvar, numpubvars\n\
/funcidx [name]\tfuncidx\n\
/corecleanup\tRelease your timers, rules and properties";

static const CoreHelp_Page2[] =
    "/float [number]\tfloat\n\
/floatstr [text]\tfloatstr, strfloat\n\
/floatmath [a] [+ - * / ^ cmp] [b]\tfloatadd, floatsub, floatmul, floatdiv, floatpower, floatcmp\n\
/floatround [value]\tfloatround (all modes), floatfract, floatabs\n\
/floatsqroot [value]\tfloatsqroot\n\
/floatlog [value] [base]\tfloatlog\n\
/trig [sin, cos, tan] [angle] [radian, degrees, grades]\tfloatsin, floatcos, floattan\n\
/arc [asin, acos, atan] [value]\tasin, acos, atan (= ASin, ACos, ATan)\n\
/atan2 [y] [x]\tatan2 (= ATan2)\n\
/vectorsize [x] [y] [z]\tVectorSize";

static const CoreHelp_Page3[] =
    "/strlen [text]\tstrlen\n\
/strpack [text]\tstrpack, strunpack, ispacked\n\
/strcat [first] [second]\tstrcat\n\
/strmid [start] [end] [text]\tstrmid\n\
/strins [position] [insert] [text]\tstrins\n\
/strdel [start] [end] [text]\tstrdel\n\
/strval [text]\tstrval\n\
/valstr [number]\tvalstr\n\
/strcmp [a] [b] [ignore case] [length]\tstrcmp, strequal\n\
/strfind [what] [text]\tstrfind\n\
/uucode [encode or decode] [text]\tuuencode, uudecode\n\
/memcpy [byte index] [bytes] [text]\tmemcpy";

static const CoreHelp_Page4[] =
    "/gettime\tgettime, getdate, tickcount, GetTickCount\n\
/cvttimestamp [seconds]\tcvttimestamp (wrong after 28 Feb in leap years)\n\
/settimer [ms] [once]\tsettimer and the @timer callback\n\
/delay [0-50 ms]\tdelay (blocks the server)\n\
/timer start [ms] [repeat]\tSetTimerEx (3 per player)\n\
/timer kill [id]\tKillTimer (your timers)\n\
/timer info [id]\tIsValidTimer, IsRepeatingTimer, GetTimerInterval, GetTimerRemaining\n\
/timer count\tCountRunningTimers\n\
/callfunc [local or remote] [value]\tCallLocalFunction, CallRemoteFunction\n\
/print [text]\tprint, Print, printf, PrintF (server console)\n\
/format [number] [float] [word]\tFormat\n\
/sha256 [text] [salt]\tSHA256_Hash";

static const CoreHelp_Page5[] =
    "/serverinfo\tGetTickCount, GetServerTickRate, GetMaxPlayers, GetModeRestartTime\n\
/moderestart [seconds]\tSetModeRestartTime\n\
/cvar [name]\tGetConsoleVarAsString, Int, Float, Bool\n\
/serverrule [add, set, remove, check] [name] [value]\tAddServerRule, SetServerRule, RemoveServerRule, IsValidServerRule\n\
/gametextall [style] [ms] [text]\tGameTextForAll\n\
/hidegametextall [style]\tHideGameTextForAll\n\
/msgall [text]\tSendClientMessageToAll\n\
/playermsgall [text]\tSendPlayerMessageToAll\n\
/deathmsg [killer] [weapon]\tSendDeathMessage\n\
/weaponinfo [id]\tGetWeaponName, GetWeaponSlot\n\
/animname [index]\tGetAnimationName\n\
/explosion [type] [radius]\tCreateExplosion\n\
/nickname [name]\tIsValidNickName\n\
/nickchar [character] [1 or 0]\tAllowNickNameCharacter, IsNickNameCharacterAllowed\n\
/connectnpc\tConnectNPC (deprecated, needs samp-npc)";

static const CoreHelp_Page6[] =
    "/weather [id]\tSetWeather, GetWeather\n\
/worldtime [hour]\tSetWorldTime (through the clock), GetWorldTime\n\
/gravity [value]\tSetGravity, GetGravity\n\
/gamemodetext [text or reset]\tSetGameModeText\n\
/nametagdistance [distance]\tSetNameTagDrawDistance\n\
/chatradius [radius or off]\tLimitGlobalChatRadius\n\
/markerradius [radius or off]\tLimitPlayerMarkerRadius\n\
/playermarkers [0-2]\tShowPlayerMarkers\n\
/toggle nametags [on/off]\tShowNameTags\n\
/toggle chatfilter [on/off]\tToggleChatTextReplacement, ChatTextReplacementToggled\n\
/toggle stuntbonus [on/off]\tEnableStuntBonusForAll\n\
/toggle adminteleport [on/off]\tAllowAdminTeleport, IsAdminTeleportAllowed\n\
/toggle interiorweapons [on/off]\tAllowInteriorWeapons, AreInteriorWeaponsAllowed\n\
/toggle allanimations [on/off]\tEnableAllAnimations, AreAllAnimationsEnabled\n\
/toggle zonenames [on/off]\tEnableZoneNames\n\
/toggle entryexits off\tDisableInteriorEnterExits\n\
/toggle nametaglos off\tDisableNameTagLOS\n\
/toggle pedanims on\tUsePlayerPedAnims\n\
/coredefaults\tPut all of these back";

stock CoreHelp_GetPageCount()
{
    return sizeof(CoreHelp_Titles);
}

// Shows help page `page` (1 to CoreHelp_GetPageCount()). Returns false if there's no such page.
stock bool:CoreHelp_Show(const playerid, const page)
{
    switch (page)
    {
        case 1: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, CoreHelp_Titles[0], CoreHelp_Page1, "Close");
        case 2: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, CoreHelp_Titles[1], CoreHelp_Page2, "Close");
        case 3: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, CoreHelp_Titles[2], CoreHelp_Page3, "Close");
        case 4: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, CoreHelp_Titles[3], CoreHelp_Page4, "Close");
        case 5: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, CoreHelp_Titles[4], CoreHelp_Page5, "Close");
        case 6: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, CoreHelp_Titles[5], CoreHelp_Page6, "Close");
        default: return false;
    }
    return true;
}

CMD:corehelp(playerid, params[])
{
    new page;
    if (sscanf(params, "I(1)", page) || !CoreHelp_Show(playerid, page))
    {
        return SendUsageMessage(playerid, "/corehelp [1-%d]", CoreHelp_GetPageCount());
    }
    if (page < CoreHelp_GetPageCount())
    {
        SendInfoMessage(playerid, "More: /corehelp %d", page + 1);
    }
    return 1;
}
