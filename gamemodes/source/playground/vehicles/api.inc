/*
    !        neufox's OMP Test Bench: Vehicles Playground API
    *        Created by itsneufox

    ?        Description:
             Each player can make a few vehicles of their own to try the
             vehicle natives on. This file remembers whose they are and
             which one the player's commands act on (their "target"):

             - the vehicle they're sitting in, or else
             - the one they picked with /vehselect (a new vehicle is picked
               automatically).

             Players may pick their own playground vehicles, their four
             /spawnvehicles test vehicles and their /v vehicles. Only
             playground vehicles can be destroyed from here.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================

// How many playground vehicles a player can have at once.
#define PGVEH_MAX_PER_PLAYER        (3)

// Which native makes the vehicle.
enum
{
    PGVEH_CREATE_VEHICLE,       // CreateVehicle (trains still use AddStaticVehicleEx)
    PGVEH_CREATE_STATIC,        // AddStaticVehicle
    PGVEH_CREATE_STATIC_EX      // AddStaticVehicleEx
}

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static PgVehicle_Owned[MAX_PLAYERS][PGVEH_MAX_PER_PLAYER] = { { INVALID_VEHICLE_ID, ... }, ... };
static PgVehicle_Selected[MAX_PLAYERS] = { INVALID_VEHICLE_ID, ... };

// ==============================================================================================================================================================
// Getters
// ==============================================================================================================================================================
static stock bool:PgVehicle_IsPlayerIndexValid(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS;
}

// Models the playground accepts: 400-611 without the train carriages (569,
// 570), which DestroyVehicle can't remove on their own.
stock bool:PgVehicle_IsValidModel(const modelid)
{
    return Vehicle_IsValidModel(modelid);
}

// The playground vehicle in the player's slot `index` (0 to PGVEH_MAX_PER_PLAYER - 1), or INVALID_VEHICLE_ID.
stock PgVehicle_Get(const playerid, const index)
{
    if (!PgVehicle_IsPlayerIndexValid(playerid) || !(0 <= index < PGVEH_MAX_PER_PLAYER))
    {
        return INVALID_VEHICLE_ID;
    }
    return PgVehicle_Owned[playerid][index];
}

stock PgVehicle_GetCount(const playerid)
{
    new count;
    for (new i; i < PGVEH_MAX_PER_PLAYER; i++)
    {
        if (PgVehicle_Get(playerid, i) != INVALID_VEHICLE_ID)
        {
            count++;
        }
    }
    return count;
}

// The player who made this playground vehicle, or INVALID_PLAYER_ID.
stock PgVehicle_GetOwner(const vehicleid)
{
    if (vehicleid == INVALID_VEHICLE_ID || vehicleid == 0)
    {
        return INVALID_PLAYER_ID;
    }
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        for (new i; i < PGVEH_MAX_PER_PLAYER; i++)
        {
            if (PgVehicle_Owned[playerid][i] == vehicleid)
            {
                return playerid;
            }
        }
    }
    return INVALID_PLAYER_ID;
}

// True if the player's commands may act on this vehicle: one of their
// playground, /spawnvehicles or /v vehicles, or the one they're sitting in.
stock bool:PgVehicle_CanUse(const playerid, const vehicleid)
{
    if (!PgVehicle_IsPlayerIndexValid(playerid) || vehicleid == 0 || !IsValidVehicle(vehicleid))
    {
        return false;
    }
    return PgVehicle_GetOwner(vehicleid) == playerid
        || World_GetVehicleOwner(vehicleid) == playerid
        || Vehicle_GetOwner(vehicleid) == playerid
        || GetPlayerVehicleID(playerid) == vehicleid;
}

stock PgVehicle_GetSelected(const playerid)
{
    if (!PgVehicle_IsPlayerIndexValid(playerid))
    {
        return INVALID_VEHICLE_ID;
    }
    return PgVehicle_Selected[playerid];
}

// Picks the vehicle the player's commands act on. False if they can't use it.
stock bool:PgVehicle_Select(const playerid, const vehicleid)
{
    if (!PgVehicle_CanUse(playerid, vehicleid))
    {
        return false;
    }
    PgVehicle_Selected[playerid] = vehicleid;
    return true;
}

// The vehicle the player's commands act on (see the top of this file), or INVALID_VEHICLE_ID.
stock PgVehicle_GetTarget(const playerid)
{
    if (!PgVehicle_IsPlayerIndexValid(playerid))
    {
        return INVALID_VEHICLE_ID;
    }
    new const inside = GetPlayerVehicleID(playerid);
    if (inside != 0 && IsValidVehicle(inside))
    {
        return inside;
    }
    if (PgVehicle_CanUse(playerid, PgVehicle_Selected[playerid]))
    {
        return PgVehicle_Selected[playerid];
    }
    PgVehicle_Selected[playerid] = INVALID_VEHICLE_ID;
    return INVALID_VEHICLE_ID;
}

// Like PgVehicle_GetTarget, but tells the player when there's none.
stock PgVehicle_RequireTarget(const playerid)
{
    new const vehicleid = PgVehicle_GetTarget(playerid);
    if (vehicleid == INVALID_VEHICLE_ID)
    {
        SendErrorMessage(playerid, "No vehicle to use: get in one, /vehcreate one or /vehselect [id].");
    }
    return vehicleid;
}

// ==============================================================================================================================================================
// Creating and destroying
// ==============================================================================================================================================================

// Makes a playground vehicle for the player and picks it. Trains always use
// AddStaticVehicleEx (CreateVehicle can't make them). Returns the vehicle ID,
// or INVALID_VEHICLE_ID (bad model, the player already has
// PGVEH_MAX_PER_PLAYER, or the pool is full).
stock PgVehicle_Create(const playerid, const modelid, const Float:x, const Float:y, const Float:z, const Float:angle, const colour1 = -1, const colour2 = -1, const respawn_delay = -1, const bool:siren = false, const how = PGVEH_CREATE_VEHICLE)
{
    if (!PgVehicle_IsPlayerIndexValid(playerid) || !PgVehicle_IsValidModel(modelid))
    {
        return INVALID_VEHICLE_ID;
    }

    new slot = -1;
    for (new i; i < PGVEH_MAX_PER_PLAYER; i++)
    {
        if (PgVehicle_Owned[playerid][i] == INVALID_VEHICLE_ID)
        {
            slot = i;
            break;
        }
    }
    if (slot == -1)
    {
        return INVALID_VEHICLE_ID;
    }

    new vehicleid;
    if (how == PGVEH_CREATE_STATIC)
    {
        vehicleid = AddStaticVehicle(modelid, x, y, z, angle, colour1, colour2);
    }
    else if (how == PGVEH_CREATE_STATIC_EX || World_IsTrainModel(modelid))
    {
        vehicleid = AddStaticVehicleEx(modelid, x, y, z, angle, colour1, colour2, respawn_delay, siren);
    }
    else
    {
        vehicleid = CreateVehicle(modelid, x, y, z, angle, colour1, colour2, respawn_delay, siren);
    }
    if (vehicleid == 0 || !IsValidVehicle(vehicleid))
    {
        return INVALID_VEHICLE_ID;
    }

    PgVehicle_Owned[playerid][slot] = vehicleid;
    PgVehicle_Selected[playerid] = vehicleid;
    return vehicleid;
}

// Destroys one of the player's playground vehicles. False if it isn't theirs.
stock bool:PgVehicle_Destroy(const playerid, const vehicleid)
{
    if (!PgVehicle_IsPlayerIndexValid(playerid) || vehicleid == INVALID_VEHICLE_ID)
    {
        return false;
    }
    for (new i; i < PGVEH_MAX_PER_PLAYER; i++)
    {
        if (PgVehicle_Owned[playerid][i] == vehicleid)
        {
            DestroyVehicle(vehicleid);
            PgVehicle_Owned[playerid][i] = INVALID_VEHICLE_ID;
            if (PgVehicle_Selected[playerid] == vehicleid)
            {
                PgVehicle_Selected[playerid] = INVALID_VEHICLE_ID;
            }
            return true;
        }
    }
    return false;
}

// Destroys all of the player's playground vehicles. Returns how many.
stock PgVehicle_DestroyAll(const playerid)
{
    if (!PgVehicle_IsPlayerIndexValid(playerid))
    {
        return 0;
    }
    new count;
    for (new i; i < PGVEH_MAX_PER_PLAYER; i++)
    {
        if (PgVehicle_Owned[playerid][i] != INVALID_VEHICLE_ID)
        {
            DestroyVehicle(PgVehicle_Owned[playerid][i]);
            PgVehicle_Owned[playerid][i] = INVALID_VEHICLE_ID;
            count++;
        }
    }
    PgVehicle_Selected[playerid] = INVALID_VEHICLE_ID;
    return count;
}
