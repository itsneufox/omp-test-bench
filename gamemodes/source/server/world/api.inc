/*
    !        neufox's OMP Test Bench: World Playground API
    *        Created by itsneufox

    ?        Description:
             Test things each player can make for themselves: four vehicles
             (a motorcycle, a car, a train and a Hydra), one object and one
             actor. A player only ever has one of each; making a new one
             replaces the old one. All of it is destroyed when they leave or
             type /cleanup.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================

// The four test vehicles. Use these names instead of 0-3.
enum
{
    WORLD_VEHICLE_BIKE,
    WORLD_VEHICLE_CAR,
    WORLD_VEHICLE_TRAIN,
    WORLD_VEHICLE_HYDRA,
    WORLD_VEHICLE_COUNT
}

enum E_WORLD_VEHICLE
{
    WORLD_VEHICLE_MODEL,
    Float:WORLD_VEHICLE_X,
    Float:WORLD_VEHICLE_Y,
    Float:WORLD_VEHICLE_Z,
    Float:WORLD_VEHICLE_A,
    WORLD_VEHICLE_COLOUR1,
    WORLD_VEHICLE_COLOUR2
}

// Parked near the shell game tables in Los Santos. The train and the Hydra are
// a bit further away so the table area doesn't turn into a car park.
static const World_VehicleSpots[WORLD_VEHICLE_COUNT][E_WORLD_VEHICLE] =
{
    { 522, 2493.7583, -1683.6482, 12.9099, 270.8069, 225, 155 }, // NRG-500
    { 411, 2473.9121, -1683.4276, 13.3589, -34.5,    136, 142 }, // Infernus
    { 538, 2216.4900, -1645.4043, 17.0335, 180.0,    175, 225 }, // Brown Streak train
    { 520, 2502.2227, -1662.8390, 12.4110, 0.0,      1,   1   }  // Hydra
};

#define WORLD_OBJECT_MODEL          (1271)  // a wooden box
#define WORLD_ACTOR_SKIN            (0)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static World_Vehicles[MAX_PLAYERS][WORLD_VEHICLE_COUNT];
static World_Object[MAX_PLAYERS] = { INVALID_OBJECT_ID, ... };
static World_Actor[MAX_PLAYERS] = { INVALID_ACTOR_ID, ... };

// ==============================================================================================================================================================
// Getters
// ==============================================================================================================================================================

// The player's test vehicle in `slot` (WORLD_VEHICLE_BIKE, ...), or INVALID_VEHICLE_ID.
stock World_GetVehicle(const playerid, const slot)
{
    if (!(0 <= playerid < MAX_PLAYERS) || !(0 <= slot < WORLD_VEHICLE_COUNT))
    {
        return INVALID_VEHICLE_ID;
    }
    return World_Vehicles[playerid][slot];
}

stock World_GetVehicleModel(const slot)
{
    if (!(0 <= slot < WORLD_VEHICLE_COUNT))
    {
        return 0;
    }
    return World_VehicleSpots[slot][WORLD_VEHICLE_MODEL];
}

stock World_GetObject(const playerid)
{
    return World_Object[playerid];
}

stock World_GetActor(const playerid)
{
    return World_Actor[playerid];
}

// The player who owns a test vehicle, or INVALID_PLAYER_ID.
stock World_GetVehicleOwner(const vehicleid)
{
    if (vehicleid == INVALID_VEHICLE_ID)
    {
        return INVALID_PLAYER_ID;
    }
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        for (new slot; slot < WORLD_VEHICLE_COUNT; slot++)
        {
            if (World_Vehicles[playerid][slot] == vehicleid)
            {
                return playerid;
            }
        }
    }
    return INVALID_PLAYER_ID;
}

// ==============================================================================================================================================================
// Vehicles
// ==============================================================================================================================================================
stock bool:World_IsTrainModel(const model)
{
    return model == 537 || model == 538;
}


// Forgets the player's vehicles without destroying them (on connect).
stock World_ResetPlayer(const playerid)
{
    for (new slot; slot < WORLD_VEHICLE_COUNT; slot++)
    {
        World_Vehicles[playerid][slot] = INVALID_VEHICLE_ID;
    }
    World_Object[playerid] = INVALID_OBJECT_ID;
    World_Actor[playerid] = INVALID_ACTOR_ID;
    return 1;
}

stock World_DestroyVehicles(const playerid)
{
    for (new slot; slot < WORLD_VEHICLE_COUNT; slot++)
    {
        if (World_Vehicles[playerid][slot] != INVALID_VEHICLE_ID)
        {
            DestroyVehicle(World_Vehicles[playerid][slot]);
            World_Vehicles[playerid][slot] = INVALID_VEHICLE_ID;
        }
    }
    return 1;
}

// Replaces the player's four test vehicles. Returns how many were created.
stock World_CreateVehicles(const playerid)
{
    World_DestroyVehicles(playerid);

    new created;
    for (new slot; slot < WORLD_VEHICLE_COUNT; slot++)
    {
        new const model = World_VehicleSpots[slot][WORLD_VEHICLE_MODEL];
        new vehicleid;
        // CreateVehicle can't make trains (it returns 0): they need AddStaticVehicleEx.
        if (World_IsTrainModel(model))
        {
            vehicleid = AddStaticVehicleEx(model,
                World_VehicleSpots[slot][WORLD_VEHICLE_X], World_VehicleSpots[slot][WORLD_VEHICLE_Y],
                World_VehicleSpots[slot][WORLD_VEHICLE_Z], World_VehicleSpots[slot][WORLD_VEHICLE_A],
                World_VehicleSpots[slot][WORLD_VEHICLE_COLOUR1], World_VehicleSpots[slot][WORLD_VEHICLE_COLOUR2], -1);
        }
        else
        {
            vehicleid = CreateVehicle(model,
                World_VehicleSpots[slot][WORLD_VEHICLE_X], World_VehicleSpots[slot][WORLD_VEHICLE_Y],
                World_VehicleSpots[slot][WORLD_VEHICLE_Z], World_VehicleSpots[slot][WORLD_VEHICLE_A],
                World_VehicleSpots[slot][WORLD_VEHICLE_COLOUR1], World_VehicleSpots[slot][WORLD_VEHICLE_COLOUR2], -1, false);
        }
        // CreateVehicle returns INVALID_VEHICLE_ID when the pool is full.
        World_Vehicles[playerid][slot] = IsValidVehicle(vehicleid) ? vehicleid : INVALID_VEHICLE_ID;
        if (World_Vehicles[playerid][slot] != INVALID_VEHICLE_ID)
        {
            created++;
        }
    }
    return created;
}

// ==============================================================================================================================================================
// Object and actor
// ==============================================================================================================================================================
stock World_DestroyObject(const playerid)
{
    if (World_Object[playerid] != INVALID_OBJECT_ID)
    {
        DestroyObject(World_Object[playerid]);
        World_Object[playerid] = INVALID_OBJECT_ID;
    }
    return 1;
}

// Replaces the player's test object with a new one 5 metres east of them.
stock bool:World_CreateObject(const playerid)
{
    World_DestroyObject(playerid);

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    World_Object[playerid] = CreateObject(WORLD_OBJECT_MODEL, x + 5.0, y, z, 0.0, 0.0, 0.0);
    return World_Object[playerid] != INVALID_OBJECT_ID;
}

stock World_DestroyActor(const playerid)
{
    if (World_Actor[playerid] != INVALID_ACTOR_ID)
    {
        DestroyActor(World_Actor[playerid]);
        World_Actor[playerid] = INVALID_ACTOR_ID;
    }
    return 1;
}

// Replaces the player's test actor with a new one 8 metres east of them.
stock bool:World_CreateActor(const playerid)
{
    World_DestroyActor(playerid);

    new Float:x, Float:y, Float:z, Float:angle;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);
    World_Actor[playerid] = CreateActor(WORLD_ACTOR_SKIN, x + 8.0, y, z, angle);
    return World_Actor[playerid] != INVALID_ACTOR_ID;
}

// Destroys everything the player owns in this module.
stock World_ReleaseAll(const playerid)
{
    World_DestroyVehicles(playerid);
    World_DestroyObject(playerid);
    World_DestroyActor(playerid);
    return 1;
}

// Everything every module owns for this player: tells each module to clean up
// (see OnPlaygroundCleanup in README.md).
stock World_CleanupPlayer(const playerid)
{
    pawn_call_public("OnPlaygroundCleanup", "d", playerid);
    return 1;
}
