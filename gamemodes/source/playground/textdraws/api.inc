/*
    !        neufox's OMP Test Bench: Textdraws Playground API
    *        Created by itsneufox

    ?        Description:
             The player textdraws each player made with /tdcreate. The server
             has no global textdraws (config.json: "textdraw": {"global_limit": 0}),
             so the playground only makes player textdraws.

             A player owns up to TD_MAX_PER_PLAYER of them. The "selected"
             one is the one the /td commands change. They're destroyed when
             the player leaves, types /tdcleanup or /cleanup.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================

// Textdraws one player can make (the per-player pool is 2304, shared with
// the NPC debug panel and the shell game log).
#define TD_MAX_PER_PLAYER           (100)

// Longest text /tdcreate and /tdtext take.
#define TD_MAX_TEXT                 (128)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static PlayerText:Td_Ids[MAX_PLAYERS][TD_MAX_PER_PLAYER];
static Td_Count[MAX_PLAYERS];
static PlayerText:Td_Selected[MAX_PLAYERS] = { INVALID_PLAYER_TEXT_DRAW, ... };
static bool:Td_Mouse[MAX_PLAYERS];

static stock bool:Td_IsPlayerIndex(const playerid)
{
    return 0 <= playerid < MAX_PLAYERS;
}

// ==============================================================================================================================================================
// Owned textdraws
// ==============================================================================================================================================================

// How many textdraws the player made.
stock Td_GetCount(const playerid)
{
    if (!Td_IsPlayerIndex(playerid))
    {
        return 0;
    }
    return Td_Count[playerid];
}

// The player's `index`th textdraw (0 to Td_GetCount - 1), or INVALID_PLAYER_TEXT_DRAW.
stock PlayerText:Td_GetByIndex(const playerid, const index)
{
    if (!Td_IsPlayerIndex(playerid) || !(0 <= index < Td_Count[playerid]))
    {
        return INVALID_PLAYER_TEXT_DRAW;
    }
    return Td_Ids[playerid][index];
}

// Where `textid` is in the player's list, or -1 if they didn't make it.
stock Td_FindIndex(const playerid, const PlayerText:textid)
{
    if (!Td_IsPlayerIndex(playerid) || textid == INVALID_PLAYER_TEXT_DRAW)
    {
        return -1;
    }
    for (new i; i < Td_Count[playerid]; i++)
    {
        if (Td_Ids[playerid][i] == textid)
        {
            return i;
        }
    }
    return -1;
}

stock bool:Td_IsOwned(const playerid, const PlayerText:textid)
{
    return Td_FindIndex(playerid, textid) != -1;
}

// The textdraw the player's commands change, or INVALID_PLAYER_TEXT_DRAW.
stock PlayerText:Td_GetSelected(const playerid)
{
    if (!Td_IsPlayerIndex(playerid))
    {
        return INVALID_PLAYER_TEXT_DRAW;
    }
    return Td_Selected[playerid];
}

// Selects one of the player's own textdraws. False if it isn't theirs.
stock bool:Td_Select(const playerid, const PlayerText:textid)
{
    if (!Td_IsOwned(playerid, textid))
    {
        return false;
    }
    Td_Selected[playerid] = textid;
    return true;
}

// The selected textdraw, or INVALID_PLAYER_TEXT_DRAW after telling the player
// they have none.
stock PlayerText:Td_RequireSelected(const playerid)
{
    new const PlayerText:textid = Td_GetSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW)
    {
        SendErrorMessage(playerid, "You have no textdraw selected. /tdcreate makes one, /tdselect picks one.");
    }
    return textid;
}

// Makes a player textdraw at (x, y), shows it and selects it. `text` is
// shown as it is (never used as a format). Returns its ID or
// INVALID_PLAYER_TEXT_DRAW (limit reached, or the player isn't a real player).
stock PlayerText:Td_Create(const playerid, const Float:x, const Float:y, const text[])
{
    if (!Td_IsPlayerIndex(playerid) || Td_Count[playerid] >= TD_MAX_PER_PLAYER || text[0] == EOS)
    {
        return INVALID_PLAYER_TEXT_DRAW;
    }
    new const PlayerText:textid = CreatePlayerTextDraw(playerid, x, y, "%s", text);
    // CreatePlayerTextDraw returns 0, not INVALID_PLAYER_TEXT_DRAW, for a
    // player that isn't in the pool, so only IsValidPlayerTextDraw is trusted.
    if (textid == INVALID_PLAYER_TEXT_DRAW || !IsValidPlayerTextDraw(playerid, textid) || Td_IsOwned(playerid, textid))
    {
        return INVALID_PLAYER_TEXT_DRAW;
    }
    Td_Ids[playerid][Td_Count[playerid]++] = textid;
    Td_Selected[playerid] = textid;
    PlayerTextDrawShow(playerid, textid);
    return textid;
}

// Destroys one of the player's own textdraws. The newest one left becomes selected.
stock bool:Td_Destroy(const playerid, const PlayerText:textid)
{
    new const index = Td_FindIndex(playerid, textid);
    if (index == -1)
    {
        return false;
    }
    PlayerTextDrawDestroy(playerid, textid);
    for (new i = index; i < Td_Count[playerid] - 1; i++)
    {
        Td_Ids[playerid][i] = Td_Ids[playerid][i + 1];
    }
    Td_Count[playerid]--;
    if (Td_Selected[playerid] == textid)
    {
        Td_Selected[playerid] = Td_Count[playerid] > 0 ? Td_Ids[playerid][Td_Count[playerid] - 1] : INVALID_PLAYER_TEXT_DRAW;
    }
    return true;
}

// Destroys every textdraw the player made and turns their mouse cursor off.
stock Td_ReleaseAll(const playerid)
{
    if (!Td_IsPlayerIndex(playerid))
    {
        return 0;
    }
    for (new i; i < Td_Count[playerid]; i++)
    {
        PlayerTextDrawDestroy(playerid, Td_Ids[playerid][i]);
    }
    Td_Count[playerid] = 0;
    Td_Selected[playerid] = INVALID_PLAYER_TEXT_DRAW;
    if (Td_Mouse[playerid])
    {
        CancelSelectTextDraw(playerid);
        Td_Mouse[playerid] = false;
    }
    return 1;
}

// Shows the textdraw again if it's on screen, so a change shows up at once.
stock Td_Refresh(const playerid, const PlayerText:textid)
{
    if (IsPlayerTextDrawVisible(playerid, textid))
    {
        PlayerTextDrawShow(playerid, textid);
    }
    return 1;
}

// /tdmouse: the player's cursor is on (SelectTextDraw).
stock bool:Td_IsMouseOn(const playerid)
{
    return Td_IsPlayerIndex(playerid) && Td_Mouse[playerid];
}

stock Td_SetMouse(const playerid, const bool:on)
{
    if (Td_IsPlayerIndex(playerid))
    {
        Td_Mouse[playerid] = on;
    }
    return 1;
}

// Name of a textdraw font (0-5), for /tdinfo.
stock Td_GetFontName(const TEXT_DRAW_FONT:font, name[], const size = sizeof(name))
{
    static const names[][] = { "bank", "standard", "spaceage", "heading", "sprite", "model preview" };
    if (0 <= _:font < sizeof(names))
    {
        strcopy(name, names[_:font], size);
    }
    else
    {
        format(name, size, "unknown (%d)", _:font);
    }
    return 1;
}
