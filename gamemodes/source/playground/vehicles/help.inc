/*
    !        neufox's OMP Test Bench: Vehicles Help
    *        Created by itsneufox

    ?        Description:
             /vehhelp [page]. One page per commands_ file. When you add a
             vehicle command, add a line to its page here too.
*/
static const PgVehicleHelp_Titles[][] =
{
    "Vehicle help 1/4: make, pick, destroy",
    "Vehicle help 2/4: state (nothing after a command shows it)",
    "Vehicle help 3/4: colours, paintjobs, components, plates",
    "Vehicle help 4/4: info, spawn, occupants"
};

static const PgVehicleHelp_Page1[] =
    "/vehcreate [model] [c1] [c2] [delay] [siren]\tCreateVehicle (trains: AddStaticVehicleEx)\n\
/vehstatic [model] [c1] [c2]\tAddStaticVehicle\n\
/vehstaticex [model] [c1] [c2] [delay] [siren]\tAddStaticVehicleEx\n\
/vehselect [id]\tPick the vehicle commands act on (default: the one you're in)\n\
/vehlist\tYour playground vehicles (at most 3)\n\
/vehdestroy [id or all]\tDestroyVehicle (only your playground vehicles)\n\
/vehcleanup\tDestroy all your playground vehicles\n\
/vehrespawn\tSetVehicleToRespawn\n\
/vehpool [model]\tGetVehicles, GetVehicleModelsUsed, GetVehicleModelCount\n\
/vehmanualengine confirm\tManualVehicleEngineAndLights (until restart)\n\
/vehfriendlyfire confirm\tEnableVehicleFriendlyFire (until restart)";

static const PgVehicleHelp_Page2[] =
    "/vehpos [x y z or here]\tGet/SetVehiclePos\n\
/vehangle [angle]\tGet/SetVehicleZAngle\n\
/vehrot\tGetVehicleRotationQuat, GetVehicleRotation, GetVehicleMatrix\n\
/vehdist [x y z]\tGetVehicleDistanceFromPoint (default: from you)\n\
/vehvel [x y z]\tGet/SetVehicleVelocity\n\
/vehangvel [x y z]\tSetVehicleAngularVelocity\n\
/vehhealth [hp]\tGet/SetVehicleHealth, IsVehicleDead\n\
/vehrepair\tRepairVehicle\n\
/vehdamage [panels doors lights tyres]\tGetVehicleDamageStatus, UpdateVehicleDamageStatus\n\
/vehvw [world]\tGet/SetVehicleVirtualWorld\n\
/vehint [interior]\tLinkVehicleToInterior, GetVehicleInterior\n\
/vehparams [engine ... objective]\tGet/SetVehicleParamsEx\n\
/vehdoors [fl fr rl rr]\tGet/SetVehicleParamsCarDoors\n\
/vehwindows [fl fr rl rr]\tGet/SetVehicleParamsCarWindows\n\
/vehsiren [1 or 0]\tSet/GetVehicleParamsSirenState, GetVehicleSirenState\n\
/vehsirenfit [1 or 0]\tToggleVehicleSirenEnabled, IsVehicleSirenEnabled\n\
/vehobjective [objective] [doors]\tSetVehicleParamsForPlayer (you only)\n\
/vehtrailer [attach id or detach]\tAttach/DetachTrailer, IsTrailerAttached, GetVehicleTrailer/Cab";

static const PgVehicleHelp_Page3[] =
    "/vehcolour [c1 c2]\tChangeVehicleColours, GetVehicleColours\n\
/vehpaintjob [0-3]\tChangeVehiclePaintjob, GetVehiclePaintjob\n\
/vehcomp [add or remove] [id]\tAdd/RemoveVehicleComponent, GetVehicleComponentInSlot/Type\n\
/vehcancomp [component] [model]\tVehicleCanHaveComponent\n\
/vehplate [text]\tSet/GetVehicleNumberPlate\n\
/vehrandcolour [model]\tGetRandomVehicleColourPair\n\
/vehcolourhex [index] [alpha]\tVehicleColourIndexToColour";

static const PgVehicleHelp_Page4[] =
    "/vehinfo\tModel, seats, valid, dead, streamed in, world, interior, paintjob\n\
/vehmodelinfo [model] [type]\tGetVehicleModelInfo, GetVehicleMaxPassengers\n\
/vehspawninfo [model c1 c2 delay int]\tGet/SetVehicleSpawnInfo (spawn where you are)\n\
/vehrespawndelay [s]\tGet/SetVehicleRespawnDelay, GetVehicleRespawnTick\n\
/vehoccupants\tDriver, last driver, occupants, occupied, ticks\n\
/vehaircraft\tLanding gear, Hydra reactor angle, train speed\n\
/vehplayerstate [player]\tIsPlayerInModShop, GetPlayerSiren/LandingGear/HydraReactor/TrainSpeed";

stock PgVehicleHelp_GetPageCount()
{
    return sizeof(PgVehicleHelp_Titles);
}

// Shows help page `page` (1 to PgVehicleHelp_GetPageCount()). False if there's no such page.
stock bool:PgVehicleHelp_Show(const playerid, const page)
{
    switch (page)
    {
        case 1: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PgVehicleHelp_Titles[0], PgVehicleHelp_Page1, "Close");
        case 2: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PgVehicleHelp_Titles[1], PgVehicleHelp_Page2, "Close");
        case 3: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PgVehicleHelp_Titles[2], PgVehicleHelp_Page3, "Close");
        case 4: ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, PgVehicleHelp_Titles[3], PgVehicleHelp_Page4, "Close");
        default: return false;
    }
    return true;
}

CMD:vehhelp(playerid, params[])
{
    new page;
    if (sscanf(params, "I(1)", page) || !PgVehicleHelp_Show(playerid, page))
    {
        return SendUsageMessage(playerid, "/vehhelp [1-%d]", PgVehicleHelp_GetPageCount());
    }
    if (page < PgVehicleHelp_GetPageCount())
    {
        SendInfoMessage(playerid, "More: /vehhelp %d", page + 1);
    }
    return 1;
}
