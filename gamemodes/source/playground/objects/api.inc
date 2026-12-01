/*
    !        neufox's OMP Test Bench: Objects Playground API
    *        Created by itsneufox

    ?        Description:
             What each player made with the object commands: up to
             OBJPG_MAX_OBJECTS global objects, OBJPG_MAX_PLAYER_OBJECTS
             player objects and the attached object slots they set. The
             commands only ever act on these, never on objects other modules
             made (shell game tables, the world box...). Everything is
             destroyed on /objcleanup, /cleanup and when the player leaves.

             Global and player objects share open.mp's ID space (a player
             object never gets the ID of a global object), so an ID alone
             doesn't say which kind it is: GetObjectType does.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================
#define OBJPG_MAX_OBJECTS           (5)     // global objects per player
#define OBJPG_MAX_PLAYER_OBJECTS    (5)     // player objects per player
#define OBJPG_MAX_CUSTOM_MODELS     (5)     // custom models the playground may add, server-wide (they can't be removed)
#define OBJPG_DEFAULT_MODEL         (1271)  // a wooden box
#define OBJPG_SPAWN_DISTANCE        (3.0)   // new objects appear this far east of the player
#define OBJPG_MAX_COORD             (20000.0)
#define OBJPG_MAX_SPEED             (100.0)
#define OBJPG_MAX_DRAW_DISTANCE     (3000.0)
#define OBJPG_MIN_MODEL             (-30000) // custom simple models go down to -30000
#define OBJPG_MAX_MODEL             (30000)  // custom character models go up to 30000

// Natives whose include name is deprecated (calling them by that name is a
// compiler warning, which -E turns into an error). Same natives, local names.
native bool:ObjPg_NativeSetDefaultCamCol(bool:disable) = SetObjectsDefaultCameraCol;
native bool:ObjPg_NativeSetPlayerObjNoCamCol(playerid, objectid) = SetPlayerObjectNoCameraCol;
native ObjPg_NativeGetCameraTargetPObj(playerid) = GetPlayerCameraTargetPlayerObj;

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static ObjPg_Objects[MAX_PLAYERS][OBJPG_MAX_OBJECTS] = { { INVALID_OBJECT_ID, ... }, ... };
static ObjPg_PlayerObjects[MAX_PLAYERS][OBJPG_MAX_PLAYER_OBJECTS] = { { INVALID_OBJECT_ID, ... }, ... };
static ObjPg_AttachedSlots[MAX_PLAYERS];     // bit N set: the player set attached slot N with /attobj
static bool:ObjPg_DefaultCameraCol;          // last value of SetObjectsDefaultCameraCollision from /objdefaultcamcol
static ObjPg_CustomModels;                   // custom models added with /addcharmodel and /addsimplemodel

// ==============================================================================================================================================================
// Checks
// ==============================================================================================================================================================
stock bool:ObjPg_IsValidPlayerID(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS;
}

// A coordinate, offset or angle a command accepts (also false for NaN).
stock bool:ObjPg_IsCoord(const Float:value)
{
    return -OBJPG_MAX_COORD <= value <= OBJPG_MAX_COORD;
}

stock bool:ObjPg_IsModel(const modelid)
{
    return OBJPG_MIN_MODEL <= modelid <= OBJPG_MAX_MODEL;
}

stock bool:ObjPg_IsMaterialSlot(const slot)
{
    return 0 <= slot < MAX_OBJECT_MATERIAL_SLOTS;
}

stock bool:ObjPg_IsAttachedSlot(const slot)
{
    return 0 <= slot < MAX_PLAYER_ATTACHED_OBJECTS;
}

// A custom model file name /addcharmodel and /addsimplemodel accept: letters,
// digits, '_' and '-', then `extension` (".dff" or ".txd"). No folders, so a
// player can't make the server offer files outside its models folder.
stock bool:ObjPg_IsModelFileName(const name[], const extension[])
{
    new const length = strlen(name), ext_length = strlen(extension);
    if (length <= ext_length || length > 32 || strcmp(name[length - ext_length], extension, true) != 0)
    {
        return false;
    }
    for (new i; i < length - ext_length; i++)
    {
        new const c = name[i];
        if (!(('a' <= c <= 'z') || ('A' <= c <= 'Z') || ('0' <= c <= '9') || c == '_' || c == '-'))
        {
            return false;
        }
    }
    return true;
}

// ==============================================================================================================================================================
// Global objects
// ==============================================================================================================================================================
stock ObjPg_GetObject(const playerid, const slot)
{
    if (!ObjPg_IsValidPlayerID(playerid) || !(0 <= slot < OBJPG_MAX_OBJECTS))
    {
        return INVALID_OBJECT_ID;
    }
    return ObjPg_Objects[playerid][slot];
}

stock ObjPg_CountObjects(const playerid)
{
    new count;
    for (new slot; slot < OBJPG_MAX_OBJECTS; slot++)
    {
        if (ObjPg_GetObject(playerid, slot) != INVALID_OBJECT_ID) count++;
    }
    return count;
}

stock bool:ObjPg_OwnsObject(const playerid, const objectid)
{
    if (objectid == INVALID_OBJECT_ID)
    {
        return false;
    }
    for (new slot; slot < OBJPG_MAX_OBJECTS; slot++)
    {
        if (ObjPg_GetObject(playerid, slot) == objectid) return true;
    }
    return false;
}

// Creates a global object for the player. Returns its ID, or INVALID_OBJECT_ID
// if the player already has OBJPG_MAX_OBJECTS or open.mp's pool is full.
stock ObjPg_CreateObject(const playerid, const modelid, const Float:x, const Float:y, const Float:z, const Float:draw_distance = 0.0)
{
    if (!ObjPg_IsValidPlayerID(playerid) || !ObjPg_IsModel(modelid))
    {
        return INVALID_OBJECT_ID;
    }
    for (new slot; slot < OBJPG_MAX_OBJECTS; slot++)
    {
        if (ObjPg_Objects[playerid][slot] == INVALID_OBJECT_ID)
        {
            new const objectid = CreateObject(modelid, x, y, z, 0.0, 0.0, 0.0, draw_distance);
            ObjPg_Objects[playerid][slot] = objectid;
            return objectid;
        }
    }
    return INVALID_OBJECT_ID;
}

stock bool:ObjPg_DestroyObject(const playerid, const objectid)
{
    if (objectid == INVALID_OBJECT_ID)
    {
        return false;
    }
    for (new slot; slot < OBJPG_MAX_OBJECTS; slot++)
    {
        if (ObjPg_GetObject(playerid, slot) == objectid)
        {
            DestroyObject(objectid);
            ObjPg_Objects[playerid][slot] = INVALID_OBJECT_ID;
            return true;
        }
    }
    return false;
}

stock ObjPg_DestroyAllObjects(const playerid)
{
    for (new slot; slot < OBJPG_MAX_OBJECTS; slot++)
    {
        ObjPg_DestroyObject(playerid, ObjPg_GetObject(playerid, slot));
    }
    return 1;
}

// The player whose /objcreate made this global object, or INVALID_PLAYER_ID.
stock ObjPg_GetObjectOwner(const objectid)
{
    if (objectid == INVALID_OBJECT_ID)
    {
        return INVALID_PLAYER_ID;
    }
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        if (ObjPg_OwnsObject(playerid, objectid)) return playerid;
    }
    return INVALID_PLAYER_ID;
}

// ==============================================================================================================================================================
// Player objects
// ==============================================================================================================================================================
stock ObjPg_GetPlayerObject(const playerid, const slot)
{
    if (!ObjPg_IsValidPlayerID(playerid) || !(0 <= slot < OBJPG_MAX_PLAYER_OBJECTS))
    {
        return INVALID_OBJECT_ID;
    }
    return ObjPg_PlayerObjects[playerid][slot];
}

stock ObjPg_CountPlayerObjects(const playerid)
{
    new count;
    for (new slot; slot < OBJPG_MAX_PLAYER_OBJECTS; slot++)
    {
        if (ObjPg_GetPlayerObject(playerid, slot) != INVALID_OBJECT_ID) count++;
    }
    return count;
}

stock bool:ObjPg_OwnsPlayerObject(const playerid, const objectid)
{
    if (objectid == INVALID_OBJECT_ID)
    {
        return false;
    }
    for (new slot; slot < OBJPG_MAX_PLAYER_OBJECTS; slot++)
    {
        if (ObjPg_GetPlayerObject(playerid, slot) == objectid) return true;
    }
    return false;
}

// Creates a player object only `playerid` sees. Returns its ID, or
// INVALID_OBJECT_ID (cap reached, pool full, or open.mp refused the player).
stock ObjPg_CreatePlayerObject(const playerid, const modelid, const Float:x, const Float:y, const Float:z, const Float:draw_distance = 0.0)
{
    if (!ObjPg_IsValidPlayerID(playerid) || !ObjPg_IsModel(modelid))
    {
        return INVALID_OBJECT_ID;
    }
    for (new slot; slot < OBJPG_MAX_PLAYER_OBJECTS; slot++)
    {
        if (ObjPg_PlayerObjects[playerid][slot] == INVALID_OBJECT_ID)
        {
            new const objectid = CreatePlayerObject(playerid, modelid, x, y, z, 0.0, 0.0, 0.0, draw_distance);
            ObjPg_PlayerObjects[playerid][slot] = objectid;
            return objectid;
        }
    }
    return INVALID_OBJECT_ID;
}

stock bool:ObjPg_DestroyPlayerObject(const playerid, const objectid)
{
    if (objectid == INVALID_OBJECT_ID)
    {
        return false;
    }
    for (new slot; slot < OBJPG_MAX_PLAYER_OBJECTS; slot++)
    {
        if (ObjPg_GetPlayerObject(playerid, slot) == objectid)
        {
            DestroyPlayerObject(playerid, objectid);
            ObjPg_PlayerObjects[playerid][slot] = INVALID_OBJECT_ID;
            return true;
        }
    }
    return false;
}

stock ObjPg_DestroyAllPlayerObjects(const playerid)
{
    for (new slot; slot < OBJPG_MAX_PLAYER_OBJECTS; slot++)
    {
        ObjPg_DestroyPlayerObject(playerid, ObjPg_GetPlayerObject(playerid, slot));
    }
    return 1;
}

// ==============================================================================================================================================================
// Attached objects (SetPlayerAttachedObject slots)
// ==============================================================================================================================================================
stock bool:ObjPg_OwnsAttached(const playerid, const slot)
{
    if (!ObjPg_IsValidPlayerID(playerid) || !ObjPg_IsAttachedSlot(slot))
    {
        return false;
    }
    return (ObjPg_AttachedSlots[playerid] & (1 << slot)) != 0;
}

stock bool:ObjPg_SetAttached(const playerid, const slot, const modelid, const bone,
    const Float:x = 0.0, const Float:y = 0.0, const Float:z = 0.0,
    const Float:rx = 0.0, const Float:ry = 0.0, const Float:rz = 0.0,
    const Float:sx = 1.0, const Float:sy = 1.0, const Float:sz = 1.0,
    const colour1 = 0, const colour2 = 0)
{
    if (!ObjPg_IsValidPlayerID(playerid) || !ObjPg_IsAttachedSlot(slot) || !ObjPg_IsModel(modelid))
    {
        return false;
    }
    if (!SetPlayerAttachedObject(playerid, slot, modelid, bone, x, y, z, rx, ry, rz, sx, sy, sz, colour1, colour2))
    {
        return false;
    }
    ObjPg_AttachedSlots[playerid] |= (1 << slot);
    return true;
}

stock bool:ObjPg_RemoveAttached(const playerid, const slot)
{
    if (!ObjPg_OwnsAttached(playerid, slot))
    {
        return false;
    }
    RemovePlayerAttachedObject(playerid, slot);
    ObjPg_AttachedSlots[playerid] &= ~(1 << slot);
    return true;
}

stock ObjPg_RemoveAllAttached(const playerid)
{
    for (new slot; slot < MAX_PLAYER_ATTACHED_OBJECTS; slot++)
    {
        ObjPg_RemoveAttached(playerid, slot);
    }
    return 1;
}

// ==============================================================================================================================================================
// Server-wide settings
// ==============================================================================================================================================================
stock bool:ObjPg_GetDefaultCameraCol()
{
    return ObjPg_DefaultCameraCol;
}

// SetObjectsDefaultCameraCollision: objects created after this have camera
// collision off (true) or on (false). open.mp has no getter, so it's kept here.
stock bool:ObjPg_SetDefaultCameraCol(const bool:disable)
{
    if (!SetObjectsDefaultCameraCollision(disable))
    {
        return false;
    }
    ObjPg_DefaultCameraCol = disable;
    return true;
}

stock ObjPg_GetCustomModelCount()
{
    return ObjPg_CustomModels;
}

stock bool:ObjPg_CanAddCustomModel()
{
    return ObjPg_CustomModels < OBJPG_MAX_CUSTOM_MODELS;
}

stock ObjPg_CountCustomModel()
{
    ObjPg_CustomModels++;
    return 1;
}

// ==============================================================================================================================================================
// Players
// ==============================================================================================================================================================

// Forgets everything (a new player got this ID). Doesn't destroy anything.
stock ObjPg_ResetPlayer(const playerid)
{
    if (!ObjPg_IsValidPlayerID(playerid))
    {
        return 0;
    }
    for (new slot; slot < OBJPG_MAX_OBJECTS; slot++)
    {
        ObjPg_Objects[playerid][slot] = INVALID_OBJECT_ID;
    }
    for (new slot; slot < OBJPG_MAX_PLAYER_OBJECTS; slot++)
    {
        ObjPg_PlayerObjects[playerid][slot] = INVALID_OBJECT_ID;
    }
    ObjPg_AttachedSlots[playerid] = 0;
    return 1;
}

// Destroys everything the player made with the object commands.
stock ObjPg_ReleaseAll(const playerid)
{
    if (!ObjPg_IsValidPlayerID(playerid))
    {
        return 0;
    }
    ObjPg_DestroyAllObjects(playerid);
    ObjPg_DestroyAllPlayerObjects(playerid);
    ObjPg_RemoveAllAttached(playerid);
    return 1;
}

// Where new objects go: OBJPG_SPAWN_DISTANCE east of the player.
stock ObjPg_GetSpawnPos(const playerid, &Float:x, &Float:y, &Float:z)
{
    GetPlayerPos(playerid, x, y, z);
    x += OBJPG_SPAWN_DISTANCE;
    return 1;
}

// ==============================================================================================================================================================
// Command helpers
// ==============================================================================================================================================================

// True if `objectid` is one of the player's global objects; tells them otherwise.
stock bool:ObjPg_RequireObject(const playerid, const objectid)
{
    if (!ObjPg_OwnsObject(playerid, objectid))
    {
        SendErrorMessage(playerid, "Object %d isn't one of your objects (/objlist).", objectid);
        return false;
    }
    return true;
}

// True if `objectid` is one of the player's player objects; tells them otherwise.
stock bool:ObjPg_RequirePlayerObject(const playerid, const objectid)
{
    if (!ObjPg_OwnsPlayerObject(playerid, objectid))
    {
        SendErrorMessage(playerid, "Player object %d isn't one of yours (/pobjlist).", objectid);
        return false;
    }
    return true;
}

stock ObjPg_SlotUsageName(const usage)
{
    new name[18];
    switch (usage)
    {
        case 0: name = "unused";
        case 1: name = "material or text";
        case 2: name = "text";
        default: name = "unknown";
    }
    return name;
}
