/*
    !        neufox's OMP Test Bench: Gangzones Playground API
    *        Created by itsneufox

    ?        Description:
             The gang zones players made with /gzcreate (global zones, one
             pool of 1024 for the server) and /pgzcreate (player zones, 1024
             per player). The "selected" zone is the one the /gz commands
             change. Everything is destroyed when the owner leaves, types
             /gzcleanup or /cleanup.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================
#define GZ_MAX_GLOBAL_PER_PLAYER    (10)
#define GZ_MAX_GLOBAL_TOTAL         (256)
#define GZ_MAX_PLAYER_ZONES         (20)

// /gzcreate and /pgzcreate: side of the square around the player.
#define GZ_DEFAULT_SIZE             (100.0)
#define GZ_MIN_SIZE                 (10.0)
#define GZ_MAX_SIZE                 (2000.0)

// Colour a new zone is shown in (red, half transparent).
#define GZ_DEFAULT_COLOUR           (0xFF000088)

#define GZ_KIND_NONE                (0)
#define GZ_KIND_GLOBAL              (1)
#define GZ_KIND_PLAYER              (2)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static Gz_Owner[MAX_GANG_ZONES] = { INVALID_PLAYER_ID, ... };
static Gz_GlobalTotal;
static Gz_PlayerZones[MAX_PLAYERS][GZ_MAX_PLAYER_ZONES];
static Gz_PlayerZoneCount[MAX_PLAYERS];
static Gz_SelectedKind[MAX_PLAYERS];
static Gz_SelectedId[MAX_PLAYERS];

static stock bool:Gz_IsPlayerIndex(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS;
}

// ==============================================================================================================================================================
// Global zones
// ==============================================================================================================================================================

// Who made the global zone, or INVALID_PLAYER_ID.
stock Gz_GetOwner(const zoneid)
{
    if (!(0 <= zoneid < MAX_GANG_ZONES))
    {
        return INVALID_PLAYER_ID;
    }
    return Gz_Owner[zoneid];
}

// Global zones the player made.
stock Gz_GetGlobalCount(const playerid)
{
    new count;
    if (Gz_IsPlayerIndex(playerid))
    {
        for (new i; i < MAX_GANG_ZONES; i++)
        {
            if (Gz_Owner[i] == playerid)
            {
                count++;
            }
        }
    }
    return count;
}

// Global zones the playground holds (all players).
stock Gz_GetGlobalTotal()
{
    return Gz_GlobalTotal;
}

// ==============================================================================================================================================================
// Player zones
// ==============================================================================================================================================================
stock Gz_GetPlayerZoneCount(const playerid)
{
    if (!Gz_IsPlayerIndex(playerid))
    {
        return 0;
    }
    return Gz_PlayerZoneCount[playerid];
}

// The player's `index`th player zone, or INVALID_GANG_ZONE.
stock Gz_GetPlayerZone(const playerid, const index)
{
    if (!Gz_IsPlayerIndex(playerid) || !(0 <= index < Gz_PlayerZoneCount[playerid]))
    {
        return INVALID_GANG_ZONE;
    }
    return Gz_PlayerZones[playerid][index];
}

static stock Gz_FindPlayerZone(const playerid, const zoneid)
{
    if (!Gz_IsPlayerIndex(playerid))
    {
        return -1;
    }
    for (new i; i < Gz_PlayerZoneCount[playerid]; i++)
    {
        if (Gz_PlayerZones[playerid][i] == zoneid)
        {
            return i;
        }
    }
    return -1;
}

// Whether the player made this zone (GZ_KIND_GLOBAL or GZ_KIND_PLAYER).
stock bool:Gz_IsOwned(const playerid, const kind, const zoneid)
{
    if (!Gz_IsPlayerIndex(playerid))
    {
        return false;
    }
    switch (kind)
    {
        case GZ_KIND_GLOBAL: return Gz_GetOwner(zoneid) == playerid;
        case GZ_KIND_PLAYER: return Gz_FindPlayerZone(playerid, zoneid) != -1;
    }
    return false;
}

// ==============================================================================================================================================================
// Selected zone
// ==============================================================================================================================================================
stock Gz_GetSelectedKind(const playerid)
{
    if (!Gz_IsPlayerIndex(playerid))
    {
        return GZ_KIND_NONE;
    }
    return Gz_SelectedKind[playerid];
}

stock Gz_GetSelectedId(const playerid)
{
    if (Gz_GetSelectedKind(playerid) == GZ_KIND_NONE)
    {
        return INVALID_GANG_ZONE;
    }
    return Gz_SelectedId[playerid];
}

// Selects one of the player's own zones. False if it isn't theirs.
stock bool:Gz_Select(const playerid, const kind, const zoneid)
{
    if (!Gz_IsOwned(playerid, kind, zoneid))
    {
        return false;
    }
    Gz_SelectedKind[playerid] = kind;
    Gz_SelectedId[playerid] = zoneid;
    return true;
}

// The selected zone's ID (its kind in `kind`), or INVALID_GANG_ZONE after
// telling the player they have none.
stock Gz_RequireSelected(const playerid, &kind)
{
    kind = Gz_GetSelectedKind(playerid);
    if (kind == GZ_KIND_NONE)
    {
        SendErrorMessage(playerid, "You have no gang zone selected. /gzcreate or /pgzcreate makes one, /gzselect picks one.");
        return INVALID_GANG_ZONE;
    }
    return Gz_SelectedId[playerid];
}

// Selects the newest zone the player has left, or nothing.
static stock Gz_SelectAnother(const playerid)
{
    Gz_SelectedKind[playerid] = GZ_KIND_NONE;
    if (Gz_PlayerZoneCount[playerid] > 0)
    {
        Gz_SelectedKind[playerid] = GZ_KIND_PLAYER;
        Gz_SelectedId[playerid] = Gz_PlayerZones[playerid][Gz_PlayerZoneCount[playerid] - 1];
        return 1;
    }
    for (new i; i < MAX_GANG_ZONES; i++)
    {
        if (Gz_Owner[i] == playerid)
        {
            Gz_SelectedKind[playerid] = GZ_KIND_GLOBAL;
            Gz_SelectedId[playerid] = i;
        }
    }
    return 1;
}

// ==============================================================================================================================================================
// Creating and destroying
// ==============================================================================================================================================================

// Makes a global (GZ_KIND_GLOBAL) or player (GZ_KIND_PLAYER) zone, shows it to
// the player in GZ_DEFAULT_COLOUR and selects it. Returns its ID or INVALID_GANG_ZONE.
stock Gz_Create(const playerid, const kind, const Float:min_x, const Float:min_y, const Float:max_x, const Float:max_y)
{
    if (!Gz_IsPlayerIndex(playerid))
    {
        return INVALID_GANG_ZONE;
    }
    new zoneid = INVALID_GANG_ZONE;
    if (kind == GZ_KIND_GLOBAL)
    {
        if (Gz_GlobalTotal >= GZ_MAX_GLOBAL_TOTAL || Gz_GetGlobalCount(playerid) >= GZ_MAX_GLOBAL_PER_PLAYER)
        {
            return INVALID_GANG_ZONE;
        }
        zoneid = GangZoneCreate(min_x, min_y, max_x, max_y);
        if (!(0 <= zoneid < MAX_GANG_ZONES) || !IsValidGangZone(zoneid))
        {
            return INVALID_GANG_ZONE;
        }
        Gz_Owner[zoneid] = playerid;
        Gz_GlobalTotal++;
        GangZoneShowForPlayer(playerid, zoneid, GZ_DEFAULT_COLOUR);
    }
    else if (kind == GZ_KIND_PLAYER)
    {
        if (Gz_PlayerZoneCount[playerid] >= GZ_MAX_PLAYER_ZONES)
        {
            return INVALID_GANG_ZONE;
        }
        zoneid = CreatePlayerGangZone(playerid, min_x, min_y, max_x, max_y);
        // CreatePlayerGangZone returns 0, not -1, for a player that isn't in
        // the pool, so only IsValidPlayerGangZone is trusted.
        if (zoneid == INVALID_GANG_ZONE || !IsValidPlayerGangZone(playerid, zoneid) || Gz_FindPlayerZone(playerid, zoneid) != -1)
        {
            return INVALID_GANG_ZONE;
        }
        Gz_PlayerZones[playerid][Gz_PlayerZoneCount[playerid]++] = zoneid;
        PlayerGangZoneShow(playerid, zoneid, GZ_DEFAULT_COLOUR);
    }
    else
    {
        return INVALID_GANG_ZONE;
    }
    Gz_SelectedKind[playerid] = kind;
    Gz_SelectedId[playerid] = zoneid;
    return zoneid;
}

// Destroys one of the player's own zones. Another of theirs becomes selected.
stock bool:Gz_Destroy(const playerid, const kind, const zoneid)
{
    if (!Gz_IsOwned(playerid, kind, zoneid))
    {
        return false;
    }
    if (kind == GZ_KIND_GLOBAL)
    {
        GangZoneDestroy(zoneid);
        Gz_Owner[zoneid] = INVALID_PLAYER_ID;
        Gz_GlobalTotal--;
    }
    else
    {
        PlayerGangZoneDestroy(playerid, zoneid);
        new const index = Gz_FindPlayerZone(playerid, zoneid);
        for (new i = index; i < Gz_PlayerZoneCount[playerid] - 1; i++)
        {
            Gz_PlayerZones[playerid][i] = Gz_PlayerZones[playerid][i + 1];
        }
        Gz_PlayerZoneCount[playerid]--;
    }
    if (Gz_SelectedKind[playerid] == kind && Gz_SelectedId[playerid] == zoneid)
    {
        Gz_SelectAnother(playerid);
    }
    return true;
}

// Destroys every zone the player made.
stock Gz_ReleaseAll(const playerid)
{
    if (!Gz_IsPlayerIndex(playerid))
    {
        return 0;
    }
    for (new i; i < MAX_GANG_ZONES; i++)
    {
        if (Gz_Owner[i] == playerid)
        {
            GangZoneDestroy(i);
            Gz_Owner[i] = INVALID_PLAYER_ID;
            Gz_GlobalTotal--;
        }
    }
    for (new i; i < Gz_PlayerZoneCount[playerid]; i++)
    {
        PlayerGangZoneDestroy(playerid, Gz_PlayerZones[playerid][i]);
    }
    Gz_PlayerZoneCount[playerid] = 0;
    Gz_SelectedKind[playerid] = GZ_KIND_NONE;
    return 1;
}
