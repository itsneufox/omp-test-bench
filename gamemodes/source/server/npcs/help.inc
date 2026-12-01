/*
    !        neufox's OMP Test Bench: NPC Help
    *        Created by itsneufox

    ?        Description:
             /npchelp [page]. One page per commands_ file. When you add an NPC
             command, add a line to its page here too.
*/
static const NpcHelp_Titles[][] =
{
    "NPC help 1/6: create and claim",
    "NPC help 2/6: combat and animations",
    "NPC help 3/6: change your NPC",
    "NPC help 4/6: movement, paths, recordings, nodes",
    "NPC help 5/6: vehicles",
    "NPC help 6/6: read your NPC (/check...)"
};

static const NpcHelp_Page1[] =
    "/createnpc\tCreate an NPC with an M4 next to you (replaces your old one)\n\
/createunarmednpc\tCreate an unarmed NPC\n\
/destroynpc\tDestroy your NPC\n\
/respawnnpc\tRespawn your NPC\n\
/npckill\tKill your NPC\n\
/claimnpc [id]\tControl another NPC (admins: any NPC)\n\
/countnpcs\tHow many NPCs the server has\n\
/playgroundstatus\tIDs of everything you own\n\
/cleanup\tDestroy everything you own\n\
/worldhelp\tVehicle, object and actor commands";

static const NpcHelp_Page2[] =
    "/aim\tAim at your position\n\
/aimfire\tAim and fire at your position\n\
/hostile\tAim and fire at you, following you\n\
/guard\tAim at you without firing\n\
/friendly\tStop aiming\n\
/npcshoot\tFire one shot at you\n\
/npcmeleeattack [ms]\tMelee attack (default 1000 ms)\n\
/npcstopmelee\tStop the melee attack\n\
/applydance\tDance (ApplyAnimation, 25 s)\n\
/setdance\tDance (SetAnimation, 25 s)\n\
/getanim\tShow the current animation (/setdance only)\n\
/resetanim\tStop the animation\n\
/clearanim\tClear all animations";

static const NpcHelp_Page3[] =
    "/setweapon [id]\tWeapon (0-46)\n\
/setammo [ammo] /setammoclip [ammo]\tTotal ammo / ammo in clip\n\
/togglepanel\tHide / show this debug panel\n\
/toggleinfiniteammo /togglereload\tInfinite ammo / reloading\n\
/toggleinvulnerable\tInvulnerability\n\
/sethealth [hp] /setarmour [armour]\tHealth / armour (0-100)\n\
/setskin [id]\tSkin (0-311)\n\
/setfacingangle [angle]\tFacing angle (0-360)\n\
/facepos [x] [y] [z]\tTurn to face a point\n\
/faceme\tTurn to face you\n\
/setposhere /setrandomrot\tMove to you / random rotation\n\
/setvelocity [x] [y] [z]\tVelocity\n\
/setkeys [keys] [ud] [lr]\tKeys held\n\
/setspecialaction [id]\tSpecial action\n\
/setfightingstyle [id]\tFighting style (4, 5, 6, 7, 15, 16)\n\
/setinterior [id] /setvirtualworld [id]\tInterior / virtual world\n\
/setsurfingobject [id]\tSurf on an object\n\
/setsurfingplayerobject [id]\tSurf on a player object\n\
/setsurfingvehicle [id]\tSurf on a vehicle\n\
/setsurfingoffset [x] [y] [z]\tSurfing offset\n\
/resetsurfing\tStop surfing\n\
/setvehiclehealth [hp]\tHealth of its vehicle\n\
/setvehiclegearstate [state]\tLanding gear of its vehicle\n\
/sethydrathrusters [dir]\tHydra thrusters\n\
/settrainspeed [speed]\tTrain speed\n\
/setweaponaccuracy [accuracy]\tWeapon accuracy\n\
/setweaponclipsize [size]\tClip size\n\
/setweaponreloadtime [ms]\tReload time\n\
/setweaponshoottime [ms]\tTime between shots\n\
/setweaponskill [level]\tEvery weapon skill\n\
/setweaponstate [state]\tWeapon state";

static const NpcHelp_Page4[] =
    "/npcmove\tJog to you\n\
/npcmovetoplayer\tFollow you\n\
/npcstopmove\tStop moving\n\
/createpatrol\tStart a new patrol path (replaces yours)\n\
/addpatrolpos\tAdd your position to the path\n\
/removepatrolpoint [index]\tRemove a point\n\
/clearpatrol /deletepatrol\tEmpty / delete the path\n\
/startpatrol\tWalk the path\n\
/startplayback [name]\tPlay npcmodes/recordings/[name].rec\n\
/startplaybackex [recordid]\tPlay a loaded recording\n\
/pauseplayback [1 or 0] /stopplayback\tPause, resume / stop\n\
/npcloadrecord [name]\tLoad a recording (everyone is told)\n\
/npcunloadrecord [recordid]\tUnload one (everyone is told)\n\
/npcunloadallrecords\tUnload all (everyone is told)\n\
/npcopennode [id] /npcclosenode [id]\tOpen / close a node (needs scriptfiles/NPCs/nodes/NODES[id].DAT)\n\
/npcplaynode [id]\tFollow a navigation node\n\
/npcpausenode /npcresumenode /npcstopnode\tPause / resume / stop it\n\
/npcsetnodepoint [node] [point]\tSet a node's point (everyone is told)\n\
/npcchangenode [node] [link]\tSwitch to another node\n\
/npcupdatenodepoint [point]\tUpdate the node point\n\
/npcdestroyallpaths\tDestroy every path on the server (everyone is told)";

static const NpcHelp_Page5[] =
    "/npcenterbike [seat]\tWalk into your motorcycle\n\
/npcentercar [seat]\tWalk into your car\n\
/npcentertrain [seat]\tWalk into your train\n\
/npcenterhydra [seat]\tWalk into your Hydra\n\
/npcputinvehicle\tPut it in your vehicle (seat 1)\n\
/npcexit\tGet out of its vehicle\n\
/npcremovefromvehicle\tRemove it from its vehicle at once\n\
/setvehiclepos [x] [y] [z]\tMove its vehicle (nothing: next to you)\n\
/setvehiclerot [x] [y] [z]\tRotate its vehicle\n\
/npcusesiren [1 or 0]\tSiren\n\
/checkenterveh\tTell me when it's getting into a vehicle\n\
/stopcheckenterveh\tStop telling me\n\
/spawnvehicles\tRespawn your four test vehicles";

static const NpcHelp_Page6[] =
    "/checkpos /checkposmovingto\tPosition / where it's going\n\
/checkrot /checkfacingangle /checkvelocity\tRotation / angle / velocity\n\
/checkhealth /checkarmour /checkdead\tHealth / armour / dead?\n\
/checkskin /checkcustomskin\tSkin / custom skin\n\
/checkinterior /checkvirtualworld\tInterior / virtual world\n\
/checkspawned /checkvalid\tSpawned? / valid?\n\
/checkstreamedin /checkanystreamedin\tStreamed in for you / anyone?\n\
/checkweapon /checkweaponstate\tWeapon / weapon state\n\
/checkammo /checkclip\tAmmo / ammo in clip\n\
/checkinfiniteammo /checkreloadenabled\tInfinite ammo? / reloading on?\n\
/checkreloading /checkshooting\tReloading now? / shooting now?\n\
/checkinvulnerable /checkmeleeattacking\tInvulnerable? / meleeing?\n\
/checkweaponaccuracy /checkweaponskill\tAccuracy / skills\n\
/checkweaponclipsize /checkweaponactualclipsize\tClip size\n\
/checkweaponreloadtime /checkweaponactualreloadtime\tReload time\n\
/checkweaponshoottime\tTime between shots\n\
/checkaiming /checkaimingat /checkwhonpcaiming\tAiming? / at me? / at whom?\n\
/checkmoving /checkmovingtowardme /checkwhonpcmoving\tMoving? / to me? / to whom?\n\
/checkkeys /checkspecialaction /checkfightingstyle\tKeys / action / style\n\
/checksurfingvehicle /checksurfingobject\tWhat it surfs on\n\
/checksurfingplayerobject /checksurfingoffset\tPlayer object / offset\n\
/checkvehicle /checkvehicleid /checkvehicleseat\tIts vehicle and seat\n\
/checkvehiclehealth /checkvehiclegearstate\tVehicle health / gear\n\
/checkvehiclehydra /checkvehicletrainspeed\tThrusters / train speed\n\
/checksirenused /checkenteringvehicle\tSiren? / entering a vehicle?\n\
/checkenteringvehicleid\tWhich vehicle and seat it's getting into\n\
/checkvehiclepos /checkvehiclerot\tIts vehicle's position / rotation\n\
/checkpathcount /checkpathpoint /checkpathpointcount\tPaths\n\
/checkpathpointinrange [path] /checkvalidpath [path]\tPath checks\n\
/checkplayingplayback /checkplaybackpaused\tPlayback\n\
/checkrecordcount /checkvalidrecord [id]\tRecordings\n\
/checkplayingnode /checknodepaused /checknodeopen [id]\tNodes\n\
/checknodetype [id] /checknodepointcount [id]\tNode info\n\
/checknodepointpos [id] /checknodeinfo [id]\tNode info";

stock NpcHelp_GetPageCount()
{
    return sizeof(NpcHelp_Titles);
}

// Shows help page `page` (1 to NpcHelp_GetPageCount()). Returns false if there's no such page.
stock bool:NpcHelp_Show(const playerid, const page)
{
    switch (page)
    {
        case 1: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, NpcHelp_Titles[0], NpcHelp_Page1, "Close");
        case 2: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, NpcHelp_Titles[1], NpcHelp_Page2, "Close");
        case 3: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, NpcHelp_Titles[2], NpcHelp_Page3, "Close");
        case 4: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, NpcHelp_Titles[3], NpcHelp_Page4, "Close");
        case 5: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, NpcHelp_Titles[4], NpcHelp_Page5, "Close");
        case 6: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, NpcHelp_Titles[5], NpcHelp_Page6, "Close");
        default: return false;
    }
    return true;
}

CMD:npchelp(playerid, params[])
{
    new page;
    if (sscanf(params, "I(1)", page) || !NpcHelp_Show(playerid, page))
    {
        return SendUsageMessage(playerid, "/npchelp [1-%d]", NpcHelp_GetPageCount());
    }
    if (page < NpcHelp_GetPageCount())
    {
        SendInfoMessage(playerid, "More: /npchelp %d", page + 1);
    }
    return 1;
}
