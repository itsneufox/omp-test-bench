/*
    !        neufox's OMP Test Bench: Vehicle Commands (manage)
    *        Created by itsneufox

    ?        Description:
             Making, picking and destroying playground vehicles, the vehicle
             pool, and the two global switches.
*/

// Makes a vehicle 3 m east of the player with one of the three creating natives.
static stock PgVehicle_CreateCommand(const playerid, const params[], const how, const command[])
{
    new modelid, colour1, colour2, respawn_delay, siren;
    if (how == PGVEH_CREATE_STATIC)
    {
        if (sscanf(params, "iI(-1)I(-1)", modelid, colour1, colour2))
        {
            return SendUsageMessage(playerid, "/%s [model] [colour1] [colour2]", command);
        }
    }
    else if (sscanf(params, "iI(-1)I(-1)I(-1)I(0)", modelid, colour1, colour2, respawn_delay, siren))
    {
        return SendUsageMessage(playerid, "/%s [model] [colour1] [colour2] [respawn delay, s] [siren 0/1]", command);
    }
    if (!PgVehicle_IsValidModel(modelid))
    {
        return SendErrorMessage(playerid, "Model must be 400-611 (not the train carriages 569 and 570).");
    }
    if (PgVehicle_GetCount(playerid) >= PGVEH_MAX_PER_PLAYER)
    {
        return SendErrorMessage(playerid, "You already have %d playground vehicles. /vehdestroy one first.", PGVEH_MAX_PER_PLAYER);
    }

    new Float:x, Float:y, Float:z, Float:angle;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);
    new const vehicleid = PgVehicle_Create(playerid, modelid, x + 3.0, y, z, angle, colour1, colour2, respawn_delay, siren != 0, how);
    if (vehicleid == INVALID_VEHICLE_ID)
    {
        return SendErrorMessage(playerid, "The vehicle couldn't be created (the vehicle pool may be full).");
    }
    SetVehicleVirtualWorld(vehicleid, GetPlayerVirtualWorld(playerid));
    LinkVehicleToInterior(vehicleid, GetPlayerInterior(playerid));
    SendSuccessMessage(playerid, "Vehicle %d (model %d) created and selected.", vehicleid, modelid);
    return 1;
}

CMD:vehcreate(playerid, params[])
{
    return PgVehicle_CreateCommand(playerid, params, PGVEH_CREATE_VEHICLE, "vehcreate");
}

CMD:vehstatic(playerid, params[])
{
    return PgVehicle_CreateCommand(playerid, params, PGVEH_CREATE_STATIC, "vehstatic");
}

CMD:vehstaticex(playerid, params[])
{
    return PgVehicle_CreateCommand(playerid, params, PGVEH_CREATE_STATIC_EX, "vehstaticex");
}

CMD:vehdestroy(playerid, params[])
{
    if (!strcmp(params, "all", true) && !isnull(params))
    {
        SendSuccessMessage(playerid, "%d playground vehicles destroyed.", PgVehicle_DestroyAll(playerid));
        return 1;
    }
    new vehicleid;
    if (sscanf(params, "I(-1)", vehicleid))
    {
        return SendUsageMessage(playerid, "/vehdestroy [vehicle id or all] (default: your selected vehicle)");
    }
    if (vehicleid == -1)
    {
        vehicleid = PgVehicle_GetSelected(playerid);
    }
    if (!PgVehicle_Destroy(playerid, vehicleid))
    {
        return SendErrorMessage(playerid, "That isn't one of your playground vehicles (/vehlist).");
    }
    SendSuccessMessage(playerid, "Vehicle %d destroyed.", vehicleid);
    return 1;
}

CMD:vehcleanup(playerid, params[])
{
    SendSuccessMessage(playerid, "%d playground vehicles destroyed.", PgVehicle_DestroyAll(playerid));
    return 1;
}

CMD:vehselect(playerid, params[])
{
    new vehicleid;
    if (sscanf(params, "i", vehicleid))
    {
        return SendUsageMessage(playerid, "/vehselect [vehicle id] (yours: /vehlist)");
    }
    if (!PgVehicle_Select(playerid, vehicleid))
    {
        return SendErrorMessage(playerid, "You can only pick your own vehicles (playground, /spawnvehicles, /v) or the one you're in.");
    }
    SendSuccessMessage(playerid, "Vehicle %d (model %d) selected.", vehicleid, GetVehicleModel(vehicleid));
    return 1;
}

CMD:vehlist(playerid, params[])
{
    new text[144] = "Your playground vehicles:";
    for (new i; i < PGVEH_MAX_PER_PLAYER; i++)
    {
        new const vehicleid = PgVehicle_Get(playerid, i);
        if (vehicleid != INVALID_VEHICLE_ID)
        {
            format(text, sizeof(text), "%s %d (model %d)", text, vehicleid, GetVehicleModel(vehicleid));
        }
    }
    SendInfoMessage(playerid, "%s", text);
    SendInfoMessage(playerid, "Selected: %d | Commands act on: %d", PgVehicle_GetSelected(playerid), PgVehicle_GetTarget(playerid));
    return 1;
}

CMD:vehpool(playerid, params[])
{
    new vehicles[MAX_VEHICLES];
    new const count = GetVehicles(vehicles);
    new modelid;
    if (!sscanf(params, "i", modelid))
    {
        SendInfoMessage(playerid, "Model %d: %d on the server (GetVehicleModelCount).", modelid, GetVehicleModelCount(modelid));
    }
    SendInfoMessage(playerid, "%d vehicles, %d different models (GetVehicles, GetVehicleModelsUsed).", count, GetVehicleModelsUsed());
    return 1;
}

CMD:vehrespawn(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;
    SetVehicleToRespawn(vehicleid);
    SendSuccessMessage(playerid, "Vehicle %d respawned.", vehicleid);
    return 1;
}

// Both switches can't be undone until the server restarts, so they ask for "confirm".
CMD:vehmanualengine(playerid, params[])
{
    if (strcmp(params, "confirm", true) || isnull(params))
    {
        return SendUsageMessage(playerid, "/vehmanualengine confirm (every vehicle's engine and lights become script-controlled until the server restarts)");
    }
    ManualVehicleEngineAndLights();
    SendClientMessageToAll(COLOUR_WHITE, EMBED_BLUE "[INFO] " EMBED_WHITE "%s turned on ManualVehicleEngineAndLights (until restart). Use /vehparams to start engines.", ReturnPlayerName(playerid));
    return 1;
}

CMD:vehfriendlyfire(playerid, params[])
{
    if (strcmp(params, "confirm", true) || isnull(params))
    {
        return SendUsageMessage(playerid, "/vehfriendlyfire confirm (team mates can't damage each other's vehicles, until the server restarts)");
    }
    EnableVehicleFriendlyFire();
    SendClientMessageToAll(COLOUR_WHITE, EMBED_BLUE "[INFO] " EMBED_WHITE "%s turned on EnableVehicleFriendlyFire (until restart).", ReturnPlayerName(playerid));
    return 1;
}
