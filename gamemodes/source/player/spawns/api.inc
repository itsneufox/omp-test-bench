/*
    !        neufox's Base Script: Spawns API
    *        Created by itsneufox

    ?        Description:
             Where players appear: their saved position after logging in, or
             a random spawn point for new players and after dying.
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

// The camera shown behind the login dialog.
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

// ==============================================================================================================================================================
// Spawning
// ==============================================================================================================================================================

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

// Spawns the player right now: at their saved position if they have one,
// otherwise at a random spawn point.
stock Spawn_Player(const playerid)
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

    // Turning spectating off spawns the player. If they were never spectating
    // (they skipped class selection somehow), spawn them directly.
    if (GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
    {
        TogglePlayerSpectating(playerid, false);
    }
    else
    {
        SpawnPlayer(playerid);
    }
    return 1;
}
