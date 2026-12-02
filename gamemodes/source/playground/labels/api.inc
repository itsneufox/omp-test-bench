/*
    !        neufox's OMP Test Bench: Labels Playground API
    *        Created by itsneufox

    ?        Description:
             The 3D text labels each player made with the playground
             commands: up to LABELS_MAX_PER_PLAYER global labels (everyone
             sees them) and as many player labels (only that player sees
             them). Commands use slots 1 to LABELS_MAX_PER_PLAYER; the
             functions here use slots 0 to LABELS_MAX_PER_PLAYER - 1.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================

// Labels of each kind a player can have at once.
#define LABELS_MAX_PER_PLAYER       (5)

// Longest label text the commands accept.
#define LABELS_MAX_TEXT             (128)

#define LABELS_DEFAULT_COLOUR       (0xFFC300FF)
#define LABELS_DEFAULT_DRAW_DIST    (30.0)
#define LABELS_MAX_DRAW_DIST        (300.0)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static Text3D:Labels_Global[MAX_PLAYERS][LABELS_MAX_PER_PLAYER];
static PlayerText3D:Labels_Player[MAX_PLAYERS][LABELS_MAX_PER_PLAYER];

static stock bool:Labels_IsSlot(const playerid, const slot)
{
    return 0 <= playerid < MAX_PLAYERS && 0 <= slot < LABELS_MAX_PER_PLAYER;
}

// Forgets every label of the player without deleting them (a new player).
stock Labels_ResetPlayer(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return 0;
    }
    for (new slot; slot < LABELS_MAX_PER_PLAYER; slot++)
    {
        Labels_Global[playerid][slot] = INVALID_3DTEXT_ID;
        Labels_Player[playerid][slot] = INVALID_PLAYER_3DTEXT_ID;
    }
    return 1;
}

// ==============================================================================================================================================================
// Global labels
// ==============================================================================================================================================================

// The label in the player's slot, or INVALID_3DTEXT_ID.
stock Text3D:Labels_GetGlobal(const playerid, const slot)
{
    if (!Labels_IsSlot(playerid, slot))
    {
        return INVALID_3DTEXT_ID;
    }
    return Labels_Global[playerid][slot];
}

stock Labels_CountGlobal(const playerid)
{
    new count;
    for (new slot; slot < LABELS_MAX_PER_PLAYER; slot++)
    {
        if (Labels_GetGlobal(playerid, slot) != INVALID_3DTEXT_ID)
        {
            count++;
        }
    }
    return count;
}

// Creates a global label in the player's first free slot. Returns the slot,
// or -1 (no free slot, or the server's label pool is full).
stock Labels_CreateGlobal(const playerid, const text[], const colour, const Float:x, const Float:y, const Float:z, const Float:draw_distance, const world, const bool:test_los)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return -1;
    }
    for (new slot; slot < LABELS_MAX_PER_PLAYER; slot++)
    {
        if (Labels_Global[playerid][slot] == INVALID_3DTEXT_ID)
        {
            // The text goes in as an argument: it's a format string otherwise.
            new const Text3D:labelid = Create3DTextLabel("%s", colour, x, y, z, draw_distance, world, test_los, text);
            if (labelid == INVALID_3DTEXT_ID)
            {
                return -1;
            }
            Labels_Global[playerid][slot] = labelid;
            return slot;
        }
    }
    return -1;
}

stock bool:Labels_DestroyGlobal(const playerid, const slot)
{
    new const Text3D:labelid = Labels_GetGlobal(playerid, slot);
    if (labelid == INVALID_3DTEXT_ID)
    {
        return false;
    }
    Delete3DTextLabel(labelid);
    Labels_Global[playerid][slot] = INVALID_3DTEXT_ID;
    return true;
}

// ==============================================================================================================================================================
// Player labels (only the owner sees them)
// ==============================================================================================================================================================
stock PlayerText3D:Labels_GetPlayer(const playerid, const slot)
{
    if (!Labels_IsSlot(playerid, slot))
    {
        return INVALID_PLAYER_3DTEXT_ID;
    }
    return Labels_Player[playerid][slot];
}

stock Labels_CountPlayer(const playerid)
{
    new count;
    for (new slot; slot < LABELS_MAX_PER_PLAYER; slot++)
    {
        if (Labels_GetPlayer(playerid, slot) != INVALID_PLAYER_3DTEXT_ID)
        {
            count++;
        }
    }
    return count;
}

// Creates a label only `playerid` sees, in their first free slot, optionally
// attached to a player or vehicle (then x/y/z are the offset). Returns the
// slot, or -1.
stock Labels_CreatePlayer(const playerid, const text[], const colour, const Float:x, const Float:y, const Float:z, const Float:draw_distance, const attached_player = INVALID_PLAYER_ID, const attached_vehicle = INVALID_VEHICLE_ID, const bool:test_los = false)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return -1;
    }
    for (new slot; slot < LABELS_MAX_PER_PLAYER; slot++)
    {
        if (Labels_Player[playerid][slot] == INVALID_PLAYER_3DTEXT_ID)
        {
            new const PlayerText3D:labelid = CreatePlayer3DTextLabel(playerid, "%s", colour, x, y, z, draw_distance, attached_player, attached_vehicle, test_los, text);
            if (labelid == INVALID_PLAYER_3DTEXT_ID)
            {
                return -1;
            }
            Labels_Player[playerid][slot] = labelid;
            return slot;
        }
    }
    return -1;
}

stock bool:Labels_DestroyPlayer(const playerid, const slot)
{
    new const PlayerText3D:labelid = Labels_GetPlayer(playerid, slot);
    if (labelid == INVALID_PLAYER_3DTEXT_ID)
    {
        return false;
    }
    DeletePlayer3DTextLabel(playerid, labelid);
    Labels_Player[playerid][slot] = INVALID_PLAYER_3DTEXT_ID;
    return true;
}

// ==============================================================================================================================================================
// Cleanup
// ==============================================================================================================================================================

// Deletes every label the player made. Returns how many there were.
stock Labels_ReleaseAll(const playerid)
{
    new count;
    for (new slot; slot < LABELS_MAX_PER_PLAYER; slot++)
    {
        count += _:Labels_DestroyGlobal(playerid, slot);
        count += _:Labels_DestroyPlayer(playerid, slot);
    }
    return count;
}
