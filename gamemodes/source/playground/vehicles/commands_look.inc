/*
    !        neufox's OMP Test Bench: Vehicle Commands (look)
    *        Created by itsneufox

    ?        Description:
             Colours, paintjobs, components and number plates.
*/

// The longest number plate /vehplate takes (the docs page says 32).
#define PGVEH_PLATE_LENGTH          (32)

CMD:vehcolour(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new colour1, colour2;
    if (!isnull(params))
    {
        if (sscanf(params, "ii", colour1, colour2))
        {
            return SendUsageMessage(playerid, "/vehcolour [colour1] [colour2] (0-255; nothing: show them)");
        }
        ChangeVehicleColours(vehicleid, colour1, colour2);
    }
    GetVehicleColours(vehicleid, colour1, colour2);
    SendInfoMessage(playerid, "Vehicle %d colours: %d and %d", vehicleid, colour1, colour2);
    return 1;
}
alias:vehcolour("vehcolor")

CMD:vehpaintjob(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    if (!isnull(params))
    {
        new paintjob;
        if (sscanf(params, "i", paintjob) || !(0 <= paintjob <= 3))
        {
            return SendUsageMessage(playerid, "/vehpaintjob [0-2, or 3 to remove] (nothing: show it)");
        }
        ChangeVehiclePaintjob(vehicleid, paintjob);
    }
    SendInfoMessage(playerid, "Vehicle %d paintjob: %d", vehicleid, GetVehiclePaintjob(vehicleid));
    return 1;
}

CMD:vehcomp(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new action[8], component;
    if (isnull(params))
    {
        new text[144];
        format(text, sizeof(text), "Vehicle %d components by slot:", vehicleid);
        for (new slot; slot < 14; slot++)
        {
            new const installed = GetVehicleComponentInSlot(vehicleid, CARMODTYPE:slot);
            if (installed != 0)
            {
                format(text, sizeof(text), "%s %d=%d", text, slot, installed);
            }
        }
        SendInfoMessage(playerid, "%s", text);
        return 1;
    }
    if (sscanf(params, "s[8]i", action, component) || !(1000 <= component <= 1193))
    {
        return SendUsageMessage(playerid, "/vehcomp [add or remove] [component 1000-1193] (nothing: list them)");
    }
    if (!strcmp(action, "add", true))
    {
        if (!VehicleCanHaveComponent(GetVehicleModel(vehicleid), component))
        {
            return SendErrorMessage(playerid, "Model %d can't have component %d (VehicleCanHaveComponent).", GetVehicleModel(vehicleid), component);
        }
        AddVehicleComponent(vehicleid, component);
    }
    else if (!strcmp(action, "remove", true))
    {
        RemoveVehicleComponent(vehicleid, component);
    }
    else
    {
        return SendUsageMessage(playerid, "/vehcomp [add or remove] [component 1000-1193] (nothing: list them)");
    }
    new const CARMODTYPE:slot = GetVehicleComponentType(component);
    SendSuccessMessage(playerid, "Component %d (slot %d). Slot now holds: %d", component, _:slot, GetVehicleComponentInSlot(vehicleid, slot));
    return 1;
}

CMD:vehcancomp(playerid, params[])
{
    new component, modelid;
    if (sscanf(params, "iI(-1)", component, modelid))
    {
        return SendUsageMessage(playerid, "/vehcancomp [component] [model] (default model: your vehicle's)");
    }
    if (modelid == -1)
    {
        new const vehicleid = PgVehicle_RequireTarget(playerid);
        if (vehicleid == INVALID_VEHICLE_ID) return 1;
        modelid = GetVehicleModel(vehicleid);
    }
    SendInfoMessage(playerid, "Model %d %s have component %d (slot %d).", modelid, VehicleCanHaveComponent(modelid, component) ? ("can") : ("can't"), component, _:GetVehicleComponentType(component));
    return 1;
}

CMD:vehplate(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    if (!isnull(params))
    {
        if (strlen(params) > PGVEH_PLATE_LENGTH)
        {
            return SendErrorMessage(playerid, "Number plates are at most %d characters.", PGVEH_PLATE_LENGTH);
        }
        SetVehicleNumberPlate(vehicleid, params);
        SendInfoMessage(playerid, "Respawn (/vehrespawn) or re-stream the vehicle to see the new plate.");
    }
    new plate[PGVEH_PLATE_LENGTH + 1];
    GetVehicleNumberPlate(vehicleid, plate);
    SendInfoMessage(playerid, "Vehicle %d number plate: \"%s\"", vehicleid, plate);
    return 1;
}

CMD:vehrandcolour(playerid, params[])
{
    new modelid;
    if (sscanf(params, "i", modelid))
    {
        return SendUsageMessage(playerid, "/vehrandcolour [model]");
    }
    new colour1, colour2, colour3, colour4;
    GetRandomVehicleColourPair(modelid, colour1, colour2, colour3, colour4);
    SendInfoMessage(playerid, "A random colour set for model %d: %d, %d, %d, %d", modelid, colour1, colour2, colour3, colour4);
    return 1;
}
alias:vehrandcolour("vehrandcolor")

CMD:vehcolourhex(playerid, params[])
{
    new index, alpha;
    if (sscanf(params, "iI(255)", index, alpha))
    {
        return SendUsageMessage(playerid, "/vehcolourhex [colour index] [alpha 0-255]");
    }
    new const colour = VehicleColourIndexToColour(index, alpha);
    SendInfoMessage(playerid, "Colour %d is 0x%08x {%06x}like this", index, colour, colour >>> 8);
    return 1;
}
alias:vehcolourhex("vehcolorhex")
