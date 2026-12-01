/*
    !        neufox's OMP Test Bench: NPC Playground API
    *        Created by itsneufox

    ?        Description:
             Every player can own one NPC to test open.mp's NPC natives on.
             This file remembers whose NPC is whose, the player's patrol path,
             the NPC debug panel on their screen and a few timers. Everything
             a player owns is destroyed when they leave or type /cleanup.

             "Tracked" NPC = the NPC a player's commands act on.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================

// Longest recording name /npcloadrecord and /startplayback accept.
#define NPC_RECORD_NAME_LENGTH      (48)

// How often the debug panel refreshes, in milliseconds.
#define NPC_PANEL_INTERVAL          (250)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static Npc_Tracked[MAX_PLAYERS] = { INVALID_NPC_ID, ... };
static Npc_PatrolPath[MAX_PLAYERS] = { INVALID_PATH_ID, ... };
static Npc_Owner[MAX_NPCS] = { INVALID_PLAYER_ID, ... };
static bool:Npc_FromPlayground[MAX_NPCS];
static Npc_CreatedCount;

static PlayerText:Npc_Panel[MAX_PLAYERS] = { INVALID_PLAYER_TEXT_DRAW, ... };
static Npc_PanelTimer[MAX_PLAYERS] = { INVALID_TIMER, ... };
static bool:Npc_PanelHidden[MAX_PLAYERS];
static Npc_PatrolTimer[MAX_PLAYERS] = { INVALID_TIMER, ... };
static Npc_EntryTimer[MAX_PLAYERS] = { INVALID_TIMER, ... };

// ==============================================================================================================================================================
// Tracked NPC and owner
// ==============================================================================================================================================================
static stock bool:Npc_IsIndexValid(const npcid)
{
    return 0 <= npcid < MAX_NPCS;
}

stock Npc_GetTracked(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return INVALID_NPC_ID;
    }
    return Npc_Tracked[playerid];
}

// Makes `npcid` the player's tracked NPC (INVALID_NPC_ID: none). The player
// becomes its owner.
stock Npc_SetTracked(const playerid, const npcid)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return 0;
    }

    new const old = Npc_Tracked[playerid];
    if (Npc_IsIndexValid(old) && Npc_Owner[old] == playerid)
    {
        Npc_Owner[old] = INVALID_PLAYER_ID;
    }

    Npc_Tracked[playerid] = npcid;
    if (Npc_IsIndexValid(npcid))
    {
        Npc_Owner[npcid] = playerid;
    }
    return 1;
}

// The player who owns the NPC, or INVALID_PLAYER_ID.
stock Npc_GetOwner(const npcid)
{
    if (!Npc_IsIndexValid(npcid))
    {
        return INVALID_PLAYER_ID;
    }
    return Npc_Owner[npcid];
}

// True if the NPC was made with /createnpc (not by the trains or the autotest).
stock bool:Npc_IsPlaygroundNPC(const npcid)
{
    return Npc_IsIndexValid(npcid) && Npc_FromPlayground[npcid];
}

// Forgets everything about an NPC that is gone.
stock Npc_Forget(const npcid)
{
    if (!Npc_IsIndexValid(npcid))
    {
        return 0;
    }

    new const owner = Npc_Owner[npcid];
    if (0 <= owner < MAX_PLAYERS && Npc_Tracked[owner] == npcid)
    {
        Npc_Tracked[owner] = INVALID_NPC_ID;
    }
    Npc_Owner[npcid] = INVALID_PLAYER_ID;
    Npc_FromPlayground[npcid] = false;
    return 1;
}

// Returns the player's tracked NPC, or tells them they need one and returns
// INVALID_NPC_ID. Almost every NPC command starts with this.
stock Npc_RequireTracked(const playerid)
{
    new const npcid = Npc_GetTracked(playerid);
    if (npcid == INVALID_NPC_ID)
    {
        SendErrorMessage(playerid, "You don't have an NPC. Use /createnpc or /claimnpc [id].");
        return INVALID_NPC_ID;
    }
    if (!NPC_IsValid(npcid))
    {
        SendErrorMessage(playerid, "Your NPC (ID %d) no longer exists.", npcid);
        return INVALID_NPC_ID;
    }
    return npcid;
}

// ==============================================================================================================================================================
// Creating and destroying
// ==============================================================================================================================================================

// Creates an NPC next to the player and tracks it (their old one is destroyed).
// Returns the NPC's ID, or INVALID_NPC_ID.
stock Npc_CreateForPlayer(const playerid, const bool:armed)
{
    Npc_DestroyTracked(playerid);

    new name[MAX_PLAYER_NAME + 1];
    format(name, sizeof(name), "Bot_%d", Npc_CreatedCount++);

    // NPC_Create returns INVALID_PLAYER_ID (not INVALID_NPC_ID) when the
    // server is full, so check NPC_IsValid instead of the ID itself.
    new const npcid = NPC_Create(name);
    if (!Npc_IsIndexValid(npcid) || !NPC_IsValid(npcid))
    {
        return INVALID_NPC_ID;
    }

    new Float:x, Float:y, Float:z, Float:angle;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);

    NPC_SetInterior(npcid, GetPlayerInterior(playerid));
    NPC_SetVirtualWorld(npcid, GetPlayerVirtualWorld(playerid));
    NPC_SetPos(npcid, x + 3.0, y, z);
    NPC_SetFacingAngle(npcid, angle);
    NPC_SetHealth(npcid, 100.0);
    NPC_SetArmour(npcid, 0.0);

    if (!NPC_Spawn(npcid))
    {
        NPC_Destroy(npcid);
        return INVALID_NPC_ID;
    }

    // After spawning: spawning gives the NPC the skin of class 0.
    NPC_SetSkin(npcid, 7);

    if (armed)
    {
        NPC_SetWeapon(npcid, WEAPON_M4);
        NPC_SetAmmo(npcid, 500);
    }

    Npc_FromPlayground[npcid] = true;
    Npc_SetTracked(playerid, npcid);
    return npcid;
}

// Destroys the player's tracked NPC, if they have one. An NPC made by another
// script (a train a moderator claimed) is only let go, not destroyed.
stock Npc_DestroyTracked(const playerid)
{
    new const npcid = Npc_GetTracked(playerid);
    if (npcid == INVALID_NPC_ID)
    {
        return 0;
    }
    if (Npc_IsPlaygroundNPC(npcid) && NPC_IsValid(npcid))
    {
        NPC_Destroy(npcid);
    }
    Npc_Forget(npcid);
    return 1;
}

// ==============================================================================================================================================================
// Patrol path
// ==============================================================================================================================================================
stock Npc_GetPatrolPath(const playerid)
{
    return Npc_PatrolPath[playerid];
}

stock Npc_SetPatrolPath(const playerid, const pathid)
{
    Npc_PatrolPath[playerid] = pathid;
    return 1;
}

stock Npc_DestroyPatrolPath(const playerid)
{
    if (NPC_IsValidPath(Npc_PatrolPath[playerid]))
    {
        NPC_DestroyPath(Npc_PatrolPath[playerid]);
    }
    Npc_PatrolPath[playerid] = INVALID_PATH_ID;
    return 1;
}

// After NPC_DestroyAllPath: every player's patrol path is gone, so forget them
// all (path IDs are reused, an old ID could point at someone else's new path).
stock Npc_ForgetAllPatrolPaths()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        Npc_PatrolPath[playerid] = INVALID_PATH_ID;
        Npc_StopPatrolTimer(playerid);
    }
    return 1;
}

// ==============================================================================================================================================================
// Timers
// ==============================================================================================================================================================
static stock Npc_KillTimer(&timer)
{
    if (timer != INVALID_TIMER)
    {
        KillTimer(timer);
        timer = INVALID_TIMER;
    }
    return 1;
}

// Every 2 seconds, tells the player how far along the patrol their NPC is.
stock Npc_StartPatrolTimer(const playerid)
{
    Npc_KillTimer(Npc_PatrolTimer[playerid]);
    Npc_PatrolTimer[playerid] = SetTimerEx("Npc_CheckPatrol", 2000, true, "i", playerid);
    return 1;
}

stock Npc_StopPatrolTimer(const playerid)
{
    return Npc_KillTimer(Npc_PatrolTimer[playerid]);
}

stock bool:Npc_IsWatchingEntry(const playerid)
{
    return Npc_EntryTimer[playerid] != INVALID_TIMER;
}

// Every 200 ms, tells the player when their NPC is getting into a vehicle.
stock Npc_StartEntryWatch(const playerid)
{
    Npc_KillTimer(Npc_EntryTimer[playerid]);
    Npc_EntryTimer[playerid] = SetTimerEx("Npc_CheckEntry", 200, true, "i", playerid);
    return 1;
}

stock Npc_StopEntryWatch(const playerid)
{
    return Npc_KillTimer(Npc_EntryTimer[playerid]);
}

// ==============================================================================================================================================================
// Debug panel (the box on the right of the screen)
// ==============================================================================================================================================================
stock Npc_CreatePanel(const playerid)
{
    Npc_DestroyPanel(playerid);

    new const PlayerText:panel = CreatePlayerTextDraw(playerid, 390.0, 109.0, " ");
    PlayerTextDrawLetterSize(playerid, panel, 0.25, 1.0);
    PlayerTextDrawTextSize(playerid, panel, 610.0, 385.466666);
    PlayerTextDrawAlignment(playerid, panel, TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawColour(playerid, panel, 0xFFFFFFFF);
    PlayerTextDrawUseBox(playerid, panel, true);
    PlayerTextDrawBoxColour(playerid, panel, 0x00000088);
    PlayerTextDrawSetShadow(playerid, panel, false);
    PlayerTextDrawSetOutline(playerid, panel, true);
    PlayerTextDrawBackgroundColour(playerid, panel, 0x000000FF);
    PlayerTextDrawFont(playerid, panel, TEXT_DRAW_FONT_1);
    PlayerTextDrawSetProportional(playerid, panel, true);
    PlayerTextDrawShow(playerid, panel);
    Npc_Panel[playerid] = panel;

    Npc_PanelTimer[playerid] = SetTimerEx("Npc_UpdatePanel", NPC_PANEL_INTERVAL, true, "i", playerid);
    return 1;
}

stock Npc_DestroyPanel(const playerid)
{
    Npc_KillTimer(Npc_PanelTimer[playerid]);
    if (Npc_Panel[playerid] != INVALID_PLAYER_TEXT_DRAW)
    {
        PlayerTextDrawDestroy(playerid, Npc_Panel[playerid]);
        Npc_Panel[playerid] = INVALID_PLAYER_TEXT_DRAW;
    }
    return 1;
}

// /togglepanel: hides or shows the panel for the rest of the session.
// Returns true when the panel is now shown.
stock bool:Npc_TogglePanel(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS))
    {
        return false;
    }
    Npc_PanelHidden[playerid] = !Npc_PanelHidden[playerid];
    if (Npc_PanelHidden[playerid])
    {
        Npc_DestroyPanel(playerid);
        return false;
    }
    Npc_CreatePanel(playerid);
    return true;
}

stock bool:Npc_IsPanelHidden(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS && Npc_PanelHidden[playerid];
}

stock Npc_ResetPanelPreference(const playerid)
{
    if (0 <= playerid < MAX_PLAYERS)
    {
        Npc_PanelHidden[playerid] = false;
    }
    return 1;
}

stock bool:Npc_HasPanel(const playerid)
{
    return Npc_Panel[playerid] != INVALID_PLAYER_TEXT_DRAW;
}

stock bool:Npc_IsPanelTimerRunning(const playerid)
{
    return Npc_PanelTimer[playerid] != INVALID_TIMER;
}

stock Npc_SetPanelText(const playerid, const text[])
{
    if (Npc_Panel[playerid] == INVALID_PLAYER_TEXT_DRAW)
    {
        return 0;
    }
    PlayerTextDrawSetString(playerid, Npc_Panel[playerid], text);
    return 1;
}

// ==============================================================================================================================================================
// Cleaning up
// ==============================================================================================================================================================

// Destroys everything the player owns in this module (NPC, path, timers).
// The panel stays: it's destroyed when they leave.
stock Npc_ReleaseAll(const playerid)
{
    Npc_StopPatrolTimer(playerid);
    Npc_StopEntryWatch(playerid);
    Npc_DestroyTracked(playerid);
    Npc_DestroyPatrolPath(playerid);
    return 1;
}

// ==============================================================================================================================================================
// Helpers
// ==============================================================================================================================================================

// Recordings, nodes and paths are shared by the whole server: tells everyone
// who changed them. `text` says what happened ("unloaded every recording").
stock Npc_Announce(const playerid, const text[])
{
    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof(name));
    SendClientMessageToAll(COLOUR_WHITE, EMBED_BLUE "[NPC] " EMBED_WHITE "%s (%d) %s", name, playerid, text);
    return 1;
}

// NPC_OpenNode downloads a missing NODES<id>.DAT from assets.open.mp and blocks
// the server while it does, so the playground only opens nodes whose file is
// already in scriptfiles/NPCs/nodes/.
stock bool:Npc_HasNodeFile(const nodeid)
{
    if (!(0 <= nodeid < NPC_MAX_NODES))
    {
        return false;
    }
    new path[32];
    format(path, sizeof(path), "NPCs/nodes/NODES%d.DAT", nodeid);
    return fexist(path) != 0;
}

// Recording names may only use letters, numbers, _ and -, so a player can't
// load files from outside npcmodes/recordings/.
stock bool:Npc_IsValidRecordName(const name[])
{
    new const length = strlen(name);
    if (length == 0 || length >= NPC_RECORD_NAME_LENGTH)
    {
        return false;
    }
    for (new i; i < length; i++)
    {
        new const c = name[i];
        if (!(('a' <= c <= 'z') || ('A' <= c <= 'Z') || ('0' <= c <= '9') || c == '_' || c == '-'))
        {
            return false;
        }
    }
    return true;
}

// Text for a weapon state (WEAPONSTATE_UNKNOWN is -1, so it's shifted by one).
stock Npc_GetWeaponStateName(const weapon_state, name[], const size = sizeof(name))
{
    static const names[][] = { "Unknown", "No ammo remaining", "Single bullet left", "More than one bullet left", "Reloading" };
    new const index = weapon_state + 1;
    strcopy(name, names[(0 <= index < sizeof(names)) ? index : 0], size);
    return 1;
}

// Text for a bullet hit type.
stock Npc_GetHitTypeName(const BULLET_HIT_TYPE:hit_type, name[], const size = sizeof(name))
{
    static const names[][] = { "None", "Player", "Vehicle", "Object", "Player Object" };
    new const index = _:hit_type;
    strcopy(name, names[(0 <= index < sizeof(names)) ? index : 0], size);
    return 1;
}
