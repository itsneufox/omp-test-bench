/*
    !        neufox's OMP Test Bench: Vehicle Commands (info)
    *        Created by itsneufox

    ?        Description:
             Reading a vehicle, its model, its spawn, who's in it, and the
             vehicle state open.mp keeps for each player.
*/

CMD:vehinfo(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new const modelid = GetVehicleModel(vehicleid);
    SendInfoMessage(playerid, "Vehicle %d: model %d, %d passenger seats, valid %d, dead %d, streamed in for you %d", vehicleid, modelid, GetVehicleSeats(modelid), IsValidVehicle(vehicleid), IsVehicleDead(vehicleid), IsVehicleStreamedIn(vehicleid, playerid));
    SendInfoMessage(playerid, "World %d, interior %d, paintjob %d, owner (playground) %d", GetVehicleVirtualWorld(vehicleid), GetVehicleInterior(vehicleid), GetVehiclePaintjob(vehicleid), PgVehicle_GetOwner(vehicleid));
    return 1;
}

// VEHICLE_MODEL_INFO types, for /vehmodelinfo.
static const PgVehicle_ModelInfoNames[][] =
{
    "size", "front seat", "rear seat", "petrol cap", "front wheels", "rear wheels", "middle wheels", "front bumper Z", "rear bumper Z"
};

CMD:vehmodelinfo(playerid, params[])
{
    new modelid, type;
    if (sscanf(params, "iI(0)", modelid, type) || !(0 <= type < sizeof(PgVehicle_ModelInfoNames)))
    {
        return SendUsageMessage(playerid, "/vehmodelinfo [model] [type 0-%d] (0 size, 1 front seat, 2 rear seat, 3 petrol cap, 4-6 wheels, 7-8 bumpers)", sizeof(PgVehicle_ModelInfoNames) - 1);
    }
    new Float:x, Float:y, Float:z;
    if (!GetVehicleModelInfo(modelid, VEHICLE_MODEL_INFO:type, x, y, z))
    {
        return SendErrorMessage(playerid, "GetVehicleModelInfo failed (is %d a vehicle model?).", modelid);
    }
    SendInfoMessage(playerid, "Model %d %s: %.3f, %.3f, %.3f | passenger seats: %d", modelid, PgVehicle_ModelInfoNames[type], x, y, z, GetVehicleMaxPassengers(modelid));
    return 1;
}

CMD:vehspawninfo(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new Float:x, Float:y, Float:z, Float:angle, colour1, colour2;
    if (!isnull(params))
    {
        new modelid, respawn_delay, interior;
        if (sscanf(params, "iI(-1)I(-1)I(-2)I(-2)", modelid, colour1, colour2, respawn_delay, interior))
        {
            return SendUsageMessage(playerid, "/vehspawninfo [model] [colour1] [colour2] [respawn delay] [interior] (spawns where you are; nothing: show it)");
        }
        // SetVehicleSpawnInfo takes any model, and a bad one crashes the server
        // later. Trains keep their model: their carriages belong to it.
        if (!PgVehicle_IsValidModel(modelid) || World_IsTrainModel(modelid) || World_IsTrainModel(GetVehicleModel(vehicleid)))
        {
            return SendErrorMessage(playerid, "Model must be 400-611, and trains (537, 538) can't be swapped.");
        }
        GetPlayerPos(playerid, x, y, z);
        GetPlayerFacingAngle(playerid, angle);
        SetVehicleSpawnInfo(vehicleid, modelid, x + 3.0, y, z, angle, colour1, colour2, respawn_delay, interior);
        SendInfoMessage(playerid, "The new spawn is used the next time the vehicle respawns (/vehrespawn).");
    }
    GetVehicleSpawnInfo(vehicleid, x, y, z, angle, colour1, colour2);
    SendInfoMessage(playerid, "Vehicle %d spawn: %.2f, %.2f, %.2f, angle %.1f, colours %d and %d, respawn delay %d s", vehicleid, x, y, z, angle, colour1, colour2, GetVehicleRespawnDelay(vehicleid));
    return 1;
}

CMD:vehrespawndelay(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    if (!isnull(params))
    {
        new respawn_delay;
        if (sscanf(params, "i", respawn_delay) || respawn_delay < -1)
        {
            return SendUsageMessage(playerid, "/vehrespawndelay [seconds, -1 never] (nothing: show it)");
        }
        SetVehicleRespawnDelay(vehicleid, respawn_delay);
    }
    SendInfoMessage(playerid, "Vehicle %d respawn delay: %d s | ms since respawn: %d", vehicleid, GetVehicleRespawnDelay(vehicleid), GetVehicleRespawnTick(vehicleid));
    return 1;
}

CMD:vehoccupants(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    SendInfoMessage(playerid, "Vehicle %d: driver %d, last driver %d, %d occupants, occupied %d, ever occupied %d, ms since occupied %d", vehicleid, GetVehicleDriver(vehicleid), GetVehicleLastDriver(vehicleid), CountVehicleOccupants(vehicleid), IsVehicleOccupied(vehicleid), HasVehicleBeenOccupied(vehicleid), GetVehicleOccupiedTick(vehicleid));

    new text[144];
    format(text, sizeof(text), "Seats:");
    new const seats = GetVehicleMaxPassengers(GetVehicleModel(vehicleid));
    for (new seat; seat <= seats && seat < 10; seat++)
    {
        format(text, sizeof(text), "%s %d=%d", text, seat, GetVehicleOccupant(vehicleid, seat));
    }
    SendInfoMessage(playerid, "%s (%d = empty)", text, INVALID_PLAYER_ID);
    return 1;
}

CMD:vehaircraft(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    SendInfoMessage(playerid, "Vehicle %d: landing gear %d (0 down, 1 up), Hydra reactor angle %d, train speed %.2f", vehicleid, _:GetVehicleLandingGearState(vehicleid), GetVehicleHydraReactorAngle(vehicleid), GetVehicleTrainSpeed(vehicleid));
    return 1;
}

CMD:vehplayerstate(playerid, params[])
{
    new targetid;
    if (sscanf(params, "I(-1)", targetid))
    {
        return SendUsageMessage(playerid, "/vehplayerstate [player or NPC id] (default: you)");
    }
    if (targetid == -1)
    {
        targetid = playerid;
    }
    if (!IsPlayerConnected(targetid))
    {
        return SendErrorMessage(playerid, "Player %d isn't connected.", targetid);
    }
    SendInfoMessage(playerid, "Player %d: in mod shop %d, siren %d, landing gear %d, Hydra reactor %d, train speed %.2f", targetid, IsPlayerInModShop(targetid), GetPlayerSirenState(targetid), _:GetPlayerLandingGearState(targetid), GetPlayerHydraReactorAngle(targetid), GetPlayerTrainSpeed(targetid));
    return 1;
}
