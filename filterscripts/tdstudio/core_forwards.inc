/*
    Textdraw Studio port: prototypes of the functions that return a tag
    (bool:, Float:, enum tags). Upstream compiled with warning 208 ("used
    before definition, forcing reparse") disabled; declaring them up front
    lets the port compile with warnings as errors.
*/

forward bool:TaskBarEventMoviment_Changed(playerid);
forward bool:TaskBarEventMoviment_GetTips(playerid);
forward bool:TaskBarEventMoviment_HasDelay(playerid);
forward bool:TaskBarEventProjectCopy_Exists(const name[]);
forward bool:TaskBarMessage_HasInfo(playerid);
forward bool:Util_IsSpace(c);
forward E_TYPETASKBUTTON:TaskBarEventColors_GetButton(playerid);
forward Float:SessionCircle_ClampPoly(index);
forward Float:TaskBarEventMoviment_GetSpeed(playerid);
forward PlayerText:Render_Create(playerid, slot, local, Float:x, Float:y, const text[], colour);
forward bool:Click_Handle(playerid, PlayerText:playertextid);
forward bool:Connection_Open(const file[] = TDS_DATABASE_FILE);
forward bool:Dialog_Created(playerid);
forward bool:Dialog_HandleResponse(playerid, dialogid, response, listitem, inputtext[]);
forward bool:SessionCircle_IsCircle(index);
forward bool:Session_Create(session, uniqueId);
forward bool:SessionGroup_Exists(projectId, const name[]);
forward bool:SessionGroup_HasDrawId(indexGroup, indexDraw);
forward bool:SessionGroup_IsValid(indexGroup);
forward bool:Session_Has(session);
forward bool:SessionPlayer_HasAny(playerid);
forward bool:SessionPlayer_Has(playerid, indexDraw);
forward bool:SessionRounded_GetPieceOf(index, piece, &Float:pieceX, &Float:pieceY, &Float:pieceW, &Float:pieceH, sprite[], maxlength = sizeof sprite);
forward bool:SessionRounded_GetPiece(piece, Float:x, Float:y, Float:width, Float:height, Float:radius, &Float:pieceX, &Float:pieceY, &Float:pieceW, &Float:pieceH, sprite[], maxlength = sizeof sprite);
forward bool:SessionRounded_IsRounded(index);
forward bool:SessionTextDrawData_GetBox(index);
forward bool:SessionTextDrawData_GetInvert(index);
forward bool:SessionTextDrawData_GetPropor(index);
forward bool:SessionTextDrawData_GetSelect(index);
forward bool:SessionTextDrawData_Has(index);
forward bool:SessionTextDraw_IsEmpty(session);
forward bool:SessionTrash_Restore(playerid, trashId);
forward bool:SpriteBrowser_Created(playerid);
forward bool:Studio_IsIn(playerid);
forward bool:Studio_IsLoggedIn(playerid);
forward bool:TaskBarButton_Enabled(playerid, E_TYPETASKBUTTON:type);
forward bool:TaskBarButton_IsDisplayed(playerid, E_TYPETASKBUTTON:type);
forward bool:TaskBarButton_IsValid(playerid, E_TYPETASKBUTTON:type);
forward bool:TaskBarEventProjectLoad_CanCreate(playerid);
forward bool:TaskBarEventProjectLoad_IsOwner(playerid, uniqueId);
forward bool:TaskBarEventProjectLoad_RenameProject(uniqueId, const name[]);
forward bool:TaskBar_GetCursor(playerid);
forward bool:TaskBarKey_Enabled(playerid);
forward bool:TaskBarTextDraw_Selected(playerid);
forward bool:TaskBar_UsesIcons(playerid);
forward bool:TdsEvent_OnPlayerClickPlayerTD(playerid, PlayerText:playertextid);
forward bool:TdsEvent_OnPlayerClickTextDraw(playerid, Text:clickedid);
forward bool:Undo_Has(session);
forward bool:Undo_Perform(playerid);
forward E_LANG:SessionCircle_GetNameKey(index);
forward E_TYPEALIGNMENT:SessionTextDrawData_GetAlign(index);
forward E_TYPEALIGNMENT:TaskBarTypeAlign_GetType(const string[]);
forward E_TYPEFONT:SessionTextDrawData_GetFont(index);
forward E_TYPEFONT:TaskBarTypeFont_GetType(const string[]);
forward E_TYPEKEY:TaskBarKey_GetType(playerid);
forward E_TYPEKEY:TaskBarTextDrawUpdate_GetKeyByButton(E_TYPETASKBUTTON:button);
forward E_TYPEKEY:TaskBarTypeKey_GetKey(E_TYPETASKBUTTON:button);
forward E_TYPEMODE:SessionTextDrawData_GetMode(index);
forward E_TYPETASKBUTTON:TaskBarTextDrawUpdate_GetButtonByKey(E_TYPEKEY:key);
forward E_TYPETASKBUTTON:TaskBarTypeKey_GetButton(E_TYPEKEY:key);
forward Float:SessionCircle_GetPolygons(index);
forward Float:SessionRounded_ClampRadius(Float:width, Float:height, Float:radius);
forward Float:SessionRounded_GetMaxRadius(Float:width, Float:height);
forward bool:TaskBar_LoadIcons();
forward bool:TdsSelfTest_Running();
