/*
    Textdraw Studio port: drawing the design with player textdraws.

    Upstream keeps one global textdraw per element and shows it to every
    player. The port never creates a global textdraw: each session member
    gets their own copy of every element as player textdraws ("pieces").
    A text/sprite/model element is one piece; circles and other progress
    shapes are one piece per dot (up to MAX_CIRCLE_POINTS) and a rounded box
    up to six.

    The pieces of one element for one member form a list in that member's
    editor slot. Every edit re-applies the element to every member's copy
    (Render_Element); a joining member gets copies of everything, a leaving
    member's copies are destroyed.

    A session's design may use at most TDS_MAX_PIECES pieces (counted once;
    each member holds that many), so with the editor UI one member never
    needs more than about TDS_MAX_PIECES + 160 player textdraws.
*/

static
    PlayerText:RenderPieceDraw[TDS_MAX_EDITORS][TDS_MAX_PIECES],
    RenderPieceColour[TDS_MAX_EDITORS][TDS_MAX_PIECES],
    RenderPieceNext[TDS_MAX_EDITORS][TDS_MAX_PIECES],
    RenderFree[TDS_MAX_EDITORS],
    RenderHead[TDS_MAX_EDITORS][TDS_MAX_ELEMENTS],
    bool:RenderHidden[TDS_MAX_EDITORS]
;

stock Render_ResetSlot(slot)
{
    for (new i = 0; i < TDS_MAX_PIECES; i++)
    {
        RenderPieceDraw[slot][i] = INVALID_PLAYER_TEXT_DRAW;
        RenderPieceNext[slot][i] = (i + 1 < TDS_MAX_PIECES) ? (i + 1) : (-1);
    }
    RenderFree[slot] = 0;
    for (new i = 0; i < TDS_MAX_ELEMENTS; i++)
        RenderHead[slot][i] = -1;
    RenderHidden[slot] = false;
}

static stock Render_AddPiece(slot, local, PlayerText:draw, colour)
{
    new piece = RenderFree[slot];
    if (piece == -1)
        return 0;

    RenderFree[slot] = RenderPieceNext[slot][piece];
    RenderPieceDraw[slot][piece] = draw;
    RenderPieceColour[slot][piece] = colour;
    RenderPieceNext[slot][piece] = RenderHead[slot][local];
    RenderHead[slot][local] = piece;
    return 1;
}

stock Render_DestroyForPlayer(playerid, index)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1)
        return;

    new local = Session_LocalDraw(index);
    for (new piece = RenderHead[slot][local], next; piece != -1; piece = next)
    {
        next = RenderPieceNext[slot][piece];
        PlayerTextDrawDestroy(playerid, RenderPieceDraw[slot][piece]);
        RenderPieceDraw[slot][piece] = INVALID_PLAYER_TEXT_DRAW;
        RenderPieceNext[slot][piece] = RenderFree[slot];
        RenderFree[slot] = piece;
    }
    RenderHead[slot][local] = -1;
}

stock Render_DestroyAllForPlayer(playerid)
{
    new session = Studio_GetSession(playerid);
    if (session == -1)
        return;

    for (new i = 0; i < TDS_MAX_ELEMENTS; i++)
        Render_DestroyForPlayer(playerid, Session_DrawBase(session) + i);
}

// Number of pieces an element needs (also what it is charged against the budget).
stock Render_CountPieces(index)
{
    if (SessionRounded_IsRounded(index))
        return SessionRounded_CountPieces(index);

    if (SessionCircle_IsCircle(index))
        return SessionCircle_CountPoints(index);

    return 1;
}

// Applies every property of a plain element to one player textdraw.
static stock Render_Apply(playerid, PlayerText:draw, index, colour)
{
    new Float:x, Float:y;

    SessionTextDrawData_GetPosition(index, x, y);
    PlayerTextDrawSetPos(playerid, draw, x, y);

    SessionTextDrawData_GetSize(index, x, y);
    PlayerTextDrawTextSize(playerid, draw, x, y);

    new E_TYPEALIGNMENT:align = SessionTextDrawData_GetAlign(index);
    if (align != E_TYPEALIGNMENT_INVALID)
        PlayerTextDrawAlignment(playerid, draw, TEXT_DRAW_ALIGN:_:align);

    PlayerTextDrawColour(playerid, draw, colour);
    PlayerTextDrawSetShadow(playerid, draw, SessionTextDrawData_GetShadow(index));
    PlayerTextDrawSetOutline(playerid, draw, SessionTextDrawData_GetOutline(index));
    PlayerTextDrawBackgroundColour(playerid, draw, SessionTextDrawData_GetColorBG(index));
    PlayerTextDrawFont(playerid, draw, TEXT_DRAW_FONT:_:SessionTextDrawData_GetFont(index));
    PlayerTextDrawSetProportional(playerid, draw, SessionTextDrawData_GetPropor(index));
    PlayerTextDrawSetSelectable(playerid, draw, SessionTextDrawData_GetSelect(index));

    switch (SessionTextDrawData_GetFont(index))
    {
        case E_TYPEFONT_SPRITE: {}
        case E_TYPEFONT_MODEL:
        {
            new Float:rotation[4], colours[2];
            PlayerTextDrawSetPreviewModel(playerid, draw, SessionTextDrawData_GetModel(index));
            SessionTextDrawData_GetModelRot(index, rotation[0], rotation[1], rotation[2], rotation[3]);
            PlayerTextDrawSetPreviewRot(playerid, draw, rotation[0], rotation[1], rotation[2], rotation[3]);
            SessionTextDrawData_GetModelCol(index, colours[0], colours[1]);
            PlayerTextDrawSetPreviewVehicleColours(playerid, draw, colours[0], colours[1]);
        }
        default:
        {
            SessionTextDrawData_GetLettSize(index, x, y);
            PlayerTextDrawLetterSize(playerid, draw, x, y);
            PlayerTextDrawUseBox(playerid, draw, SessionTextDrawData_GetBox(index));
            PlayerTextDrawBoxColour(playerid, draw, SessionTextDrawData_GetColorBox(index));
        }
    }

    new text[TDS_TEXT_SIZE];
    SessionTextDrawData_GetString(index, text);
    Util_ConverterTextdrawText(text);
    if (isnull(text))
        text = "_";
    PlayerTextDrawSetString(playerid, draw, text);
}

stock PlayerText:Render_Create(playerid, slot, local, Float:x, Float:y, const text[], colour)
{
    new PlayerText:draw = CreatePlayerTextDraw(playerid, x, y, text);
    if (draw == INVALID_PLAYER_TEXT_DRAW)
        return INVALID_PLAYER_TEXT_DRAW;

    if (!Render_AddPiece(slot, local, draw, colour))
    {
        PlayerTextDrawDestroy(playerid, draw);
        return INVALID_PLAYER_TEXT_DRAW;
    }
    return draw;
}

// (Re)builds one element for one member.
stock Render_ElementForPlayer(playerid, index)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1 || Studio_GetSession(playerid) != Session_OfDraw(index))
        return;

    new local = Session_LocalDraw(index);

    // A plain element that already has its textdraw is updated in place,
    // so it keeps its ID (and with it its place in the drawing order).
    if (!SessionCircle_IsCircle(index) && RenderHead[slot][local] != -1 && RenderPieceNext[slot][RenderHead[slot][local]] == -1)
    {
        new piece = RenderHead[slot][local];
        Render_Apply(playerid, RenderPieceDraw[slot][piece], index, SessionTextDrawData_GetColor(index));
        RenderPieceColour[slot][piece] = SessionTextDrawData_GetColor(index);
        if (!RenderHidden[slot])
            PlayerTextDrawShow(playerid, RenderPieceDraw[slot][piece]);
        return;
    }

    Render_DestroyForPlayer(playerid, index);

    if (SessionRounded_IsRounded(index))
    {
        new Float:piece[4], sprite[32], colour = SessionTextDrawData_GetColor(index);
        for (new p = 0; p < ROUNDED_MAX_PIECES; p++)
        {
            if (!SessionRounded_GetPieceOf(index, p, piece[0], piece[1], piece[2], piece[3], sprite))
                continue;

            new PlayerText:draw = Render_Create(playerid, slot, local, piece[0], piece[1], sprite, colour);
            if (draw == INVALID_PLAYER_TEXT_DRAW)
                break;

            PlayerTextDrawFont(playerid, draw, TEXT_DRAW_FONT_SPRITE_DRAW);
            PlayerTextDrawTextSize(playerid, draw, piece[2], piece[3]);
            PlayerTextDrawColour(playerid, draw, colour);
            PlayerTextDrawSetShadow(playerid, draw, 0);
            PlayerTextDrawSetSelectable(playerid, draw, false);
        }
    }
    else if (SessionCircle_IsCircle(index))
    {
        new Float:px[MAX_CIRCLE_POINTS], Float:py[MAX_CIRCLE_POINTS], colours[MAX_CIRCLE_POINTS], Float:thick;
        new count = SessionCircle_Compute(index, px, py, colours, thick);
        for (new c = 0; c < count; c++)
        {
            new PlayerText:draw = Render_Create(playerid, slot, local, px[c], py[c], ".", colours[c]);
            if (draw == INVALID_PLAYER_TEXT_DRAW)
                break;

            PlayerTextDrawAlignment(playerid, draw, TEXT_DRAW_ALIGN_CENTER);
            PlayerTextDrawLetterSize(playerid, draw, thick, thick * 3.0);
            PlayerTextDrawSetShadow(playerid, draw, 0);
            PlayerTextDrawColour(playerid, draw, colours[c]);
            PlayerTextDrawSetSelectable(playerid, draw, false);
        }
    }
    else
    {
        new Float:x, Float:y;
        SessionTextDrawData_GetPosition(index, x, y);
        new PlayerText:draw = Render_Create(playerid, slot, local, x, y, "_", SessionTextDrawData_GetColor(index));
        if (draw != INVALID_PLAYER_TEXT_DRAW)
            Render_Apply(playerid, draw, index, SessionTextDrawData_GetColor(index));
    }

    if (!RenderHidden[slot])
        Render_ShowElement(playerid, slot, local);
}

static stock Render_ShowElement(playerid, slot, local)
{
    for (new piece = RenderHead[slot][local]; piece != -1; piece = RenderPieceNext[slot][piece])
        PlayerTextDrawShow(playerid, RenderPieceDraw[slot][piece]);
}

// Re-applies an element for every member of its session.
stock Render_Element(index)
{
    new session = Session_OfDraw(index);
    Session_LoopMembers(playerid, session)
        Render_ElementForPlayer(playerid, index);
}

stock Render_DestroyElement(index)
{
    new session = Session_OfDraw(index);
    Session_LoopMembers(playerid, session)
        Render_DestroyForPlayer(playerid, index);
}

// Everything of the player's session, in layer order (a joining member).
stock Render_AllForPlayer(playerid)
{
    new session = Studio_GetSession(playerid);
    if (session == -1)
        return;

    SessionDraws_Loop(i, session)
        Render_ElementForPlayer(playerid, i);
}

// Sprite browser: the design is hidden while it is open.
stock Render_SetHidden(playerid, bool:hidden)
{
    new slot = Studio_Slot(playerid), session = Studio_GetSession(playerid);
    if (slot == -1)
        return;

    RenderHidden[slot] = hidden;
    if (session == -1)
        return;

    for (new local = 0; local < TDS_MAX_ELEMENTS; local++)
    {
        for (new piece = RenderHead[slot][local]; piece != -1; piece = RenderPieceNext[slot][piece])
        {
            if (hidden)
                PlayerTextDrawHide(playerid, RenderPieceDraw[slot][piece]);
            else
                PlayerTextDrawShow(playerid, RenderPieceDraw[slot][piece]);
        }
    }
}

// Selection feedback: tint one member's copy, or put its colours back.
stock Render_SetColourForPlayer(playerid, index, colour, bool:restore = false)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1 || Studio_GetSession(playerid) != Session_OfDraw(index))
        return;

    new local = Session_LocalDraw(index);
    for (new piece = RenderHead[slot][local]; piece != -1; piece = RenderPieceNext[slot][piece])
    {
        PlayerTextDrawColour(playerid, RenderPieceDraw[slot][piece], restore ? RenderPieceColour[slot][piece] : colour);
        if (!RenderHidden[slot])
            PlayerTextDrawShow(playerid, RenderPieceDraw[slot][piece]);
    }
}

// Which element (of the player's session) a clicked textdraw belongs to, or -1.
stock Render_FindElement(playerid, PlayerText:draw)
{
    new slot = Studio_Slot(playerid), session = Studio_GetSession(playerid);
    if (slot == -1 || session == -1)
        return -1;

    for (new local = 0; local < TDS_MAX_ELEMENTS; local++)
        for (new piece = RenderHead[slot][local]; piece != -1; piece = RenderPieceNext[slot][piece])
            if (RenderPieceDraw[slot][piece] == draw)
                return Session_DrawBase(session) + local;

    return -1;
}

// Player textdraws this player holds for the design.
stock Render_PlayerPieces(playerid)
{
    new slot = Studio_Slot(playerid), count = 0;
    if (slot == -1)
        return 0;

    for (new i = 0; i < TDS_MAX_PIECES; i++)
        if (RenderPieceDraw[slot][i] != INVALID_PLAYER_TEXT_DRAW)
            count++;
    return count;
}
