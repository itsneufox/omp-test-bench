/*
    !        neufox's OMP Test Bench: Vehicle Commands (state)
    *        Created by itsneufox

    ?        Description:
             Position, rotation, velocity, health, damage, world, params,
             doors, windows, sirens and trailers. Without values a command
             shows the current state; with values it sets it.

             Every command acts on your target vehicle (see api.inc).
*/

CMD:vehpos(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new Float:x, Float:y, Float:z;
    if (!isnull(params))
    {
        if (!strcmp(params, "here", true))
        {
            GetPlayerPos(playerid, x, y, z);
            x += 3.0;
        }
        else if (sscanf(params, "fff", x, y, z))
        {
            return SendUsageMessage(playerid, "/vehpos [x y z or here] (nothing: show it)");
        }
        SetVehiclePos(vehicleid, x, y, z);
    }
    GetVehiclePos(vehicleid, x, y, z);
    SendInfoMessage(playerid, "Vehicle %d position: %.2f, %.2f, %.2f", vehicleid, x, y, z);
    return 1;
}

CMD:vehangle(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new Float:angle;
    if (!isnull(params))
    {
        if (sscanf(params, "f", angle))
        {
            return SendUsageMessage(playerid, "/vehangle [angle] (nothing: show it)");
        }
        SetVehicleZAngle(vehicleid, angle);
    }
    GetVehicleZAngle(vehicleid, angle);
    SendInfoMessage(playerid, "Vehicle %d Z angle: %.2f", vehicleid, angle);
    return 1;
}

CMD:vehrot(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new Float:w, Float:x, Float:y, Float:z;
    GetVehicleRotationQuat(vehicleid, w, x, y, z);
    SendInfoMessage(playerid, "Vehicle %d quaternion (w, x, y, z): %.3f, %.3f, %.3f, %.3f", vehicleid, w, x, y, z);
    GetVehicleRotation(vehicleid, x, y, z);
    SendInfoMessage(playerid, "Euler rotation: %.2f, %.2f, %.2f", x, y, z);
    new Float:rx, Float:ry, Float:rz, Float:ux, Float:uy, Float:uz, Float:ax, Float:ay, Float:az;
    GetVehicleMatrix(vehicleid, rx, ry, rz, ux, uy, uz, ax, ay, az);
    SendInfoMessage(playerid, "Matrix right %.2f %.2f %.2f | up %.2f %.2f %.2f | at %.2f %.2f %.2f", rx, ry, rz, ux, uy, uz, ax, ay, az);
    return 1;
}

CMD:vehdist(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new Float:x, Float:y, Float:z;
    if (isnull(params))
    {
        GetPlayerPos(playerid, x, y, z);
    }
    else if (sscanf(params, "fff", x, y, z))
    {
        return SendUsageMessage(playerid, "/vehdist [x y z] (nothing: from you)");
    }
    SendInfoMessage(playerid, "Vehicle %d is %.2f m from %.2f, %.2f, %.2f", vehicleid, GetVehicleDistanceFromPoint(vehicleid, x, y, z), x, y, z);
    return 1;
}

CMD:vehvel(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new Float:x, Float:y, Float:z;
    if (!isnull(params))
    {
        if (sscanf(params, "fff", x, y, z))
        {
            return SendUsageMessage(playerid, "/vehvel [x y z] (nothing: show it; no effect on empty vehicles)");
        }
        SetVehicleVelocity(vehicleid, x, y, z);
    }
    GetVehicleVelocity(vehicleid, x, y, z);
    SendInfoMessage(playerid, "Vehicle %d velocity: %.3f, %.3f, %.3f", vehicleid, x, y, z);
    return 1;
}

CMD:vehangvel(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new Float:x, Float:y, Float:z;
    if (sscanf(params, "fff", x, y, z))
    {
        return SendUsageMessage(playerid, "/vehangvel [x y z] (no effect on empty vehicles)");
    }
    SetVehicleAngularVelocity(vehicleid, x, y, z);
    SendSuccessMessage(playerid, "Vehicle %d angular velocity set to %.3f, %.3f, %.3f", vehicleid, x, y, z);
    return 1;
}

CMD:vehhealth(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new Float:health;
    if (!isnull(params))
    {
        if (sscanf(params, "f", health))
        {
            return SendUsageMessage(playerid, "/vehhealth [health] (1000 is full; nothing: show it)");
        }
        SetVehicleHealth(vehicleid, health);
    }
    GetVehicleHealth(vehicleid, health);
    SendInfoMessage(playerid, "Vehicle %d health: %.1f | dead: %s", vehicleid, health, IsVehicleDead(vehicleid) ? ("yes") : ("no"));
    return 1;
}

CMD:vehrepair(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;
    RepairVehicle(vehicleid);
    SendSuccessMessage(playerid, "Vehicle %d repaired (health and visual damage).", vehicleid);
    return 1;
}

CMD:vehdamage(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new VEHICLE_PANEL_STATUS:panels, VEHICLE_DOOR_STATUS:doors, VEHICLE_LIGHT_STATUS:lights, VEHICLE_TYRE_STATUS:tyres;
    if (!isnull(params))
    {
        new p, d, l, t;
        if (sscanf(params, "iiii", p, d, l, t))
        {
            return SendUsageMessage(playerid, "/vehdamage [panels] [doors] [lights] [tyres] (bit sets; 0 0 0 0 repairs; nothing: show it)");
        }
        UpdateVehicleDamageStatus(vehicleid, VEHICLE_PANEL_STATUS:p, VEHICLE_DOOR_STATUS:d, VEHICLE_LIGHT_STATUS:l, VEHICLE_TYRE_STATUS:t);
    }
    GetVehicleDamageStatus(vehicleid, panels, doors, lights, tyres);
    SendInfoMessage(playerid, "Vehicle %d damage: panels %d, doors %d, lights %d, tyres %d", vehicleid, _:panels, _:doors, _:lights, _:tyres);
    return 1;
}

CMD:vehvw(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    if (!isnull(params))
    {
        new world;
        if (sscanf(params, "i", world))
        {
            return SendUsageMessage(playerid, "/vehvw [virtual world] (nothing: show it)");
        }
        SetVehicleVirtualWorld(vehicleid, world);
    }
    SendInfoMessage(playerid, "Vehicle %d virtual world: %d (yours: %d)", vehicleid, GetVehicleVirtualWorld(vehicleid), GetPlayerVirtualWorld(playerid));
    return 1;
}

CMD:vehint(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    if (!isnull(params))
    {
        new interior;
        if (sscanf(params, "i", interior))
        {
            return SendUsageMessage(playerid, "/vehint [interior] (nothing: show it)");
        }
        LinkVehicleToInterior(vehicleid, interior);
    }
    SendInfoMessage(playerid, "Vehicle %d interior: %d (yours: %d)", vehicleid, GetVehicleInterior(vehicleid), GetPlayerInterior(playerid));
    return 1;
}

CMD:vehparams(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new engine, lights, alarm, doors, bonnet, boot, objective;
    if (!isnull(params))
    {
        new set[7];
        if (sscanf(params, "iI(-1)I(-1)I(-1)I(-1)I(-1)I(-1)", set[0], set[1], set[2], set[3], set[4], set[5], set[6]))
        {
            return SendUsageMessage(playerid, "/vehparams [engine] [lights] [alarm] [doors] [bonnet] [boot] [objective] (1 on, 0 off, -1 unchanged)");
        }
        // SetVehicleParamsEx stores -1 as "unset", so keep the current value instead.
        GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
        SetVehicleParamsEx(vehicleid,
            set[0] == -1 ? engine : set[0], set[1] == -1 ? lights : set[1], set[2] == -1 ? alarm : set[2], set[3] == -1 ? doors : set[3],
            set[4] == -1 ? bonnet : set[4], set[5] == -1 ? boot : set[5], set[6] == -1 ? objective : set[6]);
    }
    GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    SendInfoMessage(playerid, "Vehicle %d: engine %d, lights %d, alarm %d, doors %d, bonnet %d, boot %d, objective %d (-1 = never set)", vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    return 1;
}

CMD:vehdoors(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new fl, fr, rl, rr;
    if (!isnull(params))
    {
        new set[4];
        if (sscanf(params, "iI(-1)I(-1)I(-1)", set[0], set[1], set[2], set[3]))
        {
            return SendUsageMessage(playerid, "/vehdoors [front left] [front right] [rear left] [rear right] (1 open, 0 closed, -1 unchanged)");
        }
        // -1 is stored as "unset", so keep the current value instead.
        GetVehicleParamsCarDoors(vehicleid, fl, fr, rl, rr);
        SetVehicleParamsCarDoors(vehicleid, set[0] == -1 ? fl : set[0], set[1] == -1 ? fr : set[1], set[2] == -1 ? rl : set[2], set[3] == -1 ? rr : set[3]);
    }
    GetVehicleParamsCarDoors(vehicleid, fl, fr, rl, rr);
    SendInfoMessage(playerid, "Vehicle %d doors: %d %d %d %d (1 open, 0 closed, -1 never set)", vehicleid, fl, fr, rl, rr);
    return 1;
}

CMD:vehwindows(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new fl, fr, rl, rr;
    if (!isnull(params))
    {
        new set[4];
        if (sscanf(params, "iI(-1)I(-1)I(-1)", set[0], set[1], set[2], set[3]))
        {
            return SendUsageMessage(playerid, "/vehwindows [front left] [front right] [rear left] [rear right] (0 open, 1 closed, -1 unchanged)");
        }
        // -1 is stored as "unset", so keep the current value instead.
        GetVehicleParamsCarWindows(vehicleid, fl, fr, rl, rr);
        SetVehicleParamsCarWindows(vehicleid, set[0] == -1 ? fl : set[0], set[1] == -1 ? fr : set[1], set[2] == -1 ? rl : set[2], set[3] == -1 ? rr : set[3]);
    }
    GetVehicleParamsCarWindows(vehicleid, fl, fr, rl, rr);
    SendInfoMessage(playerid, "Vehicle %d windows: %d %d %d %d (0 open, 1 closed, -1 never set)", vehicleid, fl, fr, rl, rr);
    return 1;
}

CMD:vehsiren(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    if (!isnull(params))
    {
        new on;
        if (sscanf(params, "i", on) || !(0 <= on <= 1))
        {
            return SendUsageMessage(playerid, "/vehsiren [1 or 0] (SetVehicleParamsSirenState; nothing: show it)");
        }
        SetVehicleParamsSirenState(vehicleid, on != 0);
    }
    SendInfoMessage(playerid, "Vehicle %d siren param: %d (-1 never set) | driver's siren: %d | siren fitted: %d", vehicleid, GetVehicleParamsSirenState(vehicleid), GetVehicleSirenState(vehicleid), IsVehicleSirenEnabled(vehicleid));
    return 1;
}

CMD:vehsirenfit(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    if (!isnull(params))
    {
        new on;
        if (sscanf(params, "i", on) || !(0 <= on <= 1))
        {
            return SendUsageMessage(playerid, "/vehsirenfit [1 or 0] (ToggleVehicleSirenEnabled; nothing: show it)");
        }
        ToggleVehicleSirenEnabled(vehicleid, on != 0);
    }
    SendInfoMessage(playerid, "Vehicle %d siren fitted: %s", vehicleid, IsVehicleSirenEnabled(vehicleid) ? ("yes") : ("no"));
    return 1;
}

CMD:vehobjective(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new objective, doors;
    if (sscanf(params, "iI(-1)", objective, doors) || !(-1 <= objective <= 1) || !(-1 <= doors <= 1))
    {
        return SendUsageMessage(playerid, "/vehobjective [objective 1/0] [doors locked 1/0] (only for you; -1 unchanged)");
    }
    if (!SetVehicleParamsForPlayer(vehicleid, playerid, objective, doors))
    {
        return SendErrorMessage(playerid, "SetVehicleParamsForPlayer failed.");
    }
    SendSuccessMessage(playerid, "Vehicle %d, for you only: objective %d, doors %d", vehicleid, objective, doors);
    return 1;
}

CMD:vehtrailer(playerid, params[])
{
    new const vehicleid = PgVehicle_RequireTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID) return 1;

    new action[8], trailerid;
    if (!isnull(params))
    {
        if (sscanf(params, "s[8]I(-1)", action, trailerid))
        {
            return SendUsageMessage(playerid, "/vehtrailer [attach (trailer id) or detach] (nothing: show it)");
        }
        if (!strcmp(action, "attach", true))
        {
            if (trailerid == vehicleid || !PgVehicle_CanUse(playerid, trailerid))
            {
                return SendErrorMessage(playerid, "The trailer must be another vehicle of yours (/vehlist).");
            }
            AttachTrailerToVehicle(trailerid, vehicleid);
        }
        else if (!strcmp(action, "detach", true))
        {
            DetachTrailerFromVehicle(vehicleid);
        }
        else
        {
            return SendUsageMessage(playerid, "/vehtrailer [attach (trailer id) or detach] (nothing: show it)");
        }
    }
    SendInfoMessage(playerid, "Vehicle %d: trailer attached %s, trailer %d, cab %d", vehicleid, IsTrailerAttachedToVehicle(vehicleid) ? ("yes") : ("no"), GetVehicleTrailer(vehicleid), GetVehicleCab(vehicleid));
    return 1;
}
