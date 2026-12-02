/*
    Textdraw Studio port: entering and leaving the editor.

    Upstream is a whole server: every player who connects is an editor. Here
    the editor is opt-in (/tdstudio) on a server whose gamemode handles
    accounts. A player in the studio takes an editor slot; per-player state
    that is large (dialogs, textdraw pieces) is kept per slot, not per
    MAX_PLAYERS.

    While editing, the player is in virtual world TDS_VW_BASE + playerid, on
    their own. Entering saves world, interior, position, facing angle and the
    player's clock; leaving (or /tdstudio again) puts them back. Disconnecting
    just frees the slot.
*/

#define TDS_MAX_EDITORS     (32)        // players in the studio at the same time
#define TDS_VW_BASE         (12000)     // private world: TDS_VW_BASE + playerid (12000-12999)

enum E_TDS_EDITOR {
    bool:E_TDS_EDITOR_USED,
    E_TDS_EDITOR_PLAYER,
    E_TDS_EDITOR_SESSION,
    E_TDS_EDITOR_WORLD,
    E_TDS_EDITOR_INTERIOR,
    Float:E_TDS_EDITOR_POS[4],
    E_TDS_EDITOR_HOUR,
    E_TDS_EDITOR_MINUTE
};

static
    e_TdsEditor[TDS_MAX_EDITORS][E_TDS_EDITOR],
    TdsSlotOf[MAX_PLAYERS] = { -1, ... }
;

stock Studio_Slot(playerid)
{
    if (playerid < 0 || playerid >= MAX_PLAYERS)
        return -1;
    return TdsSlotOf[playerid];
}

stock bool:Studio_IsIn(playerid)
    return Studio_Slot(playerid) != -1;

// The player in slot `slot` if they are a member of session `session`.
stock Studio_SlotMember(slot, session)
{
    if (!e_TdsEditor[slot][E_TDS_EDITOR_USED] || e_TdsEditor[slot][E_TDS_EDITOR_SESSION] != session)
        return INVALID_PLAYER_ID;
    return e_TdsEditor[slot][E_TDS_EDITOR_PLAYER];
}

stock Studio_SlotPlayer(slot)
    return e_TdsEditor[slot][E_TDS_EDITOR_USED] ? e_TdsEditor[slot][E_TDS_EDITOR_PLAYER] : INVALID_PLAYER_ID;

stock Studio_GetSession(playerid)
{
    new slot = Studio_Slot(playerid);
    return slot == -1 ? -1 : e_TdsEditor[slot][E_TDS_EDITOR_SESSION];
}

stock Studio_SetSession(playerid, session)
{
    new slot = Studio_Slot(playerid);
    if (slot != -1)
        e_TdsEditor[slot][E_TDS_EDITOR_SESSION] = session;
}

stock Studio_Count()
{
    new count = 0;
    for (new i = 0; i < TDS_MAX_EDITORS; i++)
        if (e_TdsEditor[i][E_TDS_EDITOR_USED])
            count++;
    return count;
}

// Every member of a session:  Session_LoopMembers(playerid, session) { ... }
#define Session_LoopMembers(%0,%1) \
    for (new %0 = Studio_NextMember((%1), INVALID_PLAYER_ID); %0 != INVALID_PLAYER_ID; %0 = Studio_NextMember((%1), %0))

// Every player in the studio:  Studio_LoopPlayers(playerid) { ... }
#define Studio_LoopPlayers(%0) \
    for (new %0 = Studio_NextMember(-2, INVALID_PLAYER_ID); %0 != INVALID_PLAYER_ID; %0 = Studio_NextMember(-2, %0))

// Next member of `session` after `after` (INVALID_PLAYER_ID: the first); session -2 = anyone in the studio.
stock Studio_NextMember(session, after)
{
    if (session == -1)
        return INVALID_PLAYER_ID;

    new start = 0;
    if (after != INVALID_PLAYER_ID)
    {
        start = Studio_Slot(after);
        if (start == -1)
            return INVALID_PLAYER_ID;
        start++;
    }

    for (new slot = start; slot < TDS_MAX_EDITORS; slot++)
    {
        if (!e_TdsEditor[slot][E_TDS_EDITOR_USED])
            continue;
        if (session == -2 || e_TdsEditor[slot][E_TDS_EDITOR_SESSION] == session)
            return e_TdsEditor[slot][E_TDS_EDITOR_PLAYER];
    }
    return INVALID_PLAYER_ID;
}

// The gamemode owns accounts. It answers through a public in
// player/commands/gate.inc; without it (other gamemode) nobody is logged in.
stock bool:Studio_IsLoggedIn(playerid)
    return CallRemoteFunction("Gate_IsPlayerLoggedIn", "i", playerid) == 1;

stock Studio_Enter(playerid)
{
    if (Studio_IsIn(playerid))
        return 0;

    new slot = -1;
    for (new i = 0; i < TDS_MAX_EDITORS; i++)
    {
        if (!e_TdsEditor[i][E_TDS_EDITOR_USED])
        {
            slot = i;
            break;
        }
    }
    if (slot == -1)
        return -1;

    static const clear[E_TDS_EDITOR];
    e_TdsEditor[slot] = clear;
    e_TdsEditor[slot][E_TDS_EDITOR_USED] = true;
    e_TdsEditor[slot][E_TDS_EDITOR_PLAYER] = playerid;
    e_TdsEditor[slot][E_TDS_EDITOR_SESSION] = -1;
    TdsSlotOf[playerid] = slot;

    e_TdsEditor[slot][E_TDS_EDITOR_WORLD] = GetPlayerVirtualWorld(playerid);
    e_TdsEditor[slot][E_TDS_EDITOR_INTERIOR] = GetPlayerInterior(playerid);
    GetPlayerPos(playerid, e_TdsEditor[slot][E_TDS_EDITOR_POS][0], e_TdsEditor[slot][E_TDS_EDITOR_POS][1], e_TdsEditor[slot][E_TDS_EDITOR_POS][2]);
    GetPlayerFacingAngle(playerid, e_TdsEditor[slot][E_TDS_EDITOR_POS][3]);
    GetPlayerTime(playerid, e_TdsEditor[slot][E_TDS_EDITOR_HOUR], e_TdsEditor[slot][E_TDS_EDITOR_MINUTE]);

    Click_ResetSlot(slot);
    Render_ResetSlot(slot);
    Dialog_Reset(playerid);
    DialogMod_Reset(playerid);

    SetPlayerVirtualWorld(playerid, TDS_VW_BASE + playerid);
    SetPlayerInterior(playerid, 0);

    TdsEvent_OnUserLogin(playerid);
    return 1;
}

// restore = false when the player is leaving the server (or died and will respawn).
stock Studio_Leave(playerid, bool:restore = true)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1)
        return 0;

    TdsEvent_OnUserLogout(playerid);

    if (Studio_GetSession(playerid) != -1)
        Session_Leave(playerid);

    TaskBar_Destroy(playerid);
    Render_DestroyAllForPlayer(playerid);
    Interaction_Reset(playerid);
    CancelSelectTextDraw(playerid);

    if (restore)
    {
        if (Dialog_Created(playerid))
            Dialog_Close(playerid);

        SetPlayerVirtualWorld(playerid, e_TdsEditor[slot][E_TDS_EDITOR_WORLD]);
        SetPlayerInterior(playerid, e_TdsEditor[slot][E_TDS_EDITOR_INTERIOR]);
        SetPlayerPos(playerid, e_TdsEditor[slot][E_TDS_EDITOR_POS][0], e_TdsEditor[slot][E_TDS_EDITOR_POS][1], e_TdsEditor[slot][E_TDS_EDITOR_POS][2]);
        SetPlayerFacingAngle(playerid, e_TdsEditor[slot][E_TDS_EDITOR_POS][3]);
        SetPlayerTime(playerid, e_TdsEditor[slot][E_TDS_EDITOR_HOUR], e_TdsEditor[slot][E_TDS_EDITOR_MINUTE]);
        SetCameraBehindPlayer(playerid);
        TogglePlayerControllable(playerid, true);
    }

    Dialog_Reset(playerid);
    Click_ResetSlot(slot);

    static const clear[E_TDS_EDITOR];
    e_TdsEditor[slot] = clear;
    TdsSlotOf[playerid] = -1;
    return 1;
}
