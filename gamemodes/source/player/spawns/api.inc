/*
    !        neufox's Base Script: Spawns API
    *        Created by itsneufox

    ?        Description:
             Which skins players can pick at class selection, and where they
             appear: their saved position after logging in, or a random spawn
             point for new players and after dying.
*/
// ==============================================================================================================================================================
// Spawn points
//
// Add or remove lines freely. Get coordinates in game with /pos
// (x, y, z, facing angle).
// ==============================================================================================================================================================
enum E_SPAWN_POINT
{
    Float:SPAWN_X,
    Float:SPAWN_Y,
    Float:SPAWN_Z,
    Float:SPAWN_A
}

static const Spawn_Points[][E_SPAWN_POINT] =
{
    { 1642.0815, -2335.2656, 13.5469, 0.0   }, // Los Santos airport
    { 1481.0204, -1771.4398, 18.7958, 0.0   }, // Los Santos city hall
    { -1969.2803, 137.8693,  27.6875, 90.0  }, // San Fierro train station
    { 1685.7682, 1447.6519,  10.7704, 270.0 }  // Las Venturas airport
};

// ==============================================================================================================================================================
// Classes (the skins players pick from before spawning)
//
// One line per class. Add or remove lines freely: the module adds every line
// with AddPlayerClass when the server starts, in this order (the first line is
// class 0). Skin IDs are 0-311, except 74.
// ==============================================================================================================================================================
static const Spawn_Classes[] =
{
    60,  // Casual
    0,   // Carl Johnson
    7,   // Street
    23,  // Skater
    46,  // Smart casual
    93,  // Jogger
    101, // Hoodie
    170  // Worker
};

// Where the chosen skin stands during class selection, and the camera looking
// at it. The class selection screen is also what players see behind the login
// dialog.
#define CLASS_PREVIEW_X             (1958.33)
#define CLASS_PREVIEW_Y             (1343.12)
#define CLASS_PREVIEW_Z             (15.36)
#define CLASS_PREVIEW_A             (269.15)
#define CLASS_CAMERA_X              (1962.33)
#define CLASS_CAMERA_Y              (1343.12)
#define CLASS_CAMERA_Z              (15.96)

// The class each player is looking at right now (-1: none yet).
static Spawn_ViewedClass[MAX_PLAYERS] = { -1, ... };

// The camera shown behind the login dialog if a player somehow spawns before
// logging in (class selection is normally shown instead).
#define LOGIN_CAMERA_POS_X          (1310.0)
#define LOGIN_CAMERA_POS_Y          (-1380.0)
#define LOGIN_CAMERA_POS_Z          (90.0)
#define LOGIN_CAMERA_LOOK_X         (1480.0)
#define LOGIN_CAMERA_LOOK_Y         (-1600.0)
#define LOGIN_CAMERA_LOOK_Z         (60.0)

// ==============================================================================================================================================================
// Getters
// ==============================================================================================================================================================
stock Spawn_GetPointCount()
{
    return sizeof(Spawn_Points);
}

// Writes spawn point number `index` into x, y, z and angle.
stock bool:Spawn_GetPoint(const index, &Float:x, &Float:y, &Float:z, &Float:angle)
{
    if (!(0 <= index < sizeof(Spawn_Points)))
    {
        return false;
    }

    x = Spawn_Points[index][SPAWN_X];
    y = Spawn_Points[index][SPAWN_Y];
    z = Spawn_Points[index][SPAWN_Z];
    angle = Spawn_Points[index][SPAWN_A];
    return true;
}

stock Spawn_GetRandomPoint(&Float:x, &Float:y, &Float:z, &Float:angle)
{
    return Spawn_GetPoint(random(sizeof(Spawn_Points)), x, y, z, angle);
}

stock Spawn_GetClassCount()
{
    return sizeof(Spawn_Classes);
}

// The skin of class number `classid` in the list above, or -1 if there is
// no such class.
stock Spawn_GetClassSkin(const classid)
{
    if (!(0 <= classid < sizeof(Spawn_Classes)))
    {
        return -1;
    }
    return Spawn_Classes[classid];
}

// The class the player is looking at in class selection, or -1.
stock Spawn_GetViewedClass(const playerid)
{
    return Spawn_ViewedClass[playerid];
}

stock Spawn_SetViewedClass(const playerid, const classid)
{
    Spawn_ViewedClass[playerid] = (Spawn_GetClassSkin(classid) == -1) ? -1 : classid;
    return 1;
}

// ==============================================================================================================================================================
// Spawning
// ==============================================================================================================================================================

// Adds every class in Spawn_Classes. Called once when the server starts.
stock Spawn_AddClasses()
{
    for (new i; i < sizeof(Spawn_Classes); i++)
    {
        AddPlayerClass(Spawn_Classes[i], CLASS_PREVIEW_X, CLASS_PREVIEW_Y, CLASS_PREVIEW_Z, CLASS_PREVIEW_A,
            WEAPON_FIST, 0, WEAPON_FIST, 0, WEAPON_FIST, 0);
    }
    return 1;
}

// Shows the skin the player is looking at in class selection.
stock Spawn_ShowClassPreview(const playerid)
{
    SetPlayerInterior(playerid, 0);
    SetPlayerPos(playerid, CLASS_PREVIEW_X, CLASS_PREVIEW_Y, CLASS_PREVIEW_Z);
    SetPlayerFacingAngle(playerid, CLASS_PREVIEW_A);
    SetPlayerCameraPos(playerid, CLASS_CAMERA_X, CLASS_CAMERA_Y, CLASS_CAMERA_Z);
    SetPlayerCameraLookAt(playerid, CLASS_PREVIEW_X, CLASS_PREVIEW_Y, CLASS_PREVIEW_Z + 0.3);
    return 1;
}

// Hides class selection and shows a view of the city behind the login dialog.
stock Spawn_ShowLoginScreen(const playerid)
{
    TogglePlayerSpectating(playerid, true);
    SetPlayerCameraPos(playerid, LOGIN_CAMERA_POS_X, LOGIN_CAMERA_POS_Y, LOGIN_CAMERA_POS_Z);
    SetPlayerCameraLookAt(playerid, LOGIN_CAMERA_LOOK_X, LOGIN_CAMERA_LOOK_Y, LOGIN_CAMERA_LOOK_Z);
    return 1;
}

// Sets where (and as which skin) the player appears the next time they spawn.
stock Spawn_SetNextSpawn(const playerid, const Float:x, const Float:y, const Float:z, const Float:angle)
{
    SetSpawnInfo(playerid, NO_TEAM, Player_GetSkin(playerid), x, y, z, angle);
    return 1;
}

// Sets where the player appears when they press Spawn: their saved position
// if they have one, otherwise a random spawn point.
stock Spawn_PrepareSpawn(const playerid)
{
    new Float:x, Float:y, Float:z, Float:angle;

    if (Player_HasSavedPos(playerid))
    {
        Player_GetSavedPos(playerid, x, y, z, angle);
    }
    else
    {
        Spawn_GetRandomPoint(x, y, z, angle);
        Player_SetSavedInterior(playerid, 0);
    }

    Spawn_SetNextSpawn(playerid, x, y, z, angle);
    return 1;
}

// Sends a player who is spectating (see Spawn_ShowLoginScreen) back to class
// selection.
stock Spawn_ReturnToClassSelection(const playerid)
{
    if (GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
    {
        ForceClassSelection(playerid);
        TogglePlayerSpectating(playerid, false);
    }
    return 1;
}
