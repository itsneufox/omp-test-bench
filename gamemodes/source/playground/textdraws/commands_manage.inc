/*
    !        neufox's OMP Test Bench: Textdraws Commands (manage)
    *        Created by itsneufox

    ?        Description:
             Making, picking, showing, reading and destroying your textdraws.
             Most commands act on your selected textdraw (see api.inc).
*/

CMD:tdcreate(playerid, params[])
{
    new text[TD_MAX_TEXT];
    if (sscanf(params, "s[128]", text))
    {
        return SendUsageMessage(playerid, "/tdcreate [text] (made in the middle of the screen; /tdpos moves it)");
    }
    if (Td_GetCount(playerid) >= TD_MAX_PER_PLAYER)
    {
        return SendErrorMessage(playerid, "You already have %d textdraws. /tddestroy or /tdcleanup first.", TD_MAX_PER_PLAYER);
    }
    new const PlayerText:textid = Td_Create(playerid, 320.0, 240.0, text);
    if (textid == INVALID_PLAYER_TEXT_DRAW)
    {
        return SendErrorMessage(playerid, "CreatePlayerTextDraw failed.");
    }
    SendSuccessMessage(playerid, "Textdraw %d created, shown and selected. /tdhelp lists what you can change.", _:textid);
    return 1;
}

CMD:tdlist(playerid, params[])
{
    new const count = Td_GetCount(playerid);
    if (count == 0)
    {
        return SendInfoMessage(playerid, "You have no textdraws. /tdcreate makes one.");
    }
    new text[TD_MAX_TEXT];
    SendInfoMessage(playerid, "Your textdraws (%d of %d):", count, TD_MAX_PER_PLAYER);
    for (new i; i < count; i++)
    {
        new const PlayerText:textid = Td_GetByIndex(playerid, i);
        PlayerTextDrawGetString(playerid, textid, text);
        SendInfoMessage(playerid, "%s%d: \"%.40s\" (%s)", textid == Td_GetSelected(playerid) ? ("> ") : (""), _:textid, text, IsPlayerTextDrawVisible(playerid, textid) ? ("shown") : ("hidden"));
    }
    return 1;
}

CMD:tdselect(playerid, params[])
{
    new id;
    if (sscanf(params, "i", id))
    {
        return SendUsageMessage(playerid, "/tdselect [textdraw ID] (/tdlist shows yours)");
    }
    if (!Td_Select(playerid, PlayerText:id))
    {
        return SendErrorMessage(playerid, "Textdraw %d isn't one of yours. /tdlist shows yours.", id);
    }
    SendSuccessMessage(playerid, "Textdraw %d selected.", id);
    return 1;
}

CMD:tdinfo(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW)
    {
        return 1;
    }
    new text[TD_MAX_TEXT], font_name[24];
    new Float:x, Float:y, Float:lw, Float:lh, Float:tw, Float:th, Float:rx, Float:ry, Float:rz, Float:zoom, colour1, colour2;
    PlayerTextDrawGetString(playerid, textid, text);
    PlayerTextDrawGetPos(playerid, textid, x, y);
    PlayerTextDrawGetLetterSize(playerid, textid, lw, lh);
    PlayerTextDrawGetTextSize(playerid, textid, tw, th);
    PlayerTextDrawGetPreviewRot(playerid, textid, rx, ry, rz, zoom);
    PlayerTextDrawGetPreviewVehicleColours(playerid, textid, colour1, colour2);
    new const TEXT_DRAW_FONT:font = PlayerTextDrawGetFont(playerid, textid);
    Td_GetFontName(font, font_name);

    SendInfoMessage(playerid, "Textdraw %d: valid %d, shown %d, text \"%.60s\"", _:textid, IsValidPlayerTextDraw(playerid, textid), IsPlayerTextDrawVisible(playerid, textid), text);
    SendInfoMessage(playerid, "Pos %.1f, %.1f | letter size %.3f x %.3f | text size %.1f x %.1f", x, y, lw, lh, tw, th);
    SendInfoMessage(playerid, "Align %d | font %d (%s) | proportional %d | selectable %d", _:PlayerTextDrawGetAlignment(playerid, textid), _:font, font_name, PlayerTextDrawIsProportional(playerid, textid), PlayerTextDrawIsSelectable(playerid, textid));
    SendInfoMessage(playerid, "Colour %08x | background %08x | box %d, colour %08x | shadow %d | outline %d", PlayerTextDrawGetColour(playerid, textid), PlayerTextDrawGetBackgroundColour(playerid, textid), PlayerTextDrawIsBox(playerid, textid), PlayerTextDrawGetBoxColour(playerid, textid), PlayerTextDrawGetShadow(playerid, textid), PlayerTextDrawGetOutline(playerid, textid));
    SendInfoMessage(playerid, "Preview model %d | rot %.1f, %.1f, %.1f zoom %.2f | vehicle colours %d, %d", PlayerTextDrawGetPreviewModel(playerid, textid), rx, ry, rz, zoom, colour1, colour2);
    return 1;
}

CMD:tdshow(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW)
    {
        return 1;
    }
    if (!PlayerTextDrawShow(playerid, textid))
    {
        return SendErrorMessage(playerid, "PlayerTextDrawShow failed for textdraw %d.", _:textid);
    }
    SendSuccessMessage(playerid, "Textdraw %d shown.", _:textid);
    return 1;
}

CMD:tdhide(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW)
    {
        return 1;
    }
    if (!PlayerTextDrawHide(playerid, textid))
    {
        return SendErrorMessage(playerid, "PlayerTextDrawHide failed for textdraw %d.", _:textid);
    }
    SendSuccessMessage(playerid, "Textdraw %d hidden. /tdshow brings it back.", _:textid);
    return 1;
}

CMD:tddestroy(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW)
    {
        return 1;
    }
    Td_Destroy(playerid, textid);
    new const PlayerText:selected = Td_GetSelected(playerid);
    if (selected == INVALID_PLAYER_TEXT_DRAW)
    {
        return SendSuccessMessage(playerid, "Textdraw %d destroyed. You have none left.", _:textid);
    }
    SendSuccessMessage(playerid, "Textdraw %d destroyed. Textdraw %d is selected now.", _:textid, _:selected);
    return 1;
}

CMD:tdcleanup(playerid, params[])
{
    new const count = Td_GetCount(playerid);
    Td_ReleaseAll(playerid);
    SendSuccessMessage(playerid, "Your %d textdraws were destroyed.", count);
    return 1;
}

CMD:tdmouse(playerid, params[])
{
    new colour;
    if (sscanf(params, "X(FF0000FF)", colour))
    {
        return SendUsageMessage(playerid, "/tdmouse [hover colour, hex RRGGBBAA] (then click a /tdselectable textdraw)");
    }
    if (!SelectTextDraw(playerid, colour))
    {
        return SendErrorMessage(playerid, "SelectTextDraw failed.");
    }
    Td_SetMouse(playerid, true);
    SendSuccessMessage(playerid, "Cursor on (hover colour %08x). Click a selectable textdraw, ESC or /tdmouseoff to stop.", colour);
    return 1;
}

CMD:tdmouseoff(playerid, params[])
{
    if (!CancelSelectTextDraw(playerid))
    {
        return SendErrorMessage(playerid, "CancelSelectTextDraw failed.");
    }
    Td_SetMouse(playerid, false);
    SendSuccessMessage(playerid, "Cursor off.");
    return 1;
}
