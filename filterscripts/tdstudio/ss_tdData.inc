// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/session/components/functions/textdraw/textdrawData.inc



/*

                    .oooooo..o ooooooooooooo   .oooooo.     .oooooo.   oooo    oooo  .oooooo..o
                    d8P'    `Y8 8'   888   `8  d8P'  `Y8b   d8P'  `Y8b  `888   .8P'  d8P'    `Y8
                    Y88bo.           888      888      888 888           888  d8'    Y88bo.
                    `"Y8888o.       888      888      888 888           88888[       `"Y8888o.
                        `"Y88b      888      888      888 888           888`88b.         `"Y88b
                    oo     .d8P      888      `88b    d88' `88b    ooo   888  `88b.  oo     .d8P
                    8""88888P'      o888o      `Y8bood8P'   `Y8bood8P'  o888o  o888o 8""88888P'

*/

#define TRASH_MAX_PER_PROJECT   (50)

stock SessionTextDrawData_LoadAll(session)
{

    new uniqueId = Session_GetId(session);
    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT indexDraw, id FROM textdraws WHERE project_id = %i ORDER BY `indexDraw` ASC", uniqueId);

    if (cache)
    {
        if (DB_GetRowCount(cache))
        {
            new index, drawId;
            do
            {
                index = DB_GetFieldIntByName(cache, "indexDraw");
                drawId = DB_GetFieldIntByName(cache, "id");

                // indexDraw is the layer inside the project; anything out of range is skipped
                if (0 <= index < TDS_MAX_ELEMENTS)
                    SessionTextDrawData_Load(Session_DrawBase(session) + index, drawId);
            }
            while (DB_SelectNextRow(cache));
        }

        DB_FreeResultSet(cache);
    }
}

stock SessionTextDrawData_Load(index, id)
{

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT \
                                                            position, \
                                                            size, \
                                                            letter_size, \
                                                            `text`, \
                                                            font, \
                                                            align, \
                                                            proportion, \
                                                            outline, \
                                                            shadow, \
                                                            color, \
                                                            colorBackground, \
                                                            colorBox, \
                                                            selectable, \
                                                            mode, \
                                                            box, \
                                                            model, \
                                                            model_rotation, \
                                                            model_colors, \
                                                            itemType, \
                                                            variable, \
                                                            invert \
                                                        FROM textdraws  \
                                                        WHERE id = %i",

                                           id
                                                          );

    if (cache)
    {
        if (DB_GetRowCount(cache))
        {
            new buffGeneral[84 + 1];

            // Ints
            e_SessionDraw[index][E_SESSIONDRAW_UNIQUE_ID] = id;
            e_SessionDraw[index][E_SESSIONDRAW_FONT] = E_TYPEFONT:DB_GetFieldIntByName(cache, "font");
            e_SessionDraw[index][E_SESSIONDRAW_ALIGN] = E_TYPEALIGNMENT:DB_GetFieldIntByName(cache, "align");
            e_SessionDraw[index][E_SESSIONDRAW_PROPORTION] = bool:DB_GetFieldIntByName(cache, "proportion");
            e_SessionDraw[index][E_SESSIONDRAW_OUTLINE] = DB_GetFieldIntByName(cache, "outline");
            e_SessionDraw[index][E_SESSIONDRAW_SHADOW] = DB_GetFieldIntByName(cache, "shadow");
            e_SessionDraw[index][E_SESSIONDRAW_COLOR] = DB_GetFieldIntByName(cache, "color");
            e_SessionDraw[index][E_SESSIONDRAW_COLOR_BACKGROUND] = DB_GetFieldIntByName(cache, "colorBackground");
            e_SessionDraw[index][E_SESSIONDRAW_COLOR_BOX] = DB_GetFieldIntByName(cache, "colorBox");
            e_SessionDraw[index][E_SESSIONDRAW_SELECTABLE] = bool:DB_GetFieldIntByName(cache, "selectable");
            e_SessionDraw[index][E_SESSIONDRAW_MODE] = E_TYPEMODE:DB_GetFieldIntByName(cache, "mode");
            // e_SessionDraw[index][E_SESSIONDRAW_TYPE] = _:DB_GetFieldIntByName(cache, "itemType");
            e_SessionDraw[index][E_SESSIONDRAW_MODEL] = DB_GetFieldIntByName(cache, "model");
            e_SessionDraw[index][E_SESSIONDRAW_BOX] = bool:DB_GetFieldIntByName(cache, "box");
            e_SessionDraw[index][E_SESSIONDRAW_INVERT] = bool:DB_GetFieldIntByName(cache, "invert");

            // Strings
            DB_GetFieldStringByName(cache, "text", e_SessionDraw[index][E_SESSIONDRAW_TEXT], TDS_TEXT_SIZE);
            DB_GetFieldStringByName(cache, "variable", e_SessionDraw[index][E_SESSIONDRAW_VARIABLE], 30 + 1);

            // Floats
            new Float:values[4], ints[2];

            DB_GetFieldStringByName(cache, "position", buffGeneral);
            Util_ScanFloatList(buffGeneral, values, 2);
            e_SessionDraw[index][E_SESSIONDRAW_POSITION][0] = values[0];
            e_SessionDraw[index][E_SESSIONDRAW_POSITION][1] = values[1];

            DB_GetFieldStringByName(cache, "size", buffGeneral);
            Util_ScanFloatList(buffGeneral, values, 2);
            e_SessionDraw[index][E_SESSIONDRAW_SIZE][0] = values[0];
            e_SessionDraw[index][E_SESSIONDRAW_SIZE][1] = values[1];

            DB_GetFieldStringByName(cache, "letter_size", buffGeneral);
            Util_ScanFloatList(buffGeneral, values, 2);
            e_SessionDraw[index][E_SESSIONDRAW_LETTER_SIZE][0] = values[0];
            e_SessionDraw[index][E_SESSIONDRAW_LETTER_SIZE][1] = values[1];

            DB_GetFieldStringByName(cache, "model_rotation", buffGeneral);
            Util_ScanFloatList(buffGeneral, values, 4);
            for (new v = 0; v < 4; v++)
                e_SessionDraw[index][E_SESSIONDRAW_MODEL_ROTATION][v] = values[v];

            DB_GetFieldStringByName(cache, "model_colors", buffGeneral);
            Util_ScanIntList(buffGeneral, ints, 2);
            e_SessionDraw[index][E_SESSIONDRAW_MODEL_COLORS][0] = ints[0];
            e_SessionDraw[index][E_SESSIONDRAW_MODEL_COLORS][1] = ints[1];

            // Sets
            e_SessionDraw[index][E_SESSIONDRAW_VALID] = true;
            SessionTextDraw_Create(index);
        }

        DB_FreeResultSet(cache);
    }
}

stock SessionTextDrawData_Destroy(index, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;

    if(execute_query)
    {
        Undo_Touch(Session_OfDraw(index));

        DB_FreeResultSet(
            DB_ExecuteQuery(
                IDConnection,
                "INSERT INTO trash ("#UNDO_TRASH_COLUMNS") \
                 SELECT "#UNDO_TRASH_COLUMNS" \
                 FROM textdraws \
                 WHERE id = %i",

                    SessionTextDrawData_GetUniqueId(index)
            )
        );

        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "DELETE FROM textdraws WHERE id = %i", SessionTextDrawData_GetUniqueId(index))
        );

        // Port: keep the newest TRASH_MAX_PER_PROJECT deleted textdraws of a project
        new projectId = Session_GetId(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "DELETE FROM trash WHERE project_id = %i AND id NOT IN (SELECT id FROM trash WHERE project_id = %i ORDER BY id DESC LIMIT %i)", projectId, projectId, TRASH_MAX_PER_PROJECT)
        );
    }

    SessionTextDraw_Destroy(index);
}

stock SessionTextDrawData_Create(session, E_TYPEITEM:type)
{

    new index = SessionTextDraw_GetFree(session);
    if (index == ITER_NONE)
        return -1;

    // Room for the new element's player textdraws (a shape needs up to MAX_CIRCLE_POINTS)
    if (Session_GetPieces(session) + (type >= E_TYPEITEM_CIRCLE && type != E_TYPEITEM_ROUNDED ? 3 : (type == E_TYPEITEM_ROUNDED ? ROUNDED_MAX_PIECES : 1)) > TDS_MAX_PIECES)
        return -1;

    new project_id = Session_GetId(session);

    switch (type)
    {
        case E_TYPEITEM_TEXT:
        {

            SessionTextDrawData_Insert(
                .project_id = project_id,
                .index = index,
                .text = "DEFAULT",
                .position = Float:{270.0, 170.0},
                .size = Float:{640.0, 640.0},
                .letterSize = Float:{0.3, 1.5},
                .font = E_TYPEFONT_1,
                .align = E_TYPEALIGNMENT_LEFT,
                .proportion = true,
                .outline = 0,
                .shadow = 0,
                .color = RGB_RGBAToHex(255, 255, 255, 255),
                .colorBackground = RGB_RGBAToHex(0, 0, 0, 150),
                .colorBox = RGB_RGBAToHex(0, 0, 0, 150),
                .selectable = false,
                .mode = E_TYPEMODE_GLOBAL,
                .box = false,
                .model = 0,
                .modelRotation = Float:{0.0, 0.0, 0.0, 1.0},
                .modelColors = {0, 0}
            );
        }

        case E_TYPEITEM_SPRITE:
        {
            SessionTextDrawData_Insert(
                .project_id = project_id,
                .index = index,
                .text = "LD_SPAC:white",
                .position = Float:{250.0, 150.0},
                .size = Float:{90.0, 90.0},
                .letterSize = Float:{0.0, 0.0},
                .font = E_TYPEFONT_SPRITE,
                .align = E_TYPEALIGNMENT_LEFT,
                .proportion = true,
                .outline = 0,
                .shadow = 0,
                .color = RGB_RGBAToHex(255, 255, 255, 255),
                .colorBackground = RGB_RGBAToHex(0, 0, 0, 0),
                .colorBox = RGB_RGBAToHex(0, 0, 0, 0),
                .selectable = false,
                .mode = E_TYPEMODE_GLOBAL,
                .box = false,
                .model = 0,
                .modelRotation = Float:{0.0, 0.0, 0.0, 1.0},
                .modelColors = {0, 0}
            );
        }

        case E_TYPEITEM_MODEL:
        {
            SessionTextDrawData_Insert(
                .project_id = project_id,
                .index = index,
                .text = "_",
                .position = Float:{250.0, 150.0},
                .size = Float:{90.0, 90.0},
                .letterSize = Float:{0.0, 0.0},
                .font = E_TYPEFONT_MODEL,
                .align = E_TYPEALIGNMENT_LEFT,
                .proportion = true,
                .outline = 0,
                .shadow = 0,
                .color = RGB_RGBAToHex(255, 255, 255, 255),
                .colorBackground = RGB_RGBAToHex(0, 0, 0, 85),
                .colorBox = RGB_RGBAToHex(0, 0, 0, 0),
                .selectable = false,
                .mode = E_TYPEMODE_GLOBAL,
                .box = false,
                .model = 0,
                .modelRotation = Float:{0.0, 0.0, 0.0, 1.0},
                .modelColors = {0, 0}
            );
        }

        case E_TYPEITEM_CIRCLE:
        {
            SessionTextDrawData_Insert(
                .project_id = project_id,
                .index = index,
                .text = "Circle Progress",
                .position = Float:{320.0, 240.0},
                .size = Float:{10.0, 0.3},
                .letterSize = Float:{15.0, 100.0},
                .font = E_TYPEFONT_CIRCLE,
                .align = E_TYPEALIGNMENT_LEFT,
                .proportion = true,
                .outline = 0,
                .shadow = 0,
                .color = RGB_RGBAToHex(255, 255, 255, 255),
                .colorBackground = RGB_RGBAToHex(0, 0, 0, 255),
                .colorBox = RGB_RGBAToHex(0, 0, 0, 0),
                .selectable = false,
                .mode = E_TYPEMODE_PLAYER,
                .box = false,
                .model = 50,
                .modelRotation = Float:{0.0, 0.0, 0.0, 1.0},
                .modelColors = {0, 0}
            );
        }
        case E_TYPEITEM_HEXAGON:
        {
            SessionTextDrawData_Insert(
                .project_id = project_id,
                .index = index,
                .text = "Hexagon Progress",
                .position = Float:{320.0, 240.0},
                .size = Float:{10.0, 0.3},
                .letterSize = Float:{15.0, 100.0},
                .font = E_TYPEFONT_HEXAGON,
                .align = E_TYPEALIGNMENT_LEFT,
                .proportion = true,
                .outline = 0,
                .shadow = 0,
                .color = RGB_RGBAToHex(255, 255, 255, 255),
                .colorBackground = RGB_RGBAToHex(0, 0, 0, 255),
                .colorBox = RGB_RGBAToHex(0, 0, 0, 0),
                .selectable = false,
                .mode = E_TYPEMODE_PLAYER,
                .box = false,
                .model = 50,
                .modelRotation = Float:{0.0, 0.0, 0.0, 1.0},
                .modelColors = {0, 0}
            );
        }
        case E_TYPEITEM_DIAMOND:
        {
            SessionTextDrawData_Insert(
                .project_id = project_id,
                .index = index,
                .text = "Diamond Progress",
                .position = Float:{320.0, 240.0},
                .size = Float:{10.0, 0.3},
                .letterSize = Float:{15.0, 100.0},
                .font = E_TYPEFONT_DIAMOND,
                .align = E_TYPEALIGNMENT_LEFT,
                .proportion = true,
                .outline = 0,
                .shadow = 0,
                .color = RGB_RGBAToHex(255, 255, 255, 255),
                .colorBackground = RGB_RGBAToHex(0, 0, 0, 255),
                .colorBox = RGB_RGBAToHex(0, 0, 0, 0),
                .selectable = false,
                .mode = E_TYPEMODE_PLAYER,
                .box = false,
                .model = 50,
                .modelRotation = Float:{0.0, 0.0, 0.0, 1.0},
                .modelColors = {0, 0}
            );
        }
        case E_TYPEITEM_SQUARE:
        {
            SessionTextDrawData_Insert(
                .project_id = project_id,
                .index = index,
                .text = "Square Progress",
                .position = Float:{320.0, 240.0},
                .size = Float:{10.0, 0.3},
                .letterSize = Float:{15.0, 100.0},
                .font = E_TYPEFONT_SQUARE,
                .align = E_TYPEALIGNMENT_LEFT,
                .proportion = true,
                .outline = 0,
                .shadow = 0,
                .color = RGB_RGBAToHex(255, 255, 255, 255),
                .colorBackground = RGB_RGBAToHex(0, 0, 0, 255),
                .colorBox = RGB_RGBAToHex(0, 0, 0, 0),
                .selectable = false,
                .mode = E_TYPEMODE_PLAYER,
                .box = false,
                .model = 50,
                .modelRotation = Float:{0.0, 0.0, 0.0, 1.0},
                .modelColors = {0, 0}
            );
        }
        case E_TYPEITEM_TRIANGLE:
        {
            SessionTextDrawData_Insert(
                .project_id = project_id,
                .index = index,
                .text = "Triangle Progress",
                .position = Float:{320.0, 240.0},
                .size = Float:{10.0, 0.3},
                .letterSize = Float:{15.0, 100.0},
                .font = E_TYPEFONT_TRIANGLE,
                .align = E_TYPEALIGNMENT_LEFT,
                .proportion = true,
                .outline = 0,
                .shadow = 0,
                .color = RGB_RGBAToHex(255, 255, 255, 255),
                .colorBackground = RGB_RGBAToHex(0, 0, 0, 255),
                .colorBox = RGB_RGBAToHex(0, 0, 0, 0),
                .selectable = false,
                .mode = E_TYPEMODE_PLAYER,
                .box = false,
                .model = 50,
                .modelRotation = Float:{0.0, 0.0, 0.0, 1.0},
                .modelColors = {0, 0}
            );
            e_SessionDraw[index][E_SESSIONDRAW_INVERT] = false;
        }
        case E_TYPEITEM_PARENS:
        {
            SessionTextDrawData_Insert(
                .project_id = project_id,
                .index = index,
                .text = "Parenthesis Progress",
                .position = Float:{320.0, 240.0},
                .size = Float:{10.0, 0.3},
                .letterSize = Float:{15.0, 100.0},
                .font = E_TYPEFONT_PARENS,
                .align = E_TYPEALIGNMENT_LEFT,
                .proportion = true,
                .outline = 0,
                .shadow = 0,
                .color = RGB_RGBAToHex(255, 255, 255, 255),
                .colorBackground = RGB_RGBAToHex(0, 0, 0, 255),
                .colorBox = RGB_RGBAToHex(0, 0, 0, 0),
                .selectable = false,
                .mode = E_TYPEMODE_PLAYER,
                .box = false,
                .model = 50,
                .modelRotation = Float:{0.0, 0.0, 0.0, 1.0},
                .modelColors = {0, 0}
            );
            e_SessionDraw[index][E_SESSIONDRAW_INVERT] = false;
        }
        case E_TYPEITEM_ARC:
        {
            SessionTextDrawData_Insert(
                .project_id = project_id,
                .index = index,
                .text = "Arc Progress",
                .position = Float:{320.0, 240.0},
                .size = Float:{10.0, 0.3},
                .letterSize = Float:{15.0, 100.0},
                .font = E_TYPEFONT_ARC,
                .align = E_TYPEALIGNMENT_LEFT,
                .proportion = true,
                .outline = 0,
                .shadow = 0,
                .color = RGB_RGBAToHex(255, 255, 255, 255),
                .colorBackground = RGB_RGBAToHex(0, 0, 0, 255),
                .colorBox = RGB_RGBAToHex(0, 0, 0, 0),
                .selectable = false,
                .mode = E_TYPEMODE_PLAYER,
                .box = false,
                .model = 50,
                .modelRotation = Float:{0.0, 0.0, 0.0, 1.0},
                .modelColors = {0, 0}
            );
            e_SessionDraw[index][E_SESSIONDRAW_INVERT] = false;
        }
        case E_TYPEITEM_ROUNDED:
        {
            // size = largura/altura, letterSize[0] = border radius
            SessionTextDrawData_Insert(
                .project_id = project_id,
                .index = index,
                .text = "Rounded Box",
                .position = Float:{250.0, 150.0},
                .size = Float:{150.0, 100.0},
                .letterSize = Float:{10.0, 0.0},
                .font = E_TYPEFONT_ROUNDED,
                .align = E_TYPEALIGNMENT_LEFT,
                .proportion = true,
                .outline = 0,
                .shadow = 0,
                .color = RGB_RGBAToHex(25, 25, 25, 255),
                .colorBackground = RGB_RGBAToHex(0, 0, 0, 0),
                .colorBox = RGB_RGBAToHex(0, 0, 0, 0),
                .selectable = false,
                .mode = E_TYPEMODE_PLAYER,
                .box = false,
                .model = 0,
                .modelRotation = Float:{0.0, 0.0, 0.0, 1.0},
                .modelColors = {0, 0}
            );
        }
    }
    return index;
}

stock SessionTextDrawData_Copy(index)
{

    new session = Session_OfDraw(index);
    new indexIter = SessionTextDraw_GetFree(session);
    if (indexIter == ITER_NONE)
        return -1;

    if (Session_GetPieces(session) + e_SessionDraw[index][E_SESSIONDRAW_PIECES] > TDS_MAX_PIECES)
        return -1;

    Undo_Touch(session);

    new uniqueId = SessionTextDrawData_GetUniqueId(index);

    // Copy Table
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "CREATE TEMPORARY TABLE t_copy AS SELECT * FROM textdraws WHERE id = %d;", uniqueId));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "UPDATE t_copy SET indexDraw = %i, id = NULL;", Session_LocalDraw(indexIter)));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "INSERT INTO textdraws SELECT * FROM t_copy;"));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "DROP TABLE t_copy;"));

    new lastInsert = SessionTextDrawData_GetGenId(Session_GetId(session));
    if (lastInsert > 0)
        SessionTextDrawData_Load(indexIter, lastInsert);

    return indexIter;
}

stock SessionTextDrawData_Insert(project_id, index, const text[], const Float:position[2], const Float:size[2], const Float:letterSize[2], E_TYPEFONT:font, E_TYPEALIGNMENT:align, bool:proportion, outline, shadow, color, colorBackground, colorBox, bool:selectable, E_TYPEMODE:mode, bool:box, model, const Float:modelRotation[4], const modelColors[2])
{

    Undo_Touch(Session_OfDraw(index));

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "INSERT INTO textdraws (project_id, position, size, letter_size, `text`, font, align, proportion, outline, shadow, color, colorBackground, colorBox, selectable, mode, indexDraw, model, model_colors, model_rotation, box) VALUES (%i, '%f, %f', '%f, %f', '%f, %f', '%q', %i, %i, %i, %i, %i, %i, %i, %i, %i, %i, %i, %i, '%i,%i', '%f,%f,%f,%f', %i)",
                                           project_id,
                                           position[0], position[1],
                                           size[0], size[1],
                                           letterSize[0], letterSize[1],
                                           text,
                                           _:font,
                                           _:align,
                                           proportion,
                                           outline,
                                           shadow,
                                           color,
                                           colorBackground,
                                           colorBox,
                                           selectable,
                                           _:mode,
                                           Session_LocalDraw(index),
                                           model,
                                           modelColors[0], modelColors[1],
                                           modelRotation[0], modelRotation[1], modelRotation[2], modelRotation[3],
                                           box
                                                          );

    if (cache)
        DB_FreeResultSet(cache);

    new lastInsert = SessionTextDrawData_GetGenId(project_id);
    if (lastInsert > 0)
        SessionTextDrawData_Load(index, lastInsert);
}

stock SessionTextDrawData_GetGenId(uniqueId)
{

    new DBResult:cache = DB_ExecuteQuery(IDConnection, "SELECT  \
                                                            id \
                                                        FROM textdraws \
                                                        WHERE project_id = %i \
                                                        ORDER BY id DESC \
                                                        LIMIT 1",

                                           uniqueId
                                                          );

    if (cache)
    {
        new id = -1;

        if (DB_GetRowCount(cache))
            id = DB_GetFieldIntByName(cache, "id");

        DB_FreeResultSet(cache);
        return id;
    }

    return -1;
}

stock bool:SessionTextDrawData_Has(index)
return 0 <= index < MAX_TEXTDRAWS_STUDIO && e_SessionDraw[index][E_SESSIONDRAW_VALID];

stock SessionTextDrawData_GetUniqueId(index)
{
    if (!SessionTextDrawData_Has(index)) return 0;
    return e_SessionDraw[index][E_SESSIONDRAW_UNIQUE_ID];
}

stock SessionTextDrawData_GetString(index, dest[], maxlength = sizeof dest)
{
    if (!SessionTextDrawData_Has(index)) return;
    strcat(dest, e_SessionDraw[index][E_SESSIONDRAW_TEXT], maxlength);
}

stock SessionTextDrawData_GetPosition(index, &Float:x, &Float:y)
{
    if (!SessionTextDrawData_Has(index)) return;

    x = e_SessionDraw[index][E_SESSIONDRAW_POSITION][0];
    y = e_SessionDraw[index][E_SESSIONDRAW_POSITION][1];
}

stock SessionTextDrawData_GetSize(index, &Float:x, &Float:y)
{
    if (!SessionTextDrawData_Has(index)) return;

    x = e_SessionDraw[index][E_SESSIONDRAW_SIZE][0];
    y = e_SessionDraw[index][E_SESSIONDRAW_SIZE][1];
}

stock SessionTextDrawData_GetLettSize(index, &Float:x, &Float:y)
{
    if (!SessionTextDrawData_Has(index)) return;

    x = e_SessionDraw[index][E_SESSIONDRAW_LETTER_SIZE][0];
    y = e_SessionDraw[index][E_SESSIONDRAW_LETTER_SIZE][1];
}

stock SessionTextDrawData_GetModelRot(index, &Float:x, &Float:y, &Float:z, &Float:zoom)
{
    if (!SessionTextDrawData_Has(index)) return;

    x = e_SessionDraw[index][E_SESSIONDRAW_MODEL_ROTATION][0];
    y = e_SessionDraw[index][E_SESSIONDRAW_MODEL_ROTATION][1];
    z = e_SessionDraw[index][E_SESSIONDRAW_MODEL_ROTATION][2];
    zoom = e_SessionDraw[index][E_SESSIONDRAW_MODEL_ROTATION][3];
}

stock SessionTextDrawData_GetModelCol(index, &color1, &color2)
{
    if (!SessionTextDrawData_Has(index)) return;

    color1 = e_SessionDraw[index][E_SESSIONDRAW_MODEL_COLORS][0];
    color2 = e_SessionDraw[index][E_SESSIONDRAW_MODEL_COLORS][1];
}

stock E_TYPEALIGNMENT:SessionTextDrawData_GetAlign(index)
{
    if (!SessionTextDrawData_Has(index)) return E_TYPEALIGNMENT:0;
    return e_SessionDraw[index][E_SESSIONDRAW_ALIGN];
}

// stock E_TYPEITEM:SessionTextDrawData_GetType(index)
//     return e_SessionDraw[index][E_SESSIONDRAW_TYPE];

stock SessionTextDrawData_GetColor(index)
{
    if (!SessionTextDrawData_Has(index)) return 0;
    return e_SessionDraw[index][E_SESSIONDRAW_COLOR];
}

stock SessionTextDrawData_GetShadow(index)
{
    if (!SessionTextDrawData_Has(index)) return 0;
    return e_SessionDraw[index][E_SESSIONDRAW_SHADOW];
}

stock SessionTextDrawData_GetOutline(index)
{
    if (!SessionTextDrawData_Has(index)) return 0;
    return e_SessionDraw[index][E_SESSIONDRAW_OUTLINE];
}

stock SessionTextDrawData_GetColorBG(index)
{
    if (!SessionTextDrawData_Has(index)) return 0;
    return e_SessionDraw[index][E_SESSIONDRAW_COLOR_BACKGROUND];
}

stock SessionTextDrawData_GetColorBox(index)
{
    if (!SessionTextDrawData_Has(index)) return 0;
    return e_SessionDraw[index][E_SESSIONDRAW_COLOR_BOX];
}

stock E_TYPEFONT:SessionTextDrawData_GetFont(index)
{
    if (!SessionTextDrawData_Has(index)) return E_TYPEFONT:0;
    return e_SessionDraw[index][E_SESSIONDRAW_FONT];
}

stock bool:SessionTextDrawData_GetPropor(index)
{
    if (!SessionTextDrawData_Has(index)) return false;
    return e_SessionDraw[index][E_SESSIONDRAW_PROPORTION];
}

stock bool:SessionTextDrawData_GetBox(index)
{
    if (!SessionTextDrawData_Has(index)) return false;
    return e_SessionDraw[index][E_SESSIONDRAW_BOX];
}

stock SessionTextDrawData_GetModel(index)
{
    if (!SessionTextDrawData_Has(index)) return 0;
    return e_SessionDraw[index][E_SESSIONDRAW_MODEL];
}

stock E_TYPEMODE:SessionTextDrawData_GetMode(index)
{
    if (!SessionTextDrawData_Has(index)) return E_TYPEMODE:0;
    return e_SessionDraw[index][E_SESSIONDRAW_MODE];
}

stock bool:SessionTextDrawData_GetSelect(index)
{
    if (!SessionTextDrawData_Has(index)) return false;
    return e_SessionDraw[index][E_SESSIONDRAW_SELECTABLE];
}

stock bool:SessionTextDrawData_GetInvert(index)
{
    if (!SessionTextDrawData_Has(index)) return false;
    return e_SessionDraw[index][E_SESSIONDRAW_INVERT];
}

stock SessionTextDrawData_GetVariable(index, dest[], maxlength = sizeof dest)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (isnull(e_SessionDraw[index][E_SESSIONDRAW_VARIABLE]))
    {
        switch (SessionTextDrawData_GetMode(index))
        {
            case E_TYPEMODE_PLAYER: Session_GetPlayerVariable(Session_OfDraw(index), dest, maxlength);
            case E_TYPEMODE_GLOBAL: Session_GetGlobalVariable(Session_OfDraw(index), dest, maxlength);
        }
        return;
    }

    strcat(dest, e_SessionDraw[index][E_SESSIONDRAW_VARIABLE], maxlength);
}

//

stock SessionTextDrawData_SetUniqueId(index, uniqueId)
e_SessionDraw[index][E_SESSIONDRAW_UNIQUE_ID] = uniqueId;

stock SessionTextDrawData_SetModelCol(index, color1, color2, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (!SessionCircle_IsCircle(index))
    {
        e_SessionDraw[index][E_SESSIONDRAW_MODEL_COLORS][0] = color1;
        e_SessionDraw[index][E_SESSIONDRAW_MODEL_COLORS][1] = color2;

        if (execute_query)
        {
            Undo_Touch(Session_OfDraw(index));
            DB_FreeResultSet(
                DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET model_colors = '%i,%i' WHERE id = %i", color1, color2, SessionTextDrawData_GetUniqueId(index))
            );
        }

        SessionTextDrawData_Update(index);
    }
}

stock SessionTextDrawData_SetAlign(index, E_TYPEALIGNMENT:type, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (!SessionCircle_IsCircle(index))
    {
        e_SessionDraw[index][E_SESSIONDRAW_ALIGN] = type;

        if (execute_query)
        {
            Undo_Touch(Session_OfDraw(index));
            DB_FreeResultSet(
                DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET align = %i WHERE id = %i", _:type, SessionTextDrawData_GetUniqueId(index))
            );
        }

        SessionTextDrawData_Update(index);

        SessionTextDraw_UpdateButton(index);
    }
}

// stock SessionTextDrawData_SetType(index, E_TYPEITEM:type, bool:execute_query = true) {

//     e_SessionDraw[index][E_SESSIONDRAW_TYPE] = type;

//     if(execute_query) {
//         DB_FreeResultSet(
//             DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET itemType = %i WHERE id = %i", _:type, SessionTextDrawData_GetUniqueId(index))
//         );
//     }
// }

stock SessionTextDrawData_SetColor(index, color, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    e_SessionDraw[index][E_SESSIONDRAW_COLOR] = color;

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET color = %i WHERE id = %i", color, SessionTextDrawData_GetUniqueId(index))
        );
    }

    if (SessionCircle_IsCircle(index))
    {
        SessionCircle_Refresh(index);
    }
    else
    {
        SessionTextDrawData_Update(index);
    }
}

stock SessionTextDrawData_SetShadow(index, value, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (!SessionCircle_IsCircle(index))
    {
        e_SessionDraw[index][E_SESSIONDRAW_SHADOW] = value;

        if (execute_query)
        {
            Undo_Touch(Session_OfDraw(index));
            DB_FreeResultSet(
                DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET shadow = %i WHERE id = %i", value, SessionTextDrawData_GetUniqueId(index))
            );
        }

        SessionTextDrawData_Update(index);
    }
}

stock SessionTextDrawData_SetOutline(index, value, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (!SessionCircle_IsCircle(index))
    {
        e_SessionDraw[index][E_SESSIONDRAW_OUTLINE] = value;

        if (execute_query)
        {
            Undo_Touch(Session_OfDraw(index));
            DB_FreeResultSet(
                DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET outline = %i WHERE id = %i", value, SessionTextDrawData_GetUniqueId(index))
            );
        }

        SessionTextDrawData_Update(index);
    }
}

stock SessionTextDrawData_SetColorBG(index, color, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    e_SessionDraw[index][E_SESSIONDRAW_COLOR_BACKGROUND] = color;

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET colorBackground = %i WHERE id = %i", color, SessionTextDrawData_GetUniqueId(index))
        );
    }

    if (SessionCircle_IsCircle(index))
    {
        SessionCircle_Refresh(index);
    }
    else
    {
        SessionTextDrawData_Update(index);
    }
}

stock SessionTextDrawData_SetColorBox(index, color, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (!SessionCircle_IsCircle(index))
    {
        e_SessionDraw[index][E_SESSIONDRAW_COLOR_BOX] = color;

        if (execute_query)
        {
            Undo_Touch(Session_OfDraw(index));
            DB_FreeResultSet(
                DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET colorBox = %i WHERE id = %i", color, SessionTextDrawData_GetUniqueId(index))
            );
        }

        SessionTextDrawData_Update(index);
    }
}

stock SessionTextDrawData_SetFont(index, E_TYPEFONT:type, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (!SessionCircle_IsCircle(index))
    {
        e_SessionDraw[index][E_SESSIONDRAW_FONT] = type;

        if (execute_query)
        {
            Undo_Touch(Session_OfDraw(index));
            DB_FreeResultSet(
                DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET font = %i WHERE id = %i", _:type, SessionTextDrawData_GetUniqueId(index))
            );
        }

        SessionTextDrawData_Update(index);

        SessionTextDraw_UpdateButton(index);
    }
}

stock SessionTextDrawData_SetPropor(index, bool:status, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (!SessionCircle_IsCircle(index))
    {
        e_SessionDraw[index][E_SESSIONDRAW_PROPORTION] = status;

        if (execute_query)
        {
            Undo_Touch(Session_OfDraw(index));
            DB_FreeResultSet(
                DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET proportion = %i WHERE id = %i", status, SessionTextDrawData_GetUniqueId(index))
            );
        }

        SessionTextDrawData_Update(index);

        SessionTextDraw_UpdateButton(index);
    }
}

stock SessionTextDrawData_SetBox(index, bool:status, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (!SessionCircle_IsCircle(index))
    {
        e_SessionDraw[index][E_SESSIONDRAW_BOX] = status;

        if (execute_query)
        {
            Undo_Touch(Session_OfDraw(index));
            DB_FreeResultSet(
                DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET box = %i WHERE id = %i", status, SessionTextDrawData_GetUniqueId(index))
            );
        }

        SessionTextDrawData_Update(index);

        SessionTextDraw_UpdateButton(index);
    }
}

stock SessionTextDrawData_SetModel(index, model, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (SessionCircle_IsCircle(index)) return;

    e_SessionDraw[index][E_SESSIONDRAW_MODEL] = model;

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET model = %i WHERE id = %i", model, SessionTextDrawData_GetUniqueId(index))
        );
    }

    SessionTextDrawData_Update(index);
}

stock SessionTextDrawData_SetModelRot(index, Float:x, Float:y, Float:z, Float:zoom, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (SessionCircle_IsCircle(index)) return;

    e_SessionDraw[index][E_SESSIONDRAW_MODEL_ROTATION][0] = x;
    e_SessionDraw[index][E_SESSIONDRAW_MODEL_ROTATION][1] = y;
    e_SessionDraw[index][E_SESSIONDRAW_MODEL_ROTATION][2] = z;
    e_SessionDraw[index][E_SESSIONDRAW_MODEL_ROTATION][3] = zoom;

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET model_rotation = '%f,%f,%f,%f' WHERE id = %i", x, y, z, zoom, SessionTextDrawData_GetUniqueId(index))
        );
    }

    SessionTextDrawData_Update(index);
}

stock SessionTextDrawData_SetLettSize(index, Float:x, Float:y, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    e_SessionDraw[index][E_SESSIONDRAW_LETTER_SIZE][0] = x;
    e_SessionDraw[index][E_SESSIONDRAW_LETTER_SIZE][1] = y;

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET letter_size = '%f,%f' WHERE id = %i", x, y, SessionTextDrawData_GetUniqueId(index))
        );
    }

    if (SessionCircle_IsCircle(index))
    {
        SessionCircle_Refresh(index);
        return;
    }

    SessionTextDrawData_Update(index);
}

stock SessionTextDrawData_SetSize(index, Float:x, Float:y, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (SessionRounded_IsRounded(index))
    {
        if (x < ROUNDED_MIN_SIZE) x = ROUNDED_MIN_SIZE;
        if (y < ROUNDED_MIN_SIZE) y = ROUNDED_MIN_SIZE;
    }

    e_SessionDraw[index][E_SESSIONDRAW_SIZE][0] = x;
    e_SessionDraw[index][E_SESSIONDRAW_SIZE][1] = y;

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET size = '%f,%f' WHERE id = %i", x, y, SessionTextDrawData_GetUniqueId(index))
        );
    }

    if (SessionCircle_IsCircle(index))
    {
        SessionCircle_Refresh(index);
        return;
    }

    SessionTextDrawData_Update(index);
}

stock SessionTextDrawData_SetPosition(index, Float:x, Float:y, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    e_SessionDraw[index][E_SESSIONDRAW_POSITION][0] = x;
    e_SessionDraw[index][E_SESSIONDRAW_POSITION][1] = y;

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET position = '%f,%f' WHERE id = %i", x, y, SessionTextDrawData_GetUniqueId(index))
        );
    }

    if (SessionCircle_IsCircle(index))
    {
        SessionCircle_Refresh(index);
        return;
    }

    SessionTextDrawData_Update(index);
}

stock SessionTextDrawData_SetString(index, const string[], bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    e_SessionDraw[index][E_SESSIONDRAW_TEXT][0] = EOS;
    strcat(e_SessionDraw[index][E_SESSIONDRAW_TEXT], string, TDS_TEXT_SIZE);

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET text = '%q' WHERE id = %i", e_SessionDraw[index][E_SESSIONDRAW_TEXT], SessionTextDrawData_GetUniqueId(index))
        );
    }

    if (SessionCircle_IsCircle(index))
    {
        SessionCircle_Refresh(index);
        return;
    }

    SessionTextDrawData_Update(index);
}

stock SessionTextDrawData_SetMode(index, E_TYPEMODE:type, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (SessionCircle_IsCircle(index) && !SessionRounded_IsRounded(index)) return;

    e_SessionDraw[index][E_SESSIONDRAW_MODE] = type;

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET mode = %i WHERE id = %i", _:type, SessionTextDrawData_GetUniqueId(index))
        );
    }

    SessionTextDraw_UpdateButton(index);
}

stock SessionTextDrawData_SetSelect(index, bool:status, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (SessionCircle_IsCircle(index))
    {
        e_SessionDraw[index][E_SESSIONDRAW_SELECTABLE] = status;
        if (execute_query)
        {
            Undo_Touch(Session_OfDraw(index));
            DB_FreeResultSet(
                DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET selectable = %i WHERE id = %i", status, SessionTextDrawData_GetUniqueId(index))
            );
        }
        return;
    }

    e_SessionDraw[index][E_SESSIONDRAW_SELECTABLE] = status;

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET selectable = %i WHERE id = %i", status, SessionTextDrawData_GetUniqueId(index))
        );
    }

    SessionTextDrawData_Update(index);

    SessionTextDraw_UpdateButton(index);
}

stock SessionTextDrawData_SetVariable(index, const string[], bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (isnull(string))
        stringclear(e_SessionDraw[index][E_SESSIONDRAW_VARIABLE]);
    else
    {
        e_SessionDraw[index][E_SESSIONDRAW_VARIABLE][0] = EOS;
        strcat(e_SessionDraw[index][E_SESSIONDRAW_VARIABLE], string, 30 + 1);
    }

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        if (isnull(string))
            DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET variable = NULL WHERE id = %i", SessionTextDrawData_GetUniqueId(index)));
        else
            DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET variable = '%q' WHERE id = %i", e_SessionDraw[index][E_SESSIONDRAW_VARIABLE], SessionTextDrawData_GetUniqueId(index)));
    }
}

stock SessionTextDrawData_SetInvert(index, bool:status, bool:execute_query = true)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (e_SessionDraw[index][E_SESSIONDRAW_INVERT] == status)
        return;

    e_SessionDraw[index][E_SESSIONDRAW_INVERT] = status;

    if (execute_query)
    {
        Undo_Touch(Session_OfDraw(index));
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET invert = %i WHERE id = %i", status, SessionTextDrawData_GetUniqueId(index))
        );
    }

    SessionCircle_Refresh(index);
}

// Port: shows the element to every member (player textdraws, render.inc).
stock SessionTextDrawData_Show(index)
{
    e_SessionDraw[index][E_SESSIONDRAW_SHOW] = true;
    SessionTextDrawData_UpdatePieces(index);
    Render_Element(index);
}

static stock SessionTextDrawData_Update(index)
{
    if (!e_SessionDraw[index][E_SESSIONDRAW_SHOW]) return;
    Render_Element(index);
}

// What the element is charged against the session's player textdraw budget.
stock SessionTextDrawData_UpdatePieces(index)
{
    new session = Session_OfDraw(index);
    new pieces = Render_CountPieces(index);
    e_Session[session][E_SESSION_PIECES] += pieces - e_SessionDraw[index][E_SESSIONDRAW_PIECES];
    e_SessionDraw[index][E_SESSIONDRAW_PIECES] = pieces;
}

stock SessionTextDrawData_ReorganizeIndexs(session)
{

    if (SessionTextDraw_IsEmpty(session))
        return;

    Undo_Touch(session);

    new project_id = Session_GetId(session);
    new DBResult:cache = DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET indexDraw = ( \
                                                            SELECT  \
                                                                (newIndex - 1) \
                                                            FROM ( \
                                                                SELECT  \
                                                                    id,  \
                                                                    row_number() OVER (ORDER BY indexDraw) AS newIndex  \
                                                                FROM textdraws \
                                                                WHERE project_id = %i \
                                                            ) AS mapping \
                                                            WHERE mapping.id = textdraws.id \
                                                        ) \
                                                        WHERE project_id = %i",

                                           project_id,
                                           project_id
                                                          );

    if (cache)
    {
        DB_FreeResultSet(cache);
        Session_ReloadAll(session);
    }
}

// index and newIndex are both in the same session (newIndex may be a free slot).
stock SessionTextDrawData_SetIndex(index, newIndex)
{
    if (!SessionTextDrawData_Has(index)) return;


    if (index == newIndex || Session_OfDraw(index) != Session_OfDraw(newIndex))
        return;

    new session = Session_OfDraw(index);
    Undo_Touch(session);

    if (SessionTextDrawData_Has(newIndex))
    {
        DB_FreeResultSet(
            DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET indexDraw = %i WHERE id = %i", Session_LocalDraw(index), SessionTextDrawData_GetUniqueId(newIndex))
        );
    }

    DB_FreeResultSet(
        DB_ExecuteQuery(IDConnection, "UPDATE textdraws SET indexDraw = %i WHERE id = %i", Session_LocalDraw(newIndex), SessionTextDrawData_GetUniqueId(index))
    );

    Session_ReloadAll(session);
}
