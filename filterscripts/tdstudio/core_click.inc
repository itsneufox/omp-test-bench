/*
    Textdraw Studio port: clickable player textdraws.

    Replaces upstream's textdraw-simple-click include. A clickable textdraw
    is registered with a callback name and a value:

        PlayerTextDrawCreateClick(playerid, "TaskBar_Buttons", draw, index);
        PlayerTextDrawClick:TaskBar_Buttons(playerid, index) { ... }

    Only the studio's own UI registers clicks (taskbar, sprite browser),
    so a short list per editor slot is enough.
*/

#define TDS_MAX_CLICKS      (96)

#define PlayerTextDrawClick:%0(%1) \
    forward txdclk_%0(%1); public txdclk_%0(%1)

#define PlayerTextDrawCreateClick(%0,%1, \
    PlayerTextDrawSetClick(%0, #%1,

enum E_TDS_CLICK {
    PlayerText:E_TDS_CLICK_DRAW,
    E_TDS_CLICK_PARAMS,
    E_TDS_CLICK_CALLBACK[32]
};

static e_TdsClick[TDS_MAX_EDITORS][TDS_MAX_CLICKS][E_TDS_CLICK];

stock Click_ResetSlot(slot)
{
    for (new i = 0; i < TDS_MAX_CLICKS; i++)
    {
        e_TdsClick[slot][i][E_TDS_CLICK_DRAW] = INVALID_PLAYER_TEXT_DRAW;
        e_TdsClick[slot][i][E_TDS_CLICK_CALLBACK][0] = EOS;
    }
}

stock PlayerTextDrawSetClick(playerid, const callback[], PlayerText:playertextid, params = -1)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1 || playertextid == INVALID_PLAYER_TEXT_DRAW)
        return false;

    new free = -1;
    for (new i = 0; i < TDS_MAX_CLICKS; i++)
    {
        if (e_TdsClick[slot][i][E_TDS_CLICK_DRAW] == playertextid)
        {
            free = i;
            break;
        }
        if (free == -1 && e_TdsClick[slot][i][E_TDS_CLICK_DRAW] == INVALID_PLAYER_TEXT_DRAW)
            free = i;
    }
    if (free == -1)
        return false;

    e_TdsClick[slot][free][E_TDS_CLICK_DRAW] = playertextid;
    e_TdsClick[slot][free][E_TDS_CLICK_PARAMS] = params;
    strcopy(e_TdsClick[slot][free][E_TDS_CLICK_CALLBACK], callback);
    return true;
}

// Forget a textdraw (call before destroying it).
stock PlayerTextDrawUnsetClick(playerid, PlayerText:playertextid)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1)
        return;

    for (new i = 0; i < TDS_MAX_CLICKS; i++)
    {
        if (e_TdsClick[slot][i][E_TDS_CLICK_DRAW] != playertextid)
            continue;

        e_TdsClick[slot][i][E_TDS_CLICK_DRAW] = INVALID_PLAYER_TEXT_DRAW;
        e_TdsClick[slot][i][E_TDS_CLICK_CALLBACK][0] = EOS;
    }
}

// Returns true when the click belonged to a registered UI textdraw.
stock bool:Click_Handle(playerid, PlayerText:playertextid)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1)
        return false;

    for (new i = 0; i < TDS_MAX_CLICKS; i++)
    {
        if (e_TdsClick[slot][i][E_TDS_CLICK_DRAW] != playertextid || isnull(e_TdsClick[slot][i][E_TDS_CLICK_CALLBACK]))
            continue;

        new callback[32 + 8];
        format(callback, sizeof callback, "txdclk_%s", e_TdsClick[slot][i][E_TDS_CLICK_CALLBACK]);
        CallLocalFunction(callback, "ii", playerid, e_TdsClick[slot][i][E_TDS_CLICK_PARAMS]);
        return true;
    }
    return false;
}
