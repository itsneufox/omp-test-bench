// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/session/components/functions/textdraw/circleDraw.inc
#define MAX_CIRCLE_POINTS (120)

/*
    Port: upstream created the dots as global textdraws here. The geometry is
    unchanged, but it is only computed (SessionCircle_Compute); render.inc
    turns the points into each member's player textdraws.
*/
stock bool:SessionCircle_IsCircle(index)
{
    if(index < 0 || index >= MAX_TEXTDRAWS_STUDIO) return false;
    switch(e_SessionDraw[index][E_SESSIONDRAW_FONT]) {
        case E_TYPEFONT_CIRCLE, E_TYPEFONT_HEXAGON, E_TYPEFONT_DIAMOND, E_TYPEFONT_SQUARE, E_TYPEFONT_TRIANGLE, E_TYPEFONT_PARENS, E_TYPEFONT_ARC, E_TYPEFONT_ROUNDED: return true;
    }
    return false;
}
stock E_LANG:SessionCircle_GetNameKey(index)
{
    switch(e_SessionDraw[index][E_SESSIONDRAW_FONT]) {
        case E_TYPEFONT_HEXAGON: return E_LANG_PROGRESS_HEXAGON;
        case E_TYPEFONT_DIAMOND: return E_LANG_PROGRESS_DIAMOND;
        case E_TYPEFONT_SQUARE: return E_LANG_PROGRESS_SQUARE;
        case E_TYPEFONT_TRIANGLE: return E_LANG_PROGRESS_TRIANGLE;
        case E_TYPEFONT_PARENS: return E_LANG_PROGRESS_PARENS;
        case E_TYPEFONT_ARC: return E_LANG_PROGRESS_ARC;
        case E_TYPEFONT_ROUNDED: return E_LANG_ROUNDED_TITLE;
    }
    return E_LANG_PROGRESS_CIRCLE;
}
stock SessionCircle_GetValue(index)
{
    return e_SessionDraw[index][E_SESSIONDRAW_MODEL];
}
stock SessionCircle_SetValue(index, value, bool:execute_query = true)
{
    if(!SessionCircle_IsCircle(index)) return 0;
    new maxv = SessionCircle_GetMax(index);
    if(value < 0) value = 0;
    if(value > maxv) value = maxv;
    if(e_SessionDraw[index][E_SESSIONDRAW_MODEL] == value) return 1;
    e_SessionDraw[index][E_SESSIONDRAW_MODEL] = value;
    if(execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET model = %i WHERE id = %i", value, SessionTextDrawData_GetUniqueId(index))
        );
    }
    SessionCircle_Refresh(index);
    return 1;
}
stock SessionCircle_GetMax(index)
{
    new m = floatround(e_SessionDraw[index][E_SESSIONDRAW_LETTER_SIZE][1]);
    if(m < 1) m = 100;
    return m;
}
stock Float:SessionCircle_GetPolygons(index)
{
    new Float:p = e_SessionDraw[index][E_SESSIONDRAW_LETTER_SIZE][0];
    if(p < 3.0) p = 15.0;
    return p;
}
stock SessionCircle_Pos(Float:angle, Float:distance, Float:sx, Float:sy, &Float:x, &Float:y)
{
    x = sx + (distance * floatsin(-angle, degrees));
    y = sy + (distance * floatcos(angle, degrees));
    return 1;
}

static stock SessionCircle_Edge(Float:sx, Float:sy, Float:ex, Float:ey, Float:ppe, Float:px[], Float:py[], &idx, limit)
{
    for(new Float:t = 0.0; t < 1.0; t += 1.0 / ppe) {
        if(idx >= limit) break;
        px[idx] = sx + (ex - sx) * t;
        py[idx] = sy + (ey - sy) * t;
        idx++;
    }
}

// How many dots the shape has (before the session budget is applied).
static stock SessionCircle_Total(index, Float:poly)
{
    new total = 0;
    switch(e_SessionDraw[index][E_SESSIONDRAW_FONT]) {
        case E_TYPEFONT_CIRCLE: {
            for(new Float:v = 0.0; v < 360.0; v += poly) total++;
        }
        case E_TYPEFONT_HEXAGON: {
            new Float:ppe = 60.0 / poly;
            if(ppe < 1.0) ppe = 1.0;
            for(new e = 0; e < 6; e++)
                for(new Float:t = 0.0; t < 1.0; t += 1.0 / ppe) total++;
        }
        case E_TYPEFONT_DIAMOND, E_TYPEFONT_SQUARE: {
            new Float:ppe = 90.0 / poly;
            if(ppe < 1.0) ppe = 1.0;
            for(new e = 0; e < 4; e++)
                for(new Float:t = 0.0; t < 1.0; t += 1.0 / ppe) total++;
        }
        case E_TYPEFONT_TRIANGLE: {
            new Float:ppe = 120.0 / poly;
            if(ppe < 1.0) ppe = 1.0;
            total = floatround(ppe * 3.0);
        }
        case E_TYPEFONT_PARENS, E_TYPEFONT_ARC: {
            total = floatround(180.0 / poly) + 1;
        }
    }
    if(total > MAX_CIRCLE_POINTS) total = MAX_CIRCLE_POINTS;
    if(total <= 0) total = 1;
    return total;
}

stock Float:SessionCircle_ClampPoly(index)
{
    new Float:poly = e_SessionDraw[index][E_SESSIONDRAW_LETTER_SIZE][0];
    if(poly < 3.0) poly = 3.0;
    if(poly > 45.0) poly = 45.0;
    return poly;
}

// Dots this element may use: its own count, capped by what is left of the
// session's player textdraw budget (TDS_MAX_PIECES).
stock SessionCircle_CountPoints(index)
{
    new total = SessionCircle_Total(index, SessionCircle_ClampPoly(index));
    new left = TDS_MAX_PIECES - Session_GetPieces(Session_OfDraw(index)) + e_SessionDraw[index][E_SESSIONDRAW_PIECES];
    if(total > left) total = left;
    if(total < 0) total = 0;
    return total;
}

// Fills px/py/colours with the shape's dots; returns how many.
stock SessionCircle_Compute(index, Float:px[MAX_CIRCLE_POINTS], Float:py[MAX_CIRCLE_POINTS], colours[MAX_CIRCLE_POINTS], &Float:thick)
{
    new Float:cx = e_SessionDraw[index][E_SESSIONDRAW_POSITION][0];
    new Float:cy = e_SessionDraw[index][E_SESSIONDRAW_POSITION][1];
    new Float:size = e_SessionDraw[index][E_SESSIONDRAW_SIZE][0];
    new Float:maxf = e_SessionDraw[index][E_SESSIONDRAW_LETTER_SIZE][1];
    new value = e_SessionDraw[index][E_SESSIONDRAW_MODEL];
    new color = e_SessionDraw[index][E_SESSIONDRAW_COLOR];
    new bg = e_SessionDraw[index][E_SESSIONDRAW_COLOR_BACKGROUND];
    thick = e_SessionDraw[index][E_SESSIONDRAW_SIZE][1];
    if(size < 2.0) size = 2.0;
    if(size > 50.0) size = 50.0;
    if(thick < 0.1) thick = 0.1;
    if(thick > 3.0) thick = 3.0;
    new Float:poly = SessionCircle_ClampPoly(index);
    new maxv = floatround(maxf);
    if(maxv < 1) maxv = 100;
    if(value < 0) value = 0;
    if(value > maxv) value = maxv;
    new total = SessionCircle_Total(index, poly);
    new limit = SessionCircle_CountPoints(index);
    new percent = (total * value) / maxv;
    new Float:x;
    new Float:y;
    new idx = 0;
    switch(e_SessionDraw[index][E_SESSIONDRAW_FONT]) {
        case E_TYPEFONT_CIRCLE: {
            for(new Float:v = 0.0; v < 360.0; v += poly)
            {
                if(idx >= limit) break;
                SessionCircle_Pos(v + 180.0, size, cx, cy, x, y);
                px[idx] = x; py[idx] = y;
                idx++;
            }
        }
        case E_TYPEFONT_HEXAGON: {
            new Float:coords[6][2];
            for(new Float:i = 0.0; i < 360.0; i += 60.0) {
                SessionCircle_Pos(i + 180.0, size, cx, cy, coords[floatround(i / 60.0)][0], coords[floatround(i / 60.0)][1]);
            }
            new Float:ppe = 60.0 / poly;
            if(ppe < 1.0) ppe = 1.0;
            for(new e = 0; e < 6; e++)
                SessionCircle_Edge(coords[e][0], coords[e][1], coords[(e+1)%6][0], coords[(e+1)%6][1], ppe, px, py, idx, limit);
        }
        case E_TYPEFONT_DIAMOND: {
            new Float:coords[4][2];
            for(new Float:i = 0.0; i < 360.0; i += 90.0) {
                SessionCircle_Pos(i + 180.0, size, cx, cy, coords[floatround(i / 90.0)][0], coords[floatround(i / 90.0)][1]);
            }
            new Float:ppe = 90.0 / poly;
            if(ppe < 1.0) ppe = 1.0;
            for(new e = 0; e < 4; e++)
                SessionCircle_Edge(coords[e][0], coords[e][1], coords[(e+1)%4][0], coords[(e+1)%4][1], ppe, px, py, idx, limit);
        }
        case E_TYPEFONT_TRIANGLE: {
            new Float:coords[3][2];
            if(e_SessionDraw[index][E_SESSIONDRAW_INVERT]) {
                coords[0][0] = cx; coords[0][1] = cy + size;
                coords[1][0] = cx + size; coords[1][1] = cy - size;
                coords[2][0] = cx - size; coords[2][1] = cy - size;
            } else {
                coords[0][0] = cx; coords[0][1] = cy - size;
                coords[1][0] = cx + size; coords[1][1] = cy + size;
                coords[2][0] = cx - size; coords[2][1] = cy + size;
            }
            new Float:ppe = 120.0 / poly;
            if(ppe < 1.0) ppe = 1.0;
            for(new e = 0; e < 3; e++)
                SessionCircle_Edge(coords[e][0], coords[e][1], coords[(e+1)%3][0], coords[(e+1)%3][1], ppe, px, py, idx, limit);
        }
        case E_TYPEFONT_PARENS: {
            new Float:start, Float:finish;
            if(e_SessionDraw[index][E_SESSIONDRAW_INVERT]) {
                start = 180.0;
                finish = 360.0;
            } else {
                start = 0.0;
                finish = 180.0;
            }
            for(new Float:v = start; v <= finish; v += poly)
            {
                if(idx >= limit) break;
                SessionCircle_Pos(v + 180.0, size, cx, cy, x, y);
                px[idx] = x; py[idx] = y;
                idx++;
            }
        }
        case E_TYPEFONT_ARC: {
            for(new Float:v = 270.0; v <= 450.0; v += poly)
            {
                if(idx >= limit) break;
                SessionCircle_Pos(v + 180.0, size, cx, cy, x, y);
                px[idx] = x; py[idx] = y;
                idx++;
            }
        }
        case E_TYPEFONT_SQUARE: {
            new Float:coords[4][2];
            coords[0][0] = cx - size; coords[0][1] = cy - size;
            coords[1][0] = cx + size; coords[1][1] = cy - size;
            coords[2][0] = cx + size; coords[2][1] = cy + size;
            coords[3][0] = cx - size; coords[3][1] = cy + size;
            new Float:ppe = 90.0 / poly;
            if(ppe < 1.0) ppe = 1.0;
            for(new e = 0; e < 4; e++)
                SessionCircle_Edge(coords[e][0], coords[e][1], coords[(e+1)%4][0], coords[(e+1)%4][1], ppe, px, py, idx, limit);
        }
    }
    for(new c = 0; c < idx; c++)
        colours[c] = percent <= c ? bg : color;
    return idx;
}

stock SessionCircle_Refresh(index)
{
    SessionTextDrawData_UpdatePieces(index);
    Render_Element(index);
    return 1;
}
