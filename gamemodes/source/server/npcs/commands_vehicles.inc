/*
    !        neufox's OMP Test Bench: NPC Commands (vehicles)
    *        Created by itsneufox

    ?        Description:
             NPCs and vehicles.

             Most commands act on your tracked NPC (see api.inc).
*/

CMD:npcenterbike(playerid, params[])
{
    new seatid;
    if (sscanf(params, "i", seatid))
        return SendUsageMessage(playerid, "/npcenterbike [seatid]");

    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    new vehicleid = World_GetVehicle(playerid, WORLD_VEHICLE_BIKE);
    if (vehicleid == INVALID_VEHICLE_ID)
        return SendErrorMessage(playerid, "Your motorcycle is not available.");

    if (NPC_EnterVehicle(npcid, vehicleid, seatid, NPC_MOVE_TYPE_JOG))
        SendSuccessMessage(playerid, "NPC %d is entering motorcycle (seat %d).", npcid, seatid);
    else
        SendErrorMessage(playerid, "NPC %d failed to enter motorcycle (seat %d).", npcid, seatid);

    return 1;
}

CMD:npcentercar(playerid, params[])
{
    new seatid;
    if (sscanf(params, "i", seatid))
        return SendUsageMessage(playerid, "/npcentercar [seatid]");

    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    new vehicleid = World_GetVehicle(playerid, WORLD_VEHICLE_CAR);
    if (vehicleid == INVALID_VEHICLE_ID)
        return SendErrorMessage(playerid, "Your car is not available.");

    if (NPC_EnterVehicle(npcid, vehicleid, seatid, NPC_MOVE_TYPE_JOG))
        SendSuccessMessage(playerid, "NPC %d is entering car (seat %d).", npcid, seatid);
    else
        SendErrorMessage(playerid, "NPC %d failed to enter car (seat %d).", npcid, seatid);

    return 1;
}

CMD:npcentertrain(playerid, params[])
{
    new seatid;
    if (sscanf(params, "i", seatid))
        return SendUsageMessage(playerid, "/npcentertrain [seatid]");

    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    new vehicleid = World_GetVehicle(playerid, WORLD_VEHICLE_TRAIN);
    if (vehicleid == INVALID_VEHICLE_ID)
        return SendErrorMessage(playerid, "Your train is not available.");

    if (NPC_EnterVehicle(npcid, vehicleid, seatid, NPC_MOVE_TYPE_JOG))
        SendSuccessMessage(playerid, "NPC %d is entering train (seat %d).", npcid, seatid);
    else
        SendErrorMessage(playerid, "NPC %d failed to enter train (seat %d).", npcid, seatid);

    return 1;
}

CMD:npcenterhydra(playerid, params[])
{
    new seatid;
    if (sscanf(params, "i", seatid))
        return SendUsageMessage(playerid, "/npcenterhydra [seatid]");

    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    new vehicleid = World_GetVehicle(playerid, WORLD_VEHICLE_HYDRA);
    if (vehicleid == INVALID_VEHICLE_ID)
        return SendErrorMessage(playerid, "Your hydra is not available.");

    if (NPC_EnterVehicle(npcid, vehicleid, seatid, NPC_MOVE_TYPE_JOG))
        SendSuccessMessage(playerid, "NPC %d is entering hydra (seat %d).", npcid, seatid);
    else
        SendErrorMessage(playerid, "NPC %d failed to enter hydra (seat %d).", npcid, seatid);

    return 1;
}

CMD:npcexit(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    if (NPC_ExitVehicle(npcid))
        SendSuccessMessage(playerid, "NPC %d is exiting vehicle.", npcid);
    else
        SendErrorMessage(playerid, "NPC %d failed to exit vehicle.", npcid);

    return 1;
}

CMD:checkenterveh(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    // Start monitoring if not already running
    if (!Npc_IsWatchingEntry(playerid))
    {
        Npc_StartEntryWatch(playerid);
        SendSuccessMessage(playerid, "Started monitoring NPC %d vehicle entry.", npcid);
    }
    else
    {
        SendInfoMessage(playerid, "Already monitoring NPC %d vehicle entry.", npcid);
    }
    return 1;
}

CMD:stopcheckenterveh(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    if (Npc_IsWatchingEntry(playerid))
    {
        Npc_StopEntryWatch(playerid);
        SendSuccessMessage(playerid, "Stopped monitoring NPC %d vehicle entry.", npcid);
    }
    else
    {
        SendInfoMessage(playerid, "Not currently monitoring vehicle entry.");
    }
    return 1;
}

CMD:npcusesiren(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new veh = NPC_GetVehicle(npcid);
    if (veh == INVALID_VEHICLE_ID)
        return SendInfoMessage(playerid, "NPC %d is not in any vehicle.", npcid);

    new value;
    if (sscanf(params, "i", value))
        return SendUsageMessage(playerid, "/npcusesiren [1 or 0]");
    new bool:use = value != 0;

    new bool:success = NPC_UseVehicleSiren(npcid, use);

    SendSuccessMessage(playerid, "NPC %d vehicle siren %s: %s", npcid, use ? "enabled" : "disabled", success ? "Success" : "Failed");
    return 1;
}

CMD:npcputinvehicle(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid == 0)
        return SendErrorMessage(playerid, "You are not in a vehicle.");

    new bool:success = NPC_PutInVehicle(npcid, vehicleid, 1);

    SendSuccessMessage(playerid, "NPC %d put in vehicle %d (seat 1): %s", npcid, vehicleid, success ? "Success" : "Failed");
    return 1;
}

CMD:npcremovefromvehicle(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:success = NPC_RemoveFromVehicle(npcid);

    SendSuccessMessage(playerid, "NPC %d removed from vehicle: %s", npcid, success ? "Success" : "Failed");
    return 1;
}

// Moves the NPC's vehicle (with the NPC in it). No coordinates: next to you.
CMD:setvehiclepos(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    if (NPC_GetVehicle(npcid) == INVALID_VEHICLE_ID)
        return SendErrorMessage(playerid, "NPC %d isn't in a vehicle.", npcid);

    new Float:x, Float:y, Float:z;
    if (isnull(params))
    {
        GetPlayerPos(playerid, x, y, z);
        x += 4.0;
    }
    else if (sscanf(params, "fff", x, y, z))
    {
        return SendUsageMessage(playerid, "/setvehiclepos [x] [y] [z] (nothing: next to you)");
    }

    if (!NPC_SetVehiclePos(npcid, x, y, z))
        return SendErrorMessage(playerid, "Failed to move NPC %d's vehicle.", npcid);

    SendSuccessMessage(playerid, "NPC %d's vehicle moved to %.2f, %.2f, %.2f", npcid, x, y, z);
    return 1;
}

CMD:setvehiclerot(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    if (NPC_GetVehicle(npcid) == INVALID_VEHICLE_ID)
        return SendErrorMessage(playerid, "NPC %d isn't in a vehicle.", npcid);

    new Float:x, Float:y, Float:z;
    if (sscanf(params, "fff", x, y, z))
        return SendUsageMessage(playerid, "/setvehiclerot [x] [y] [z]");

    if (!NPC_SetVehicleRot(npcid, x, y, z))
        return SendErrorMessage(playerid, "Failed to rotate NPC %d's vehicle.", npcid);

    SendSuccessMessage(playerid, "NPC %d's vehicle rotation set to %.1f, %.1f, %.1f", npcid, x, y, z);
    return 1;
}
