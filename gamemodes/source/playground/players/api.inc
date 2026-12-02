/*
    !        neufox's OMP Test Bench: Players Playground API
    *        Created by itsneufox

    ?        Description:
             What the players playground keeps per player: the map icons a
             player set (capped), their data recording, their real name (so
             /playerreset can put it back), and the class list from before
             anyone edited it (so /editclass reset can put it back).
*/
// ==============================================================================================================================================================
// Constants
// ==============================================================================================================================================================

// Players can set map icons 0 to PLAYERS_MAX_MAP_ICONS - 1 (open.mp allows 100).
#define PLAYERS_MAX_MAP_ICONS (10)

// The dialog ID /mydialog uses. Outside tdialogs' range (1234 to 1243).
#define PLAYERS_DIALOG_ID (4100)

// open.mp has at most 320 classes (IDs 0 to 319).
#define PLAYERS_MAX_CLASSES (320)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
enum E_PLAYERS_CLASS
{
    E_PLAYERS_CLASS_TEAM,
    E_PLAYERS_CLASS_SKIN,
    Float:E_PLAYERS_CLASS_X,
    Float:E_PLAYERS_CLASS_Y,
    Float:E_PLAYERS_CLASS_Z,
    Float:E_PLAYERS_CLASS_ANGLE,
    WEAPON:E_PLAYERS_CLASS_WEAPON1,
    E_PLAYERS_CLASS_AMMO1,
    WEAPON:E_PLAYERS_CLASS_WEAPON2,
    E_PLAYERS_CLASS_AMMO2,
    WEAPON:E_PLAYERS_CLASS_WEAPON3,
    E_PLAYERS_CLASS_AMMO3
}

static Players_MapIcons[MAX_PLAYERS];                       // bit i set: map icon i is set
static bool:Players_Recording[MAX_PLAYERS];
static Players_OriginalName[MAX_PLAYERS][MAX_PLAYER_NAME + 1];

static Players_Classes[PLAYERS_MAX_CLASSES][E_PLAYERS_CLASS];
static Players_ClassCount = -1;                             // -1: no snapshot yet
static bool:Players_ClassesEdited;

static stock bool:Players_IsIndexValid(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS;
}

// ==============================================================================================================================================================
// Map icons
// ==============================================================================================================================================================

// Sets map icon `iconid` (0 to PLAYERS_MAX_MAP_ICONS - 1) for the player.
// Returns what SetPlayerMapIcon returned, or false for a bad player or icon ID.
stock bool:Players_SetMapIcon(const playerid, const iconid, const Float:x, const Float:y, const Float:z, const markerType, const colour, const MAPICON:style = MAPICON_LOCAL)
{
    if (!Players_IsIndexValid(playerid) || !(0 <= iconid < PLAYERS_MAX_MAP_ICONS))
    {
        return false;
    }
    if (!SetPlayerMapIcon(playerid, iconid, x, y, z, markerType, colour, style))
    {
        return false;
    }
    Players_MapIcons[playerid] |= 1 << iconid;
    return true;
}

// Removes one of the player's map icons. Returns what RemovePlayerMapIcon
// returned, or false for a bad player or icon ID.
stock bool:Players_RemoveMapIcon(const playerid, const iconid)
{
    if (!Players_IsIndexValid(playerid) || !(0 <= iconid < PLAYERS_MAX_MAP_ICONS))
    {
        return false;
    }
    Players_MapIcons[playerid] &= ~(1 << iconid);
    return RemovePlayerMapIcon(playerid, iconid);
}

stock bool:Players_HasMapIcon(const playerid, const iconid)
{
    if (!Players_IsIndexValid(playerid) || !(0 <= iconid < PLAYERS_MAX_MAP_ICONS))
    {
        return false;
    }
    return (Players_MapIcons[playerid] & (1 << iconid)) != 0;
}

stock Players_GetMapIconCount(const playerid)
{
    if (!Players_IsIndexValid(playerid))
    {
        return 0;
    }
    new count;
    for (new i; i < PLAYERS_MAX_MAP_ICONS; i++)
    {
        if (Players_MapIcons[playerid] & (1 << i)) count++;
    }
    return count;
}

// ==============================================================================================================================================================
// Recording (StartRecordingPlayerData)
// ==============================================================================================================================================================

// The file a player's recording goes to: "playground_<id>" (open.mp adds .rec).
stock Players_GetRecordingName(const playerid, name[], const size = sizeof(name))
{
    format(name, size, "playground_%d", playerid);
    return 1;
}

stock bool:Players_IsRecording(const playerid)
{
    return Players_IsIndexValid(playerid) && Players_Recording[playerid];
}

// Starts recording the player into Players_GetRecordingName. False if they
// already are, or StartRecordingPlayerData failed.
stock bool:Players_StartRecording(const playerid, const PLAYER_RECORDING_TYPE:type)
{
    if (!Players_IsIndexValid(playerid) || Players_Recording[playerid])
    {
        return false;
    }
    new name[32];
    Players_GetRecordingName(playerid, name);
    if (!StartRecordingPlayerData(playerid, type, name))
    {
        return false;
    }
    Players_Recording[playerid] = true;
    return true;
}

stock bool:Players_StopRecording(const playerid)
{
    if (!Players_IsIndexValid(playerid) || !Players_Recording[playerid])
    {
        return false;
    }
    Players_Recording[playerid] = false;
    StopRecordingPlayerData(playerid);
    return true;
}

// ==============================================================================================================================================================
// Name (SetPlayerName)
// ==============================================================================================================================================================

// Renames the player. The first rename remembers their real name, so
// Players_RestoreName (and /playerreset) can put it back.
// Returns what SetPlayerName returned (1, 0 or -1), or 0 for a bad player ID.
stock Players_Rename(const playerid, const name[])
{
    if (!Players_IsIndexValid(playerid))
    {
        return 0;
    }
    new old_name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, old_name, sizeof(old_name));
    new const result = SetPlayerName(playerid, name);
    if (result == 1 && Players_OriginalName[playerid][0] == EOS)
    {
        strcopy(Players_OriginalName[playerid], old_name);
    }
    return result;
}

stock bool:Players_HasOriginalName(const playerid)
{
    return Players_IsIndexValid(playerid) && Players_OriginalName[playerid][0] != EOS;
}

stock bool:Players_RestoreName(const playerid)
{
    if (!Players_HasOriginalName(playerid))
    {
        return false;
    }
    SetPlayerName(playerid, Players_OriginalName[playerid]);
    Players_OriginalName[playerid][0] = EOS;
    return true;
}

// ==============================================================================================================================================================
// Classes (EditPlayerClass)
// ==============================================================================================================================================================

// Remembers every class the first time someone edits one.
static stock Players_SnapshotClasses()
{
    if (Players_ClassCount != -1)
    {
        return 1;
    }
    Players_ClassCount = GetAvailableClasses();
    if (Players_ClassCount > PLAYERS_MAX_CLASSES) Players_ClassCount = PLAYERS_MAX_CLASSES;
    if (Players_ClassCount < 0) Players_ClassCount = 0;
    for (new i; i < Players_ClassCount; i++)
    {
        GetPlayerClass(i,
            Players_Classes[i][E_PLAYERS_CLASS_TEAM], Players_Classes[i][E_PLAYERS_CLASS_SKIN],
            Players_Classes[i][E_PLAYERS_CLASS_X], Players_Classes[i][E_PLAYERS_CLASS_Y], Players_Classes[i][E_PLAYERS_CLASS_Z], Players_Classes[i][E_PLAYERS_CLASS_ANGLE],
            Players_Classes[i][E_PLAYERS_CLASS_WEAPON1], Players_Classes[i][E_PLAYERS_CLASS_AMMO1],
            Players_Classes[i][E_PLAYERS_CLASS_WEAPON2], Players_Classes[i][E_PLAYERS_CLASS_AMMO2],
            Players_Classes[i][E_PLAYERS_CLASS_WEAPON3], Players_Classes[i][E_PLAYERS_CLASS_AMMO3]
        );
    }
    return 1;
}

// Changes the skin of class `classid` and keeps the rest of it. Returns false
// if there's no such class or the skin isn't 0-311.
stock bool:Players_EditClassSkin(const classid, const skin)
{
    if (!(0 <= classid < GetAvailableClasses()) || !(0 <= skin <= 311))
    {
        return false;
    }
    Players_SnapshotClasses();
    new team, old_skin, Float:x, Float:y, Float:z, Float:angle, WEAPON:w1, a1, WEAPON:w2, a2, WEAPON:w3, a3;
    if (!GetPlayerClass(classid, team, old_skin, x, y, z, angle, w1, a1, w2, a2, w3, a3))
    {
        return false;
    }
    if (!EditPlayerClass(classid, team, skin, x, y, z, angle, w1, a1, w2, a2, w3, a3))
    {
        return false;
    }
    Players_ClassesEdited = true;
    return true;
}

stock bool:Players_AreClassesEdited()
{
    return Players_ClassesEdited;
}

// Puts every class back the way it was before the first edit.
stock Players_RestoreClasses()
{
    if (Players_ClassCount == -1)
    {
        return 0;
    }
    for (new i; i < Players_ClassCount; i++)
    {
        EditPlayerClass(i,
            Players_Classes[i][E_PLAYERS_CLASS_TEAM], Players_Classes[i][E_PLAYERS_CLASS_SKIN],
            Players_Classes[i][E_PLAYERS_CLASS_X], Players_Classes[i][E_PLAYERS_CLASS_Y], Players_Classes[i][E_PLAYERS_CLASS_Z], Players_Classes[i][E_PLAYERS_CLASS_ANGLE],
            Players_Classes[i][E_PLAYERS_CLASS_WEAPON1], Players_Classes[i][E_PLAYERS_CLASS_AMMO1],
            Players_Classes[i][E_PLAYERS_CLASS_WEAPON2], Players_Classes[i][E_PLAYERS_CLASS_AMMO2],
            Players_Classes[i][E_PLAYERS_CLASS_WEAPON3], Players_Classes[i][E_PLAYERS_CLASS_AMMO3]
        );
    }
    Players_ClassesEdited = false;
    return 1;
}

// ==============================================================================================================================================================
// Reset
// ==============================================================================================================================================================

// Forgets everything about a player (they just connected, or left).
stock Players_ForgetPlayer(const playerid)
{
    if (!Players_IsIndexValid(playerid))
    {
        return 0;
    }
    Players_MapIcons[playerid] = 0;
    Players_Recording[playerid] = false;
    Players_OriginalName[playerid][0] = EOS;
    return 1;
}

// Undoes what the playground changed for the player: map icons, recording,
// name, spectating, world bounds, camera, controls, widescreen, drunk level,
// gravity (back to the server's), audio stream and the /mydialog dialog. /playerreset and /cleanup.
stock Players_ResetPlayer(const playerid)
{
    if (!Players_IsIndexValid(playerid))
    {
        return 0;
    }
    for (new i; i < PLAYERS_MAX_MAP_ICONS; i++)
    {
        if (Players_HasMapIcon(playerid, i)) Players_RemoveMapIcon(playerid, i);
    }
    Players_StopRecording(playerid);
    Players_RestoreName(playerid);
    if (GetPlayerSpectateType(playerid) != 0) TogglePlayerSpectating(playerid, false);
    ClearPlayerWorldBounds(playerid);
    SetCameraBehindPlayer(playerid);
    TogglePlayerControllable(playerid, true);
    TogglePlayerWidescreen(playerid, false);
    SetPlayerDrunkLevel(playerid, 0);
    SetPlayerGravity(playerid, GetGravity());
    StopAudioStreamForPlayer(playerid);
    if (GetPlayerDialogID(playerid) == PLAYERS_DIALOG_ID) HidePlayerDialog(playerid);
    Players_ForgetPlayer(playerid);
    return 1;
}
