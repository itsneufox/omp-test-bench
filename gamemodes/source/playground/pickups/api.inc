/*
    !        neufox's OMP Test Bench: Pickups Playground API
    *        Created by itsneufox

    ?        Description:
             What each player made with the pickup commands: up to
             PICKUPPG_MAX_PICKUPS global pickups (CreatePickup or
             AddStaticPickup) and PICKUPPG_MAX_PLAYER_PICKUPS player pickups.
             The commands only act on these. Everything is destroyed on
             /pickupcleanup, /cleanup and when the player leaves.

             AddStaticPickup doesn't return the pickup's ID, so
             PickupPg_AddStatic finds it: open.mp gives a new pickup the lowest
             free ID, so it reserves that ID with CreatePickup, frees it and
             checks AddStaticPickup took it.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================
#define PICKUPPG_MAX_PICKUPS            (5)     // global pickups per player
#define PICKUPPG_MAX_PLAYER_PICKUPS     (5)     // player pickups per player
#define PICKUPPG_DEFAULT_MODEL          (1240)  // a heart (health)
#define PICKUPPG_DEFAULT_TYPE           (1)     // 1: scripted, nothing happens on its own
#define PICKUPPG_SPAWN_DISTANCE         (3.0)   // new pickups appear this far north of the player
#define PICKUPPG_MAX_TYPE               (23)
#define PICKUPPG_MAX_COORD              (20000.0)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static PickupPg_Pickups[MAX_PLAYERS][PICKUPPG_MAX_PICKUPS] = { { INVALID_PICKUP, ... }, ... };
static PickupPg_PlayerPickups[MAX_PLAYERS][PICKUPPG_MAX_PLAYER_PICKUPS] = { { INVALID_PICKUP, ... }, ... };

// ==============================================================================================================================================================
// Checks
// ==============================================================================================================================================================
stock bool:PickupPg_IsValidPlayerID(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS;
}

stock bool:PickupPg_IsModel(const modelid)
{
    return 0 <= modelid <= 19999;
}

stock bool:PickupPg_IsType(const type)
{
    return 0 <= type <= PICKUPPG_MAX_TYPE;
}

// -1 is every world.
stock bool:PickupPg_IsWorld(const world)
{
    return world >= -1;
}

stock bool:PickupPg_IsCoord(const Float:value)
{
    return -PICKUPPG_MAX_COORD <= value <= PICKUPPG_MAX_COORD;
}

// ==============================================================================================================================================================
// Global pickups
// ==============================================================================================================================================================
stock PickupPg_GetPickup(const playerid, const slot)
{
    if (!PickupPg_IsValidPlayerID(playerid) || !(0 <= slot < PICKUPPG_MAX_PICKUPS))
    {
        return INVALID_PICKUP;
    }
    return PickupPg_Pickups[playerid][slot];
}

stock PickupPg_CountPickups(const playerid)
{
    new count;
    for (new slot; slot < PICKUPPG_MAX_PICKUPS; slot++)
    {
        if (PickupPg_GetPickup(playerid, slot) != INVALID_PICKUP) count++;
    }
    return count;
}

stock bool:PickupPg_OwnsPickup(const playerid, const pickupid)
{
    if (pickupid == INVALID_PICKUP)
    {
        return false;
    }
    for (new slot; slot < PICKUPPG_MAX_PICKUPS; slot++)
    {
        if (PickupPg_GetPickup(playerid, slot) == pickupid) return true;
    }
    return false;
}

// The player whose command made this global pickup, or INVALID_PLAYER_ID.
stock PickupPg_GetPickupOwner(const pickupid)
{
    if (pickupid == INVALID_PICKUP)
    {
        return INVALID_PLAYER_ID;
    }
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        if (PickupPg_OwnsPickup(playerid, pickupid)) return playerid;
    }
    return INVALID_PLAYER_ID;
}

static stock PickupPg_FreeSlot(const playerid)
{
    for (new slot; slot < PICKUPPG_MAX_PICKUPS; slot++)
    {
        if (PickupPg_Pickups[playerid][slot] == INVALID_PICKUP) return slot;
    }
    return -1;
}

// CreatePickup for the player. Returns the pickup ID, or INVALID_PICKUP (cap
// reached, bad input or open.mp's pool is full).
stock PickupPg_Create(const playerid, const modelid, const type, const Float:x, const Float:y, const Float:z, const world = 0)
{
    if (!PickupPg_IsValidPlayerID(playerid) || !PickupPg_IsModel(modelid) || !PickupPg_IsType(type) || !PickupPg_IsWorld(world))
    {
        return INVALID_PICKUP;
    }
    new const slot = PickupPg_FreeSlot(playerid);
    if (slot == -1)
    {
        return INVALID_PICKUP;
    }
    new const pickupid = CreatePickup(modelid, type, x, y, z, world);
    PickupPg_Pickups[playerid][slot] = pickupid;
    return pickupid;
}

// AddStaticPickup for the player, keeping track of the ID it got (see the top
// of this file). Returns the pickup ID, or INVALID_PICKUP.
stock PickupPg_AddStatic(const playerid, const modelid, const type, const Float:x, const Float:y, const Float:z, const world = 0)
{
    if (!PickupPg_IsValidPlayerID(playerid) || !PickupPg_IsModel(modelid) || !PickupPg_IsType(type) || !PickupPg_IsWorld(world))
    {
        return INVALID_PICKUP;
    }
    new const slot = PickupPg_FreeSlot(playerid);
    if (slot == -1)
    {
        return INVALID_PICKUP;
    }
    new const reserved = CreatePickup(modelid, type, x, y, z, world);
    if (reserved == INVALID_PICKUP)
    {
        return INVALID_PICKUP;
    }
    DestroyPickup(reserved);
    if (!AddStaticPickup(modelid, type, x, y, z, world))
    {
        return INVALID_PICKUP;
    }
    if (!IsValidPickup(reserved) || GetPickupModel(reserved) != modelid)
    {
        // Not where it should be: it exists, but its ID is unknown.
        printf("[pickups] AddStaticPickup didn't take the lowest free ID %d", reserved);
        return INVALID_PICKUP;
    }
    PickupPg_Pickups[playerid][slot] = reserved;
    return reserved;
}

stock bool:PickupPg_Destroy(const playerid, const pickupid)
{
    if (pickupid == INVALID_PICKUP)
    {
        return false;
    }
    for (new slot; slot < PICKUPPG_MAX_PICKUPS; slot++)
    {
        if (PickupPg_GetPickup(playerid, slot) == pickupid)
        {
            DestroyPickup(pickupid);
            PickupPg_Pickups[playerid][slot] = INVALID_PICKUP;
            return true;
        }
    }
    return false;
}

stock PickupPg_DestroyAll(const playerid)
{
    for (new slot; slot < PICKUPPG_MAX_PICKUPS; slot++)
    {
        PickupPg_Destroy(playerid, PickupPg_GetPickup(playerid, slot));
    }
    return 1;
}

// ==============================================================================================================================================================
// Player pickups
// ==============================================================================================================================================================
stock PickupPg_GetPlayerPickup(const playerid, const slot)
{
    if (!PickupPg_IsValidPlayerID(playerid) || !(0 <= slot < PICKUPPG_MAX_PLAYER_PICKUPS))
    {
        return INVALID_PICKUP;
    }
    return PickupPg_PlayerPickups[playerid][slot];
}

stock PickupPg_CountPlayerPickups(const playerid)
{
    new count;
    for (new slot; slot < PICKUPPG_MAX_PLAYER_PICKUPS; slot++)
    {
        if (PickupPg_GetPlayerPickup(playerid, slot) != INVALID_PICKUP) count++;
    }
    return count;
}

stock bool:PickupPg_OwnsPlayerPickup(const playerid, const pickupid)
{
    if (pickupid == INVALID_PICKUP)
    {
        return false;
    }
    for (new slot; slot < PICKUPPG_MAX_PLAYER_PICKUPS; slot++)
    {
        if (PickupPg_GetPlayerPickup(playerid, slot) == pickupid) return true;
    }
    return false;
}

// CreatePlayerPickup. Returns the ID, or INVALID_PICKUP. open.mp returns 0
// (a valid ID) when it refuses the player, so failure is checked with
// IsValidPlayerPickup instead of the return value.
stock PickupPg_CreatePlayer(const playerid, const modelid, const type, const Float:x, const Float:y, const Float:z, const world = 0)
{
    if (!PickupPg_IsValidPlayerID(playerid) || !PickupPg_IsModel(modelid) || !PickupPg_IsType(type) || !PickupPg_IsWorld(world))
    {
        return INVALID_PICKUP;
    }
    for (new slot; slot < PICKUPPG_MAX_PLAYER_PICKUPS; slot++)
    {
        if (PickupPg_PlayerPickups[playerid][slot] == INVALID_PICKUP)
        {
            new const pickupid = CreatePlayerPickup(playerid, modelid, type, x, y, z, world);
            if (pickupid == INVALID_PICKUP || !IsValidPlayerPickup(playerid, pickupid) || PickupPg_OwnsPlayerPickup(playerid, pickupid))
            {
                return INVALID_PICKUP;
            }
            PickupPg_PlayerPickups[playerid][slot] = pickupid;
            return pickupid;
        }
    }
    return INVALID_PICKUP;
}

stock bool:PickupPg_DestroyPlayer(const playerid, const pickupid)
{
    if (pickupid == INVALID_PICKUP)
    {
        return false;
    }
    for (new slot; slot < PICKUPPG_MAX_PLAYER_PICKUPS; slot++)
    {
        if (PickupPg_GetPlayerPickup(playerid, slot) == pickupid)
        {
            DestroyPlayerPickup(playerid, pickupid);
            PickupPg_PlayerPickups[playerid][slot] = INVALID_PICKUP;
            return true;
        }
    }
    return false;
}

stock PickupPg_DestroyAllPlayer(const playerid)
{
    for (new slot; slot < PICKUPPG_MAX_PLAYER_PICKUPS; slot++)
    {
        PickupPg_DestroyPlayer(playerid, PickupPg_GetPlayerPickup(playerid, slot));
    }
    return 1;
}

// ==============================================================================================================================================================
// Players
// ==============================================================================================================================================================

// Forgets everything (a new player got this ID). Doesn't destroy anything.
stock PickupPg_ResetPlayer(const playerid)
{
    if (!PickupPg_IsValidPlayerID(playerid))
    {
        return 0;
    }
    for (new slot; slot < PICKUPPG_MAX_PICKUPS; slot++)
    {
        PickupPg_Pickups[playerid][slot] = INVALID_PICKUP;
    }
    for (new slot; slot < PICKUPPG_MAX_PLAYER_PICKUPS; slot++)
    {
        PickupPg_PlayerPickups[playerid][slot] = INVALID_PICKUP;
    }
    return 1;
}

stock PickupPg_ReleaseAll(const playerid)
{
    if (!PickupPg_IsValidPlayerID(playerid))
    {
        return 0;
    }
    PickupPg_DestroyAll(playerid);
    PickupPg_DestroyAllPlayer(playerid);
    return 1;
}

stock PickupPg_GetSpawnPos(const playerid, &Float:x, &Float:y, &Float:z)
{
    GetPlayerPos(playerid, x, y, z);
    y += PICKUPPG_SPAWN_DISTANCE;
    return 1;
}

stock bool:PickupPg_RequirePickup(const playerid, const pickupid)
{
    if (!PickupPg_OwnsPickup(playerid, pickupid))
    {
        SendErrorMessage(playerid, "Pickup %d isn't one of your pickups (/pickuplist).", pickupid);
        return false;
    }
    return true;
}

stock bool:PickupPg_RequirePlayerPickup(const playerid, const pickupid)
{
    if (!PickupPg_OwnsPlayerPickup(playerid, pickupid))
    {
        SendErrorMessage(playerid, "Player pickup %d isn't one of yours (/ppickuplist).", pickupid);
        return false;
    }
    return true;
}
