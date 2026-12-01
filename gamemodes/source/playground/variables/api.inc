/*
    !        neufox's OMP Test Bench: Variables Playground API
    *        Created by itsneufox

    ?        Description:
             Server variables (SVars) are shared by the whole server, so the
             commands only make ones whose name starts with VARS_PREFIX, and
             this file remembers who made each one (at most
             VARS_MAX_SVARS_PER_PLAYER per player, VARS_MAX_SVARS in all).
             Player variables (PVars) go on the player themself, also with
             the prefix, at most VARS_MAX_PVARS. Leaving or /cleanup deletes
             both.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================
#define VARS_PREFIX                 "pg_"
#define VARS_PREFIX_LENGTH          (3)

// Longest name a player can type (the prefix comes on top).
#define VARS_MAX_NAME               (24)
#define VARS_MAX_FULL_NAME          (VARS_PREFIX_LENGTH + VARS_MAX_NAME + 1)
#define VARS_MAX_STRING             (128)

#define VARS_MAX_SVARS              (50)
#define VARS_MAX_SVARS_PER_PLAYER   (5)
#define VARS_MAX_PVARS              (10)

// ==============================================================================================================================================================
// Data: the SVars made with the commands
// ==============================================================================================================================================================
static Vars_SVarOwner[VARS_MAX_SVARS] = { INVALID_PLAYER_ID, ... };
static Vars_SVarName[VARS_MAX_SVARS][VARS_MAX_FULL_NAME];

// ==============================================================================================================================================================
// Names
// ==============================================================================================================================================================

// A name players may use: 1 to VARS_MAX_NAME letters, digits or underscores.
stock bool:Vars_IsValidName(const name[])
{
    new const length = strlen(name);
    if (!(1 <= length <= VARS_MAX_NAME))
    {
        return false;
    }
    for (new i; i < length; i++)
    {
        new const c = name[i];
        if (!(('a' <= c <= 'z') || ('A' <= c <= 'Z') || ('0' <= c <= '9') || c == '_'))
        {
            return false;
        }
    }
    return true;
}

// Puts VARS_PREFIX in front of `name`. Returns false for a name players may not use.
stock bool:Vars_MakeName(const name[], output[], const size = sizeof(output))
{
    if (!Vars_IsValidName(name))
    {
        output[0] = EOS;
        return false;
    }
    format(output, size, VARS_PREFIX "%s", name);
    return true;
}

stock bool:Vars_HasPrefix(const name[])
{
    return strcmp(name, VARS_PREFIX, true, VARS_PREFIX_LENGTH) == 0 && name[0] != EOS;
}

// ==============================================================================================================================================================
// Server variables
// ==============================================================================================================================================================
static stock Vars_FindSVar(const full_name[])
{
    for (new i; i < VARS_MAX_SVARS; i++)
    {
        if (Vars_SVarOwner[i] != INVALID_PLAYER_ID && !strcmp(Vars_SVarName[i], full_name, true))
        {
            return i;
        }
    }
    return -1;
}

// Who made the SVar with this full name, or INVALID_PLAYER_ID.
stock Vars_GetSVarOwner(const full_name[])
{
    new const index = Vars_FindSVar(full_name);
    return index == -1 ? INVALID_PLAYER_ID : Vars_SVarOwner[index];
}

stock Vars_CountSVars(const playerid)
{
    new count;
    for (new i; i < VARS_MAX_SVARS; i++)
    {
        if (Vars_SVarOwner[i] == playerid)
        {
            count++;
        }
    }
    return count;
}

// Remembers that `playerid` made `full_name` (call before setting it).
// Returns false if it's someone else's or the player can't make more.
stock bool:Vars_ClaimSVar(const playerid, const full_name[])
{
    if (!(0 <= playerid < MAX_PLAYERS) || !Vars_HasPrefix(full_name))
    {
        return false;
    }
    new const index = Vars_FindSVar(full_name);
    if (index != -1)
    {
        return Vars_SVarOwner[index] == playerid;
    }
    if (Vars_CountSVars(playerid) >= VARS_MAX_SVARS_PER_PLAYER)
    {
        return false;
    }
    for (new i; i < VARS_MAX_SVARS; i++)
    {
        if (Vars_SVarOwner[i] == INVALID_PLAYER_ID)
        {
            Vars_SVarOwner[i] = playerid;
            strcopy(Vars_SVarName[i], full_name, VARS_MAX_FULL_NAME);
            return true;
        }
    }
    return false;
}

// Deletes the player's SVar. Returns false if it isn't theirs.
stock bool:Vars_DeleteSVar(const playerid, const full_name[])
{
    new const index = Vars_FindSVar(full_name);
    if (index == -1 || Vars_SVarOwner[index] != playerid)
    {
        return false;
    }
    DeleteSVar(Vars_SVarName[index]);
    Vars_SVarOwner[index] = INVALID_PLAYER_ID;
    Vars_SVarName[index][0] = EOS;
    return true;
}

// ==============================================================================================================================================================
// Player variables
// ==============================================================================================================================================================

// How many of the player's PVars have the playground prefix.
stock Vars_CountPVars(const playerid)
{
    new count, name[VARS_MAX_FULL_NAME + 16];
    for (new i, upper = GetPVarsUpperIndex(playerid); i < upper; i++)
    {
        name[0] = EOS;
        GetPVarNameAtIndex(playerid, i, name);
        if (Vars_HasPrefix(name))
        {
            count++;
        }
    }
    return count;
}

// Whether the player may set `full_name` (an existing one, or a new one under the limit).
stock bool:Vars_CanSetPVar(const playerid, const full_name[])
{
    if (!Vars_HasPrefix(full_name))
    {
        return false;
    }
    return GetPVarType(playerid, full_name) != VARTYPE_NONE || Vars_CountPVars(playerid) < VARS_MAX_PVARS;
}

// ==============================================================================================================================================================
// Cleanup
// ==============================================================================================================================================================

// Deletes the player's SVars and prefixed PVars. Returns how many there were.
stock Vars_ReleaseAll(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return 0;
    }
    new count;
    for (new i; i < VARS_MAX_SVARS; i++)
    {
        if (Vars_SVarOwner[i] == playerid)
        {
            new name[VARS_MAX_FULL_NAME];
            strcopy(name, Vars_SVarName[i]);
            count += _:Vars_DeleteSVar(playerid, name);
        }
    }
    // Deleting moves the others down, so look again from the top each time.
    new name[VARS_MAX_FULL_NAME + 16];
    for (new i = GetPVarsUpperIndex(playerid) - 1; i >= 0; i--)
    {
        name[0] = EOS;
        GetPVarNameAtIndex(playerid, i, name);
        if (Vars_HasPrefix(name) && DeletePVar(playerid, name))
        {
            count++;
            i = GetPVarsUpperIndex(playerid);
        }
    }
    return count;
}
