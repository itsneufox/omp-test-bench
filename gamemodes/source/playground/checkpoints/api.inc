/*
    !        neufox's OMP Test Bench: Checkpoints Playground API
    *        Created by itsneufox

    ?        Description:
             A player has one checkpoint and one race checkpoint at most
             (open.mp's rule). This remembers whether the playground set
             them, so /cpcleanup, /cleanup and leaving only disable the ones
             it set, never another module's.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================
#define CPPG_DEFAULT_RADIUS     (3.0)
#define CPPG_MIN_RADIUS         (0.5)
#define CPPG_MAX_RADIUS         (50.0)
#define CPPG_DISTANCE           (10.0)  // checkpoints go this far east of the player
#define CPPG_NEXT_DISTANCE      (30.0)  // the race checkpoint's "next" points this far east
#define CPPG_MAX_COORD          (20000.0)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static bool:CpPg_HasCheckpoint[MAX_PLAYERS];
static bool:CpPg_HasRaceCheckpoint[MAX_PLAYERS];

// ==============================================================================================================================================================
// Checks
// ==============================================================================================================================================================
stock bool:CpPg_IsValidPlayerID(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS;
}

stock bool:CpPg_IsRadius(const Float:radius)
{
    return CPPG_MIN_RADIUS <= radius <= CPPG_MAX_RADIUS;
}

stock bool:CpPg_IsCoord(const Float:value)
{
    return -CPPG_MAX_COORD <= value <= CPPG_MAX_COORD;
}

stock bool:CpPg_IsRaceType(const type)
{
    return _:CP_TYPE_GROUND_NORMAL <= type <= _:CP_TYPE_AIR_BOBBING;
}

// ==============================================================================================================================================================
// Checkpoints
// ==============================================================================================================================================================

// True if the playground set the player's current checkpoint.
stock bool:CpPg_OwnsCheckpoint(const playerid)
{
    return CpPg_IsValidPlayerID(playerid) && CpPg_HasCheckpoint[playerid];
}

stock bool:CpPg_OwnsRaceCheckpoint(const playerid)
{
    return CpPg_IsValidPlayerID(playerid) && CpPg_HasRaceCheckpoint[playerid];
}

// SetPlayerCheckpoint. Returns what it returned (false: no such player).
stock bool:CpPg_Set(const playerid, const Float:x, const Float:y, const Float:z, const Float:radius)
{
    if (!CpPg_IsValidPlayerID(playerid) || !CpPg_IsRadius(radius))
    {
        return false;
    }
    if (!SetPlayerCheckpoint(playerid, x, y, z, radius))
    {
        return false;
    }
    CpPg_HasCheckpoint[playerid] = true;
    return true;
}

// Disables the checkpoint if the playground set it.
stock bool:CpPg_Disable(const playerid)
{
    if (!CpPg_OwnsCheckpoint(playerid))
    {
        return false;
    }
    CpPg_HasCheckpoint[playerid] = false;
    DisablePlayerCheckpoint(playerid);
    return true;
}

stock bool:CpPg_SetRace(const playerid, const type, const Float:x, const Float:y, const Float:z, const Float:next_x, const Float:next_y, const Float:next_z, const Float:radius)
{
    if (!CpPg_IsValidPlayerID(playerid) || !CpPg_IsRaceType(type) || !CpPg_IsRadius(radius))
    {
        return false;
    }
    if (!SetPlayerRaceCheckpoint(playerid, CP_TYPE:type, x, y, z, next_x, next_y, next_z, radius))
    {
        return false;
    }
    CpPg_HasRaceCheckpoint[playerid] = true;
    return true;
}

stock bool:CpPg_DisableRace(const playerid)
{
    if (!CpPg_OwnsRaceCheckpoint(playerid))
    {
        return false;
    }
    CpPg_HasRaceCheckpoint[playerid] = false;
    DisablePlayerRaceCheckpoint(playerid);
    return true;
}

// ==============================================================================================================================================================
// Players
// ==============================================================================================================================================================
stock CpPg_ResetPlayer(const playerid)
{
    if (!CpPg_IsValidPlayerID(playerid))
    {
        return 0;
    }
    CpPg_HasCheckpoint[playerid] = false;
    CpPg_HasRaceCheckpoint[playerid] = false;
    return 1;
}

stock CpPg_ReleaseAll(const playerid)
{
    CpPg_Disable(playerid);
    CpPg_DisableRace(playerid);
    return 1;
}
