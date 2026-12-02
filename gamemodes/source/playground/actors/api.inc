/*
    !        neufox's OMP Test Bench: Actors Playground API
    *        Created by itsneufox

    ?        Description:
             Each player can make a few actors of their own to try the actor
             natives on. This file remembers whose they are and which one the
             player's commands act on (their "selected" actor: a new actor
             is selected automatically). Players may also select the actor
             from /createactor (server/world), but only playground actors
             can be destroyed from here.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================

// How many playground actors a player can have at once.
#define PGACTOR_MAX_PER_PLAYER      (3)

// Skins /actorcreate and /actorskin accept.
#define PGACTOR_SKIN_MIN            (0)
#define PGACTOR_SKIN_MAX            (311)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static PgActor_Owned[MAX_PLAYERS][PGACTOR_MAX_PER_PLAYER] = { { INVALID_ACTOR_ID, ... }, ... };
static PgActor_Selected[MAX_PLAYERS] = { INVALID_ACTOR_ID, ... };

// ==============================================================================================================================================================
// Getters
// ==============================================================================================================================================================
static stock bool:PgActor_IsPlayerIndexValid(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS;
}

stock bool:PgActor_IsValidSkin(const skin)
{
    return PGACTOR_SKIN_MIN <= skin <= PGACTOR_SKIN_MAX;
}

// The playground actor in the player's slot `index` (0 to PGACTOR_MAX_PER_PLAYER - 1), or INVALID_ACTOR_ID.
stock PgActor_Get(const playerid, const index)
{
    if (!PgActor_IsPlayerIndexValid(playerid) || !(0 <= index < PGACTOR_MAX_PER_PLAYER))
    {
        return INVALID_ACTOR_ID;
    }
    return PgActor_Owned[playerid][index];
}

stock PgActor_GetCount(const playerid)
{
    new count;
    for (new i; i < PGACTOR_MAX_PER_PLAYER; i++)
    {
        if (PgActor_Get(playerid, i) != INVALID_ACTOR_ID)
        {
            count++;
        }
    }
    return count;
}

// The player who made this playground actor, or INVALID_PLAYER_ID.
stock PgActor_GetOwner(const actorid)
{
    if (actorid == INVALID_ACTOR_ID)
    {
        return INVALID_PLAYER_ID;
    }
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        for (new i; i < PGACTOR_MAX_PER_PLAYER; i++)
        {
            if (PgActor_Owned[playerid][i] == actorid)
            {
                return playerid;
            }
        }
    }
    return INVALID_PLAYER_ID;
}

// True if the player's commands may act on this actor: one of their
// playground actors or their /createactor actor.
stock bool:PgActor_CanUse(const playerid, const actorid)
{
    if (!PgActor_IsPlayerIndexValid(playerid) || actorid == INVALID_ACTOR_ID || !IsValidActor(actorid))
    {
        return false;
    }
    return PgActor_GetOwner(actorid) == playerid || World_GetActor(playerid) == actorid;
}

stock PgActor_GetSelected(const playerid)
{
    if (!PgActor_IsPlayerIndexValid(playerid))
    {
        return INVALID_ACTOR_ID;
    }
    if (!PgActor_CanUse(playerid, PgActor_Selected[playerid]))
    {
        PgActor_Selected[playerid] = INVALID_ACTOR_ID;
    }
    return PgActor_Selected[playerid];
}

// Picks the actor the player's commands act on. False if they can't use it.
stock bool:PgActor_Select(const playerid, const actorid)
{
    if (!PgActor_CanUse(playerid, actorid))
    {
        return false;
    }
    PgActor_Selected[playerid] = actorid;
    return true;
}

// The selected actor, or INVALID_ACTOR_ID after telling the player there's none.
stock PgActor_RequireSelected(const playerid)
{
    new const actorid = PgActor_GetSelected(playerid);
    if (actorid == INVALID_ACTOR_ID)
    {
        SendErrorMessage(playerid, "No actor selected: /actorcreate one or /actorselect [id].");
    }
    return actorid;
}

// ==============================================================================================================================================================
// Creating and destroying
// ==============================================================================================================================================================

// Makes a playground actor for the player in their virtual world and selects
// it. Returns the actor ID, or INVALID_ACTOR_ID (bad skin, the player already
// has PGACTOR_MAX_PER_PLAYER, or the pool is full).
stock PgActor_Create(const playerid, const skin, const Float:x, const Float:y, const Float:z, const Float:angle)
{
    if (!PgActor_IsPlayerIndexValid(playerid) || !PgActor_IsValidSkin(skin))
    {
        return INVALID_ACTOR_ID;
    }
    new slot = -1;
    for (new i; i < PGACTOR_MAX_PER_PLAYER; i++)
    {
        if (PgActor_Owned[playerid][i] == INVALID_ACTOR_ID)
        {
            slot = i;
            break;
        }
    }
    if (slot == -1)
    {
        return INVALID_ACTOR_ID;
    }

    new const actorid = CreateActor(skin, x, y, z, angle);
    if (actorid == INVALID_ACTOR_ID || !IsValidActor(actorid))
    {
        return INVALID_ACTOR_ID;
    }
    PgActor_Owned[playerid][slot] = actorid;
    PgActor_Selected[playerid] = actorid;
    return actorid;
}

// Destroys one of the player's playground actors. False if it isn't theirs.
stock bool:PgActor_Destroy(const playerid, const actorid)
{
    if (!PgActor_IsPlayerIndexValid(playerid) || actorid == INVALID_ACTOR_ID)
    {
        return false;
    }
    for (new i; i < PGACTOR_MAX_PER_PLAYER; i++)
    {
        if (PgActor_Owned[playerid][i] == actorid)
        {
            DestroyActor(actorid);
            PgActor_Owned[playerid][i] = INVALID_ACTOR_ID;
            if (PgActor_Selected[playerid] == actorid)
            {
                PgActor_Selected[playerid] = INVALID_ACTOR_ID;
            }
            return true;
        }
    }
    return false;
}

// Destroys all of the player's playground actors. Returns how many.
stock PgActor_DestroyAll(const playerid)
{
    if (!PgActor_IsPlayerIndexValid(playerid))
    {
        return 0;
    }
    new count;
    for (new i; i < PGACTOR_MAX_PER_PLAYER; i++)
    {
        if (PgActor_Owned[playerid][i] != INVALID_ACTOR_ID)
        {
            DestroyActor(PgActor_Owned[playerid][i]);
            PgActor_Owned[playerid][i] = INVALID_ACTOR_ID;
            count++;
        }
    }
    PgActor_Selected[playerid] = INVALID_ACTOR_ID;
    return count;
}
