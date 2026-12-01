/*
    !        neufox's OMP Test Bench: Textdraws Commands (style)
    *        Created by itsneufox

    ?        Description:
             One command per textdraw property. Each changes your selected
             textdraw and shows it again if it's on screen, so you see the
             change at once. Values are limited to what the docs allow (a
             font above 5, for example, can crash the game).
*/

// Boolean parameter: 1 or 0.
static stock bool:TdStyle_ParseBool(const params[], &bool:value)
{
    new number;
    if (sscanf(params, "i", number) || !(0 <= number <= 1))
    {
        return false;
    }
    value = number != 0;
    return true;
}

CMD:tdtext(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new text[TD_MAX_TEXT];
    if (sscanf(params, "s[128]", text))
    {
        return SendUsageMessage(playerid, "/tdtext [text] (~n~ new line, ~r~ red...)");
    }
    PlayerTextDrawSetString(playerid, textid, "%s", text);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d text set.", _:textid);
    return 1;
}

CMD:tdpos(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new Float:x, Float:y;
    if (sscanf(params, "ff", x, y) || !(0.0 <= x <= 640.0) || !(0.0 <= y <= 480.0))
    {
        return SendUsageMessage(playerid, "/tdpos [x 0-640] [y 0-480]");
    }
    PlayerTextDrawSetPos(playerid, textid, x, y);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d moved to %.1f, %.1f.", _:textid, x, y);
    return 1;
}

CMD:tdlettersize(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new Float:width, Float:height;
    if (sscanf(params, "ff", width, height) || !(0.0 <= width <= 20.0) || !(0.0 <= height <= 20.0))
    {
        return SendUsageMessage(playerid, "/tdlettersize [width 0-20] [height 0-20] (default 0.48 1.12)");
    }
    PlayerTextDrawLetterSize(playerid, textid, width, height);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d letter size %.3f x %.3f.", _:textid, width, height);
    return 1;
}

CMD:tdtextsize(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new Float:width, Float:height;
    if (sscanf(params, "ff", width, height) || !(-1280.0 <= width <= 1280.0) || !(-1280.0 <= height <= 1280.0))
    {
        return SendUsageMessage(playerid, "/tdtextsize [width] [height] (-1280 to 1280; box size and click area)");
    }
    PlayerTextDrawTextSize(playerid, textid, width, height);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d text size %.1f x %.1f.", _:textid, width, height);
    return 1;
}

CMD:tdalign(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new alignment;
    if (sscanf(params, "i", alignment) || !(_:TEXT_DRAW_ALIGN_LEFT <= alignment <= _:TEXT_DRAW_ALIGN_RIGHT))
    {
        return SendUsageMessage(playerid, "/tdalign [1 left, 2 centre, 3 right]");
    }
    PlayerTextDrawAlignment(playerid, textid, TEXT_DRAW_ALIGN:alignment);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d alignment %d.", _:textid, alignment);
    return 1;
}

CMD:tdfont(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new font;
    if (sscanf(params, "i", font) || !(_:TEXT_DRAW_FONT_0 <= font <= _:TEXT_DRAW_FONT_MODEL_PREVIEW))
    {
        return SendUsageMessage(playerid, "/tdfont [0-3 text, 4 sprite (text = txd:name), 5 model preview]");
    }
    PlayerTextDrawFont(playerid, textid, TEXT_DRAW_FONT:font);
    Td_Refresh(playerid, textid);
    new name[24];
    Td_GetFontName(TEXT_DRAW_FONT:font, name);
    SendSuccessMessage(playerid, "Textdraw %d font %d (%s).", _:textid, font, name);
    return 1;
}

CMD:tdcolour(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new colour;
    if (sscanf(params, "x", colour))
    {
        return SendUsageMessage(playerid, "/tdcolour [hex RRGGBBAA]");
    }
    PlayerTextDrawColour(playerid, textid, colour);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d colour %08x.", _:textid, colour);
    return 1;
}

CMD:tdbgcolour(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new colour;
    if (sscanf(params, "x", colour))
    {
        return SendUsageMessage(playerid, "/tdbgcolour [hex RRGGBBAA] (shadow/outline colour, model preview background)");
    }
    PlayerTextDrawBackgroundColour(playerid, textid, colour);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d background colour %08x.", _:textid, colour);
    return 1;
}

CMD:tdbox(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new bool:enable;
    if (!TdStyle_ParseBool(params, enable))
    {
        return SendUsageMessage(playerid, "/tdbox [1 or 0] (/tdtextsize sets the box size)");
    }
    PlayerTextDrawUseBox(playerid, textid, enable);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d box %s.", _:textid, enable ? ("on") : ("off"));
    return 1;
}

CMD:tdboxcolour(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new colour;
    if (sscanf(params, "x", colour))
    {
        return SendUsageMessage(playerid, "/tdboxcolour [hex RRGGBBAA]");
    }
    PlayerTextDrawBoxColour(playerid, textid, colour);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d box colour %08x.", _:textid, colour);
    return 1;
}

CMD:tdshadow(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new size;
    if (sscanf(params, "i", size) || !(0 <= size <= 10))
    {
        return SendUsageMessage(playerid, "/tdshadow [size 0-10]");
    }
    PlayerTextDrawSetShadow(playerid, textid, size);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d shadow %d.", _:textid, size);
    return 1;
}

CMD:tdoutline(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new size;
    if (sscanf(params, "i", size) || !(0 <= size <= 10))
    {
        return SendUsageMessage(playerid, "/tdoutline [size 0-10]");
    }
    PlayerTextDrawSetOutline(playerid, textid, size);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d outline %d.", _:textid, size);
    return 1;
}

CMD:tdproportional(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new bool:enable;
    if (!TdStyle_ParseBool(params, enable))
    {
        return SendUsageMessage(playerid, "/tdproportional [1 or 0]");
    }
    PlayerTextDrawSetProportional(playerid, textid, enable);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d proportional %s.", _:textid, enable ? ("on") : ("off"));
    return 1;
}

CMD:tdselectable(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new bool:enable;
    if (!TdStyle_ParseBool(params, enable))
    {
        return SendUsageMessage(playerid, "/tdselectable [1 or 0] (then /tdmouse to click it)");
    }
    PlayerTextDrawSetSelectable(playerid, textid, enable);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d selectable %s.", _:textid, enable ? ("on") : ("off"));
    return 1;
}

CMD:tdmodel(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new model;
    if (sscanf(params, "i", model) || !(0 <= model <= 20000))
    {
        return SendUsageMessage(playerid, "/tdmodel [model 0-20000] (needs /tdfont 5 and a /tdtextsize like 100 100)");
    }
    PlayerTextDrawSetPreviewModel(playerid, textid, model);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d preview model %d.", _:textid, model);
    return 1;
}

CMD:tdrot(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new Float:rx, Float:ry, Float:rz, Float:zoom;
    if (sscanf(params, "fffF(1.0)", rx, ry, rz, zoom) || !(-360.0 <= rx <= 360.0) || !(-360.0 <= ry <= 360.0) || !(-360.0 <= rz <= 360.0) || !(0.1 <= zoom <= 50.0))
    {
        return SendUsageMessage(playerid, "/tdrot [rx] [ry] [rz] [zoom 0.1-50, default 1] (angles -360 to 360)");
    }
    PlayerTextDrawSetPreviewRot(playerid, textid, rx, ry, rz, zoom);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d preview rotation %.1f, %.1f, %.1f, zoom %.2f.", _:textid, rx, ry, rz, zoom);
    return 1;
}

CMD:tdvehcol(playerid, params[])
{
    new const PlayerText:textid = Td_RequireSelected(playerid);
    if (textid == INVALID_PLAYER_TEXT_DRAW) return 1;
    new colour1, colour2;
    if (sscanf(params, "ii", colour1, colour2) || !(-1 <= colour1 <= 255) || !(-1 <= colour2 <= 255))
    {
        return SendUsageMessage(playerid, "/tdvehcol [colour 1] [colour 2] (-1 to 255, for a vehicle /tdmodel)");
    }
    PlayerTextDrawSetPreviewVehicleColours(playerid, textid, colour1, colour2);
    Td_Refresh(playerid, textid);
    SendSuccessMessage(playerid, "Textdraw %d preview vehicle colours %d, %d.", _:textid, colour1, colour2);
    return 1;
}
