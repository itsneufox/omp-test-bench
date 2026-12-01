/*
    !        neufox's Base Script: Vehicles API
    *        Created by itsneufox

    ?        Description:
             Personal vehicles: each player can spawn a few, and they're
             removed when the player leaves.

             Each player's vehicles are kept in a PawnPlus List. A List is an
             array that grows and shrinks by itself, so there's no fixed
             "slot 0, slot 1, slot 2" bookkeeping:

                 list_add(list, vehicleid);        // add to the end
                 list_size(list);                  // how many are in it
                 list_get(list, 0);                // read the first one
                 for_list(it : list)               // go through all of them
                 {
                     new vehicleid = iter_get(it);
                 }
*/
// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
#define MAX_VEHICLES_PER_PLAYER     (3)
#define VEHICLE_MODEL_MIN           (400)
#define VEHICLE_MODEL_MAX           (611)

static List:Vehicle_PlayerVehicles[MAX_PLAYERS] = { INVALID_LIST, ... };
// Vehicle IDs start at 1 and can include MAX_VEHICLES.
static Vehicle_Owner[MAX_VEHICLES + 1] = { INVALID_PLAYER_ID, ... };

forward bool:Vehicle_Destroy(const vehicleid); // Defined further down, used before that

// ==============================================================================================================================================================
// Setup (called from vehicles/main.inc)
// ==============================================================================================================================================================
stock Vehicle_InitPlayer(const playerid)
{
    if (!list_valid(Vehicle_PlayerVehicles[playerid]))
    {
        Vehicle_PlayerVehicles[playerid] = list_new();
    }
    return 1;
}

stock Vehicle_CleanupPlayer(const playerid)
{
    Vehicle_DestroyAllForPlayer(playerid);

    if (list_valid(Vehicle_PlayerVehicles[playerid]))
    {
        list_delete(Vehicle_PlayerVehicles[playerid]);
        Vehicle_PlayerVehicles[playerid] = INVALID_LIST;
    }
    return 1;
}

// ==============================================================================================================================================================
// Getters
// ==============================================================================================================================================================
stock bool:Vehicle_IsValidModel(const modelid)
{
    // Standalone train carriages cannot be destroyed by DestroyVehicle.
    return VEHICLE_MODEL_MIN <= modelid <= VEHICLE_MODEL_MAX && modelid != 569 && modelid != 570;
}

// Returns the player who spawned this vehicle, or INVALID_PLAYER_ID.
stock Vehicle_GetOwner(const vehicleid)
{
    if (!(1 <= vehicleid <= MAX_VEHICLES))
    {
        return INVALID_PLAYER_ID;
    }
    return Vehicle_Owner[vehicleid];
}

// How many vehicles this player has spawned right now.
stock Vehicle_GetCount(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS) || !list_valid(Vehicle_PlayerVehicles[playerid]))
    {
        return 0;
    }
    return list_size(Vehicle_PlayerVehicles[playerid]);
}

// Returns the player's vehicle number `index` (0 is the oldest).
stock Vehicle_GetPlayerVehicle(const playerid, const index)
{
    if (!(0 <= index < Vehicle_GetCount(playerid)))
    {
        return INVALID_VEHICLE_ID;
    }
    return list_get(Vehicle_PlayerVehicles[playerid], index);
}

// Writes a list like "model 411 (ID 12), model 522 (ID 15)" into `output`.
// Shows how to walk through a PawnPlus List with for_list.
stock Vehicle_FormatPlayerVehicles(const playerid, output[], const size = sizeof(output))
{
    if (size <= 0) return 0;
    output[0] = EOS;

    if (!(0 <= playerid < MAX_PLAYERS) || !list_valid(Vehicle_PlayerVehicles[playerid]))
    {
        return 0;
    }

    new entry[32];
    for_list(it : Vehicle_PlayerVehicles[playerid])
    {
        new const vehicleid = iter_get(it);

        if (output[0] != EOS)
        {
            strcat(output, ", ", size);
        }
        format(entry, sizeof(entry), "model %d (ID %d)", GetVehicleModel(vehicleid), vehicleid);
        strcat(output, entry, size);
    }
    return 1;
}

// ==============================================================================================================================================================
// Spawning and destroying
// ==============================================================================================================================================================

// Spawns a vehicle next to the player and puts them in the driver's seat.
// If they already have the maximum, their oldest vehicle is removed first.
// Returns the new vehicle's ID, or INVALID_VEHICLE_ID if it failed.
stock Vehicle_SpawnForPlayer(const playerid, const modelid, const colour1 = -1, const colour2 = -1)
{
    if (!IsPlayerConnected(playerid) || !Vehicle_IsValidModel(modelid))
    {
        return INVALID_VEHICLE_ID;
    }

    Vehicle_InitPlayer(playerid);

    while (Vehicle_GetCount(playerid) >= MAX_VEHICLES_PER_PLAYER)
    {
        if (!Vehicle_Destroy(Vehicle_GetPlayerVehicle(playerid, 0)))
        {
            list_remove(Vehicle_PlayerVehicles[playerid], 0);
        }
    }

    new Float:x, Float:y, Float:z, Float:angle;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);

    new const vehicleid = CreateVehicle(modelid, x, y, z + 1.0, angle, colour1, colour2, -1);
    if (vehicleid == INVALID_VEHICLE_ID || !IsValidVehicle(vehicleid))
    {
        return INVALID_VEHICLE_ID;
    }

    LinkVehicleToInterior(vehicleid, GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(vehicleid, GetPlayerVirtualWorld(playerid));
    PutPlayerInVehicle(playerid, vehicleid, 0);

    Vehicle_Owner[vehicleid] = playerid;
    list_add(Vehicle_PlayerVehicles[playerid], vehicleid);
    return vehicleid;
}

// Removes a vehicle and forgets who owned it.
stock bool:Vehicle_Destroy(const vehicleid)
{
    if (!IsValidVehicle(vehicleid))
    {
        return false;
    }

    new const ownerid = Vehicle_GetOwner(vehicleid);
    if (ownerid != INVALID_PLAYER_ID && list_valid(Vehicle_PlayerVehicles[ownerid]))
    {
        new const index = list_find(Vehicle_PlayerVehicles[ownerid], vehicleid);
        if (index != -1)
        {
            list_remove(Vehicle_PlayerVehicles[ownerid], index);
        }
    }

    Vehicle_Owner[vehicleid] = INVALID_PLAYER_ID;
    DestroyVehicle(vehicleid);
    return true;
}

stock Vehicle_DestroyAllForPlayer(const playerid)
{
    // Vehicle_Destroy removes each one from the list, so keep taking the first.
    while (Vehicle_GetCount(playerid) > 0)
    {
        new const vehicleid = Vehicle_GetPlayerVehicle(playerid, 0);

        if (!Vehicle_Destroy(vehicleid))
        {
            // Already gone somehow: just drop it from the list.
            list_remove(Vehicle_PlayerVehicles[playerid], 0);
        }
    }
    return 1;
}
