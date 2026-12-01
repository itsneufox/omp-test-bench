/*
    !        neufox's OMP Test Bench: Objects Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every global and player object natives against its open.mp docs page.

             Global objects are real. Player objects, attached objects and
             editing need a player open.mp knows, so they run on a real NPC
             (simulated players aren't in open.mp's pool: their calls are
             the documented "player not connected" failures). The NPC is
             kept for a short async part that waits for objects to finish
             moving, then destroyed.

             Where open.mp 1.6.7 differs from the docs, the check follows the
             server and says so in a "docs:" comment (see README.md).
*/
static const ObjPg_TestCommands[][] = {
    "objhelp", "objcreate", "objdestroy", "objlist", "objinfo", "objpos", "objrot", "objmove", "objstop",
    "objmoveinfo", "objmaterial", "objtext", "objslot", "objnocamcol", "objdefaultcamcol", "objattach",
    "objattachinfo", "objedit", "objselect", "objendedit", "objcleanup",
    "pobjcreate", "pobjdestroy", "pobjlist", "pobjinfo", "pobjpos", "pobjrot", "pobjmove", "pobjstop",
    "pobjmoveinfo", "pobjmaterial", "pobjtext", "pobjslot", "pobjnocamcol", "pobjattach", "pobjattachinfo",
    "pobjedit", "pobjsurfing",
    "attobj", "attobjremove", "attobjinfo", "attobjedit",
    "custommodel", "addcharmodel", "addsimplemodel", "findmodelcrc", "findtexturecrc", "redirectdownload"
};

// IDs that are never a valid object.
static const ObjPg_TestBadIDs[] = { -1, 0, INVALID_OBJECT_ID, MAX_OBJECTS, cellmin, cellmax };

static ObjPg_TestNpc = INVALID_PLAYER_ID;

static stock bool:ObjPg_TestNear(const Float:a, const Float:b)
{
    return floatabs(a - b) < 0.01;
}

#include <pp_hooks>
hook OnTestBench()
{
    for (new i; i < sizeof(ObjPg_TestCommands); i++)
    {
        Test_CheckCommand(ObjPg_TestCommands[i], ADMIN_LEVEL_NONE);
    }

    ObjPg_TestNpc = NPC_Create("ObjPgTest");
    Test_Check(NPC_IsValid(ObjPg_TestNpc) && NPC_Spawn(ObjPg_TestNpc), "objects: test NPC is created");

    ObjPg_TestGlobal();
    ObjPg_TestGlobalBadIDs();
    ObjPg_TestAttachGlobal();
    ObjPg_TestEditing();
    ObjPg_TestPlayerObjects();
    ObjPg_TestPlayerObjectBadIDs();
    ObjPg_TestAttached();
    ObjPg_TestModels();
    ObjPg_TestModule();
    ObjPg_TestCommandsGlobal();
    ObjPg_TestCommandsPlayer();
    ObjPg_TestPoolFull();
    ObjPg_TestFuzz();

    Test_BeginAsync();
    pawn_call_public("ObjPg_TestMoving", "");
    return 0;
}

// ==============================================================================================================================================================
// Global objects
// ==============================================================================================================================================================
static stock ObjPg_TestGlobal()
{
    new Float:x, Float:y, Float:z;

    // docs: the new object's ID, or INVALID_OBJECT_ID when the pool is full (ObjPg_TestPoolFull).
    new const objectid = CreateObject(1271, 10.0, 20.0, 30.0, 1.0, 2.0, 3.0, 150.0);
    Test_Check(objectid != INVALID_OBJECT_ID && IsValidObject(objectid), "objects: CreateObject makes a valid object");
    Test_Check(GetObjectModel(objectid) == 1271, "objects: GetObjectModel is the model it was created with");
    Test_Check(GetObjectDrawDistance(objectid) == 150.0, "objects: GetObjectDrawDistance is the draw distance it was created with");
    Test_Check(GetObjectPos(objectid, x, y, z) && x == 10.0 && y == 20.0 && z == 30.0, "objects: GetObjectPos is the creation position");
    Test_Check(GetObjectRot(objectid, x, y, z) && ObjPg_TestNear(x, 1.0) && ObjPg_TestNear(y, 2.0) && ObjPg_TestNear(z, 3.0), "objects: GetObjectRot is the creation rotation");

    // docs: SetObjectPos and SetObjectRot return true.
    Test_Check(SetObjectPos(objectid, -11.5, 21.25, 31.0), "objects: SetObjectPos returns true");
    Test_Check(GetObjectPos(objectid, x, y, z) && x == -11.5 && y == 21.25 && z == 31.0, "objects: SetObjectPos -> GetObjectPos");
    Test_Check(SetObjectRot(objectid, 45.0, 30.0, 120.0), "objects: SetObjectRot returns true");
    Test_Check(GetObjectRot(objectid, x, y, z) && ObjPg_TestNear(x, 45.0) && ObjPg_TestNear(y, 30.0) && ObjPg_TestNear(z, 120.0), "objects: SetObjectRot -> GetObjectRot");

    // docs: GetObjectType is 1 for a global object, 0 if the player or object doesn't exist.
    Test_Check(GetObjectType(ObjPg_TestNpc, objectid) == 1, "objects: GetObjectType is 1 for a global object");
    Test_Check(GetObjectType(ObjPg_TestNpc, INVALID_OBJECT_ID) == 0, "objects: GetObjectType is 0 for an invalid object");
    Test_Check(GetObjectType(INVALID_PLAYER_ID, objectid) == 0 && GetObjectType(0, objectid) == 0, "objects: GetObjectType is 0 for a player open.mp doesn't have");

    // Camera collision: off only after SetObjectNoCameraCol.
    Test_Check(!IsObjectNoCameraCol(objectid), "objects: a new object has camera collision");
    Test_Check(SetObjectNoCameraCollision(objectid), "objects: SetObjectNoCameraCollision returns true");
    Test_Check(IsObjectNoCameraCol(objectid), "objects: IsObjectNoCameraCol after SetObjectNoCameraCollision");
    Test_Check(SetObjectNoCameraCol(objectid) && IsObjectNoCameraCol(objectid), "objects: SetObjectNoCameraCol (old name) works too");

    // SetObjectsDefaultCameraCollision only affects objects created after it.
    Test_Check(ObjPg_SetDefaultCameraCol(true) && ObjPg_GetDefaultCameraCol(), "objects: SetObjectsDefaultCameraCollision(true) returns true");
    new const after_on = CreateObject(1271, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    Test_Check(IsObjectNoCameraCol(after_on), "objects: an object created after SetObjectsDefaultCameraCollision(true) has no camera collision");
    Test_Check(ObjPg_NativeSetDefaultCamCol(false), "objects: SetObjectsDefaultCameraCol(false) (old name) returns true");
    new const after_off = CreateObject(1271, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    Test_Check(!IsObjectNoCameraCol(after_off) && IsObjectNoCameraCol(after_on), "objects: the default only changes new objects");
    // The current name, called directly (the wrapper above calls it too).
    Test_Check(SetObjectsDefaultCameraCollision(false), "objects: SetObjectsDefaultCameraCollision(false) returns true");
    Test_Check(ObjPg_SetDefaultCameraCol(false) && !ObjPg_GetDefaultCameraCol(), "objects: default camera collision restored");
    DestroyObject(after_on);
    DestroyObject(after_off);

    // Materials. docs: IsObjectMaterialSlotUsed is 0 none, 1 material, 2 text; open.mp 1.6.7
    // returns 1 for a text slot too (a slot holds one or the other, and the getters
    // read either kind: GetObjectMaterial on a text slot gives the text as the txd).
    new modelid, txd[32], texture[32], colour;
    Test_Check(IsObjectMaterialSlotUsed(objectid, 0) == 0, "objects: a new object's material slot is unused");
    Test_Check(SetObjectMaterial(objectid, 0, 19341, "egg_texts", "easter_egg01", 0xFFFF0000), "objects: SetObjectMaterial returns true");
    Test_Check(IsObjectMaterialSlotUsed(objectid, 0) == 1, "objects: IsObjectMaterialSlotUsed is 1 after SetObjectMaterial");
    Test_Check(GetObjectMaterial(objectid, 0, modelid, txd, sizeof(txd), texture, sizeof(texture), colour), "objects: GetObjectMaterial returns true");
    Test_Check(modelid == 19341 && !strcmp(txd, "egg_texts") && !strcmp(texture, "easter_egg01") && colour == 0xFFFF0000, "objects: SetObjectMaterial -> GetObjectMaterial");
    Test_Check(SetObjectMaterial(objectid, MAX_OBJECT_MATERIAL_SLOTS - 1, 19341, "egg_texts", "easter_egg01") && IsObjectMaterialSlotUsed(objectid, MAX_OBJECT_MATERIAL_SLOTS - 1) == 1, "objects: the last material slot works");
    // docs: GetObjectMaterial(Text) fail for an invalid material index.
    Test_Check(!GetObjectMaterial(objectid, MAX_OBJECT_MATERIAL_SLOTS, modelid, txd, sizeof(txd), texture, sizeof(texture), colour), "objects: GetObjectMaterial fails for slot 16");
    Test_Check(!GetObjectMaterial(objectid, -1, modelid, txd, sizeof(txd), texture, sizeof(texture), colour), "objects: GetObjectMaterial fails for slot -1");
    // docs: SetObjectMaterial returns false when it fails; open.mp 1.6.7 returns true for
    // material index 16 or -1 and sets nothing.
    Test_Check(SetObjectMaterial(objectid, MAX_OBJECT_MATERIAL_SLOTS, 19341, "a", "b") && SetObjectMaterial(objectid, -1, 19341, "a", "b"), "objects: SetObjectMaterial returns true for a bad slot");
    Test_Check(IsObjectMaterialSlotUsed(objectid, MAX_OBJECT_MATERIAL_SLOTS) == 0 && IsObjectMaterialSlotUsed(objectid, -1) == 0, "objects: a bad slot is never used");

    new text[64], OBJECT_MATERIAL_SIZE:size, font[32], font_size, bool:bold, background, OBJECT_MATERIAL_TEXT_ALIGN:align;
    Test_Check(SetObjectMaterialText(objectid, "Hello", 1, OBJECT_MATERIAL_SIZE_512x256, "Courier", 30, false, 0xFF00FF00, 0xFF0000FF, OBJECT_MATERIAL_TEXT_ALIGN_CENTRE), "objects: SetObjectMaterialText returns true");
    Test_Check(IsObjectMaterialSlotUsed(objectid, 1) == 1, "objects: IsObjectMaterialSlotUsed is 1 (not 2) after SetObjectMaterialText");
    Test_Check(GetObjectMaterialText(objectid, 1, text, sizeof(text), size, font, sizeof(font), font_size, bold, colour, background, align), "objects: GetObjectMaterialText returns true");
    Test_Check(!strcmp(text, "Hello") && size == OBJECT_MATERIAL_SIZE_512x256 && !strcmp(font, "Courier") && font_size == 30 && !bold && colour == 0xFF00FF00 && background == 0xFF0000FF && align == OBJECT_MATERIAL_TEXT_ALIGN_CENTRE, "objects: SetObjectMaterialText -> GetObjectMaterialText");
    Test_Check(SetObjectMaterialText(objectid, "Score %d", 2, OBJECT_MATERIAL_SIZE_256x128, "Arial", 24, true, -1, 0, OBJECT_MATERIAL_TEXT_ALIGN_LEFT, 42), "objects: SetObjectMaterialText takes format arguments");
    GetObjectMaterialText(objectid, 2, text, sizeof(text), size, font, sizeof(font), font_size, bold, colour, background, align);
    Test_Check(!strcmp(text, "Score 42") && bold && align == OBJECT_MATERIAL_TEXT_ALIGN_LEFT, "objects: SetObjectMaterialText formats the text");
    Test_Check(!GetObjectMaterialText(objectid, MAX_OBJECT_MATERIAL_SLOTS, text, sizeof(text), size, font, sizeof(font), font_size, bold, colour, background, align), "objects: GetObjectMaterialText fails for slot 16");
    Test_Check(IsObjectMaterialSlotUsed(objectid, 3) == 0, "objects: other slots stay unused");

    // Moving. docs: MoveObject returns the time it takes in milliseconds.
    SetObjectPos(objectid, 0.0, 0.0, 10.0);
    Test_Check(!IsObjectMoving(objectid), "objects: a new object isn't moving");
    Test_Check(_:MoveObject(objectid, 10.0, 0.0, 10.0, 5.0, 7.0, 8.0, 9.0) == 2000, "objects: MoveObject 10 m at 5 m/s takes 2000 ms");
    Test_Check(IsObjectMoving(objectid), "objects: IsObjectMoving after MoveObject");
    Test_Check(GetObjectMoveSpeed(objectid) == 5.0, "objects: GetObjectMoveSpeed is the MoveObject speed");
    Test_Check(GetObjectMovingTargetPos(objectid, x, y, z) && x == 10.0 && y == 0.0 && z == 10.0, "objects: GetObjectMovingTargetPos is the MoveObject target");
    x = 0.0;
    Test_Check(GetObjectTarget(objectid, x, y, z) && x == 10.0, "objects: GetObjectTarget (old name) is the same");
    Test_Check(GetObjectMovingTargetRot(objectid, x, y, z) && x == 7.0 && y == 8.0 && z == 9.0, "objects: GetObjectMovingTargetRot is the MoveObject rotation");
    Test_Check(StopObject(objectid) && !IsObjectMoving(objectid), "objects: StopObject stops it");
    Test_Check(GetObjectPos(objectid, x, y, z) && x < 1.0, "objects: a stopped object stays about where it was");
    // Not in the docs: MoveObject takes any speed. Speed 0 gives -2147483648 ms and a
    // negative speed a negative time, and both leave the object "moving" (StopObject ends it).
    Test_Check(_:MoveObject(objectid, 1.0, 0.0, 10.0, 0.0) == cellmin && IsObjectMoving(objectid), "objects: MoveObject with speed 0 returns cellmin and keeps moving");
    Test_Check(StopObject(objectid) && !IsObjectMoving(objectid), "objects: StopObject ends a speed 0 move");
    Test_Check(_:MoveObject(objectid, 1.0, 0.0, 10.0, -1.0) == -1000 && IsObjectMoving(objectid), "objects: MoveObject 1 m at -1 m/s returns -1000 and keeps moving");
    StopObject(objectid);

    // docs: DestroyObject has no specific return value; open.mp 1.6.7 returns true, then false.
    Test_Check(DestroyObject(objectid) && !IsValidObject(objectid), "objects: DestroyObject destroys it");
    Test_Check(!DestroyObject(objectid), "objects: DestroyObject is false the second time");
    Test_Check(GetObjectModel(objectid) == -1, "objects: GetObjectModel is -1 after DestroyObject");
    return 1;
}

static stock ObjPg_TestGlobalBadIDs()
{
    new Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, a, b, c, txd[8], texture[8];
    new text[8], OBJECT_MATERIAL_SIZE:size, font[8], font_size, bool:bold, colour, background, OBJECT_MATERIAL_TEXT_ALIGN:align;
    new const parent = CreateObject(1271, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    for (new i; i < sizeof(ObjPg_TestBadIDs); i++)
    {
        new const id = ObjPg_TestBadIDs[i];
        Test_Check(!IsValidObject(id), "objects: IsValidObject is false for a bad ID");
        // docs: GetObjectModel is -1 if the object doesn't exist.
        Test_Check(GetObjectModel(id) == -1, "objects: GetObjectModel is -1 for a bad ID");
        // docs: GetObjectPos is false if the object doesn't exist.
        Test_Check(!GetObjectPos(id, x, y, z) && !GetObjectRot(id, x, y, z), "objects: GetObjectPos/GetObjectRot are false for a bad ID");
        // docs: SetObjectPos/SetObjectRot always return true, even if the object doesn't
        // exist; open.mp 1.6.7 returns false.
        Test_Check(!SetObjectPos(id, 1.0, 1.0, 1.0) && !SetObjectRot(id, 1.0, 1.0, 1.0), "objects: SetObjectPos/SetObjectRot are false for a bad ID");
        Test_Check(_:MoveObject(id, 1.0, 1.0, 1.0, 1.0) == 0, "objects: MoveObject returns 0 for a bad ID");
        Test_Check(!StopObject(id) && !IsObjectMoving(id), "objects: StopObject/IsObjectMoving are false for a bad ID");
        Test_Check(!DestroyObject(id), "objects: DestroyObject is false for a bad ID");
        Test_Check(GetObjectDrawDistance(id) == 0.0 && GetObjectMoveSpeed(id) == 0.0, "objects: draw distance and speed are 0.0 for a bad ID");
        // docs: these return false if the object doesn't exist.
        Test_Check(!GetObjectMovingTargetPos(id, x, y, z) && !GetObjectTarget(id, x, y, z) && !GetObjectMovingTargetRot(id, x, y, z), "objects: moving target getters are false for a bad ID");
        Test_Check(!GetObjectAttachedData(id, a, b, c) && !GetObjectAttachedOffset(id, x, y, z, rx, ry, rz), "objects: attached getters are false for a bad ID");
        Test_Check(!GetObjectSyncRotation(id), "objects: GetObjectSyncRotation is false for a bad ID");
        Test_Check(IsObjectMaterialSlotUsed(id, 0) == 0, "objects: IsObjectMaterialSlotUsed is 0 for a bad ID");
        Test_Check(!GetObjectMaterial(id, 0, a, txd, sizeof(txd), texture, sizeof(texture), b), "objects: GetObjectMaterial is false for a bad ID");
        Test_Check(!GetObjectMaterialText(id, 0, text, sizeof(text), size, font, sizeof(font), font_size, bold, colour, background, align), "objects: GetObjectMaterialText is false for a bad ID");
        Test_Check(!SetObjectMaterial(id, 0, 19341, "a", "b") && !SetObjectMaterialText(id, "x"), "objects: SetObjectMaterial(Text) are false for a bad ID");
        // docs: SetObjectNoCameraCol is 0 if the object doesn't exist.
        Test_Check(!SetObjectNoCameraCollision(id) && !SetObjectNoCameraCol(id) && !IsObjectNoCameraCol(id), "objects: camera collision natives are false for a bad ID");
        // docs: AttachObjectToObject is false if the first object doesn't exist.
        Test_Check(!AttachObjectToObject(id, parent, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0), "objects: AttachObjectToObject is false for a bad ID");
        Test_Check(!AttachObjectToVehicle(id, 1, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0) && !AttachObjectToPlayer(id, ObjPg_TestNpc, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0), "objects: AttachObjectToVehicle/Player are false for a bad ID");
        Test_Check(GetObjectType(ObjPg_TestNpc, id) == 0, "objects: GetObjectType is 0 for a bad ID");
    }
    DestroyObject(parent);
    return 1;
}

static stock ObjPg_TestAttachGlobal()
{
    new vehicleid, parent_object, parent_player, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz;
    new const parent = CreateObject(1271, 0.0, 0.0, 5.0, 0.0, 0.0, 0.0);
    new const child = CreateObject(1271, 0.0, 0.0, 5.0, 0.0, 0.0, 0.0);

    // Not attached: every parent is 65535.
    Test_Check(GetObjectAttachedData(child, vehicleid, parent_object, parent_player) && vehicleid == INVALID_VEHICLE_ID && parent_object == INVALID_OBJECT_ID && parent_player == INVALID_PLAYER_ID, "objects: a new object isn't attached");

    Test_Check(AttachObjectToObject(child, parent, 1.0, 2.0, 3.0, 10.0, 20.0, 30.0, false), "objects: AttachObjectToObject returns true");
    Test_Check(GetObjectAttachedData(child, vehicleid, parent_object, parent_player) && parent_object == parent && vehicleid == INVALID_VEHICLE_ID && parent_player == INVALID_PLAYER_ID, "objects: GetObjectAttachedData shows the parent object");
    Test_Check(GetObjectAttachedOffset(child, x, y, z, rx, ry, rz) && x == 1.0 && y == 2.0 && z == 3.0 && rx == 10.0 && ry == 20.0 && rz == 30.0, "objects: GetObjectAttachedOffset is the attach offset");
    Test_Check(!GetObjectSyncRotation(child), "objects: GetObjectSyncRotation is false after syncRotation = false");
    Test_Check(AttachObjectToObject(child, parent, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, true) && GetObjectSyncRotation(child), "objects: GetObjectSyncRotation is true after syncRotation = true");
    // docs: no check that the second object exists, so this "works" and attaches to nothing.
    Test_Check(AttachObjectToObject(child, INVALID_OBJECT_ID, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0), "objects: AttachObjectToObject doesn't check the parent");
    GetObjectAttachedData(child, vehicleid, parent_object, parent_player);
    Test_Check(parent_object == INVALID_OBJECT_ID, "objects: attaching to an invalid object leaves no parent");

    // docs: AttachObjectToPlayer always returns false; open.mp 1.6.7 returns true and attaches it.
    Test_Check(AttachObjectToPlayer(child, ObjPg_TestNpc, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0), "objects: AttachObjectToPlayer returns true");
    GetObjectAttachedData(child, vehicleid, parent_object, parent_player);
    Test_Check(parent_player == ObjPg_TestNpc && parent_object == INVALID_OBJECT_ID && vehicleid == INVALID_VEHICLE_ID, "objects: GetObjectAttachedData shows the parent player");

    // docs: AttachObjectToVehicle has no specific return value; open.mp 1.6.7 returns true.
    new const car = CreateVehicle(411, 0.0, 0.0, 3.0, 0.0, 1, 1, -1);
    Test_Check(IsValidVehicle(car) && AttachObjectToVehicle(child, car, 0.0, 0.0, 1.0, 0.0, 0.0, 90.0), "objects: AttachObjectToVehicle returns true");
    GetObjectAttachedData(child, vehicleid, parent_object, parent_player);
    Test_Check(vehicleid == car && parent_object == INVALID_OBJECT_ID && parent_player == INVALID_PLAYER_ID, "objects: GetObjectAttachedData shows the parent vehicle");
    GetObjectAttachedOffset(child, x, y, z, rx, ry, rz);
    Test_Check(z == 1.0 && rz == 90.0, "objects: GetObjectAttachedOffset follows the vehicle attach");
    DestroyVehicle(car);
    DestroyObject(child);
    DestroyObject(parent);
    return 1;
}

// EditObject, SelectObject and friends open the client's editor. Only the
// return values can be checked: they need a player open.mp knows.
static stock ObjPg_TestEditing()
{
    new const objectid = CreateObject(1271, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    // docs: BeginObjectEditing is true, even for an object that doesn't exist; false if the player isn't connected.
    Test_Check(BeginObjectEditing(ObjPg_TestNpc, objectid), "objects: BeginObjectEditing is true for a real player");
    Test_Check(EditObject(ObjPg_TestNpc, objectid), "objects: EditObject (old name) is true for a real player");
    Test_Check(!BeginObjectEditing(0, objectid) && !EditObject(INVALID_PLAYER_ID, objectid), "objects: BeginObjectEditing is false for a player that isn't connected");
    // docs: "Success is reported when a non-existent object is specified"; open.mp 1.6.7 returns false.
    Test_Check(!BeginObjectEditing(ObjPg_TestNpc, INVALID_OBJECT_ID), "objects: BeginObjectEditing is false for an invalid object");
    // docs: BeginObjectSelecting/EndObjectEditing have no specific return value;
    // open.mp 1.6.7 returns true for a real player and false otherwise.
    Test_Check(BeginObjectSelecting(ObjPg_TestNpc) && SelectObject(ObjPg_TestNpc), "objects: BeginObjectSelecting/SelectObject are true for a real player");
    Test_Check(!BeginObjectSelecting(0) && !SelectObject(INVALID_PLAYER_ID), "objects: BeginObjectSelecting is false for a player that isn't connected");
    Test_Check(EndObjectEditing(ObjPg_TestNpc) && CancelEdit(ObjPg_TestNpc), "objects: EndObjectEditing/CancelEdit are true for a real player");
    Test_Check(!EndObjectEditing(0) && !CancelEdit(INVALID_PLAYER_ID), "objects: EndObjectEditing is false for a player that isn't connected");
    DestroyObject(objectid);
    return 1;
}

// ==============================================================================================================================================================
// Player objects (on the NPC)
// ==============================================================================================================================================================
static stock ObjPg_TestPlayerObjects()
{
    new const npc = ObjPg_TestNpc;
    new Float:x, Float:y, Float:z;

    // docs: CreatePlayerObject returns INVALID_OBJECT_ID when it fails.
    Test_Check(CreatePlayerObject(0, 1271, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0) == INVALID_OBJECT_ID, "objects: CreatePlayerObject is INVALID_OBJECT_ID for a simulated player");
    Test_Check(CreatePlayerObject(INVALID_PLAYER_ID, 1271, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0) == INVALID_OBJECT_ID, "objects: CreatePlayerObject is INVALID_OBJECT_ID for INVALID_PLAYER_ID");

    new const objectid = CreatePlayerObject(npc, 1271, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 77.0);
    Test_Check(objectid != INVALID_OBJECT_ID && IsValidPlayerObject(npc, objectid), "objects: CreatePlayerObject makes a valid player object");
    Test_Check(GetObjectType(npc, objectid) == 2, "objects: GetObjectType is 2 for a player object");
    Test_Check(!IsValidObject(objectid), "objects: a player object isn't a global object");
    Test_Check(GetPlayerObjectModel(npc, objectid) == 1271 && GetPlayerObjectDrawDistance(npc, objectid) == 77.0, "objects: player object model and draw distance");
    Test_Check(GetPlayerObjectPos(npc, objectid, x, y, z) && x == 1.0 && y == 2.0 && z == 3.0, "objects: GetPlayerObjectPos is the creation position");
    Test_Check(GetPlayerObjectRot(npc, objectid, x, y, z) && ObjPg_TestNear(x, 4.0) && ObjPg_TestNear(y, 5.0) && ObjPg_TestNear(z, 6.0), "objects: GetPlayerObjectRot is the creation rotation");
    Test_Check(SetPlayerObjectPos(npc, objectid, 7.5, -8.5, 9.0) && GetPlayerObjectPos(npc, objectid, x, y, z) && x == 7.5 && y == -8.5 && z == 9.0, "objects: SetPlayerObjectPos -> GetPlayerObjectPos");
    Test_Check(SetPlayerObjectRot(npc, objectid, 10.0, 20.0, 30.0) && GetPlayerObjectRot(npc, objectid, x, y, z) && ObjPg_TestNear(x, 10.0) && ObjPg_TestNear(z, 30.0), "objects: SetPlayerObjectRot -> GetPlayerObjectRot");

    // docs: SetPlayerObjectNoCameraCol is 1 on success, 0 if the object doesn't exist.
    Test_Check(!IsPlayerObjectNoCameraCol(npc, objectid), "objects: a new player object has camera collision");
    Test_Check(ObjPg_NativeSetPlayerObjNoCamCol(npc, objectid) && IsPlayerObjectNoCameraCol(npc, objectid), "objects: SetPlayerObjectNoCameraCol turns it off");

    // Materials. docs: SetPlayerObjectMaterial(Text) have no specific return value; open.mp 1.6.7 returns true.
    new modelid, txd[32], texture[32], colour;
    Test_Check(SetPlayerObjectMaterial(npc, objectid, 0, 19341, "egg_texts", "easter_egg01", 0xFF00FF00), "objects: SetPlayerObjectMaterial returns true");
    Test_Check(IsPlayerObjectMaterialSlotUsed(npc, objectid, 0) == 1, "objects: IsPlayerObjectMaterialSlotUsed is 1 after a material");
    Test_Check(GetPlayerObjectMaterial(npc, objectid, 0, modelid, txd, sizeof(txd), texture, sizeof(texture), colour) && modelid == 19341 && !strcmp(txd, "egg_texts") && !strcmp(texture, "easter_egg01") && colour == 0xFF00FF00, "objects: SetPlayerObjectMaterial -> GetPlayerObjectMaterial");
    Test_Check(!GetPlayerObjectMaterial(npc, objectid, MAX_OBJECT_MATERIAL_SLOTS, modelid, txd, sizeof(txd), texture, sizeof(texture), colour), "objects: GetPlayerObjectMaterial fails for slot 16");
    new text[64], OBJECT_MATERIAL_SIZE:size, font[32], font_size, bool:bold, background, OBJECT_MATERIAL_TEXT_ALIGN:align;
    Test_Check(SetPlayerObjectMaterialText(npc, objectid, "Hi %s", 1, OBJECT_MATERIAL_SIZE_256x256, "Arial", 20, true, 0xFFFFFFFF, 0xFF112233, OBJECT_MATERIAL_TEXT_ALIGN_RIGHT, "there"), "objects: SetPlayerObjectMaterialText returns true");
    // docs: 2 for a text slot; open.mp 1.6.7 returns 1, like IsObjectMaterialSlotUsed.
    Test_Check(IsPlayerObjectMaterialSlotUsed(npc, objectid, 1) == 1, "objects: IsPlayerObjectMaterialSlotUsed is 1 (not 2) after a text");
    Test_Check(GetPlayerObjectMaterialText(npc, objectid, 1, text, sizeof(text), size, font, sizeof(font), font_size, bold, colour, background, align) && !strcmp(text, "Hi there") && size == OBJECT_MATERIAL_SIZE_256x256 && !strcmp(font, "Arial") && font_size == 20 && bold && colour == 0xFFFFFFFF && background == 0xFF112233 && align == OBJECT_MATERIAL_TEXT_ALIGN_RIGHT, "objects: SetPlayerObjectMaterialText -> GetPlayerObjectMaterialText");
    Test_Check(!GetPlayerObjectMaterialText(npc, objectid, MAX_OBJECT_MATERIAL_SLOTS, text, sizeof(text), size, font, sizeof(font), font_size, bold, colour, background, align), "objects: GetPlayerObjectMaterialText fails for slot 16");
    Test_Check(IsPlayerObjectMaterialSlotUsed(npc, objectid, 2) == 0, "objects: other player object slots stay unused");

    // Moving. docs: MovePlayerObject returns the time it takes in milliseconds.
    SetPlayerObjectPos(npc, objectid, 0.0, 0.0, 3.0);
    Test_Check(!IsPlayerObjectMoving(npc, objectid), "objects: a new player object isn't moving");
    Test_Check(_:MovePlayerObject(npc, objectid, 10.0, 0.0, 3.0, 2.0, 1.0, 2.0, 3.0) == 5000, "objects: MovePlayerObject 10 m at 2 m/s takes 5000 ms");
    Test_Check(IsPlayerObjectMoving(npc, objectid) && GetPlayerObjectMoveSpeed(npc, objectid) == 2.0, "objects: IsPlayerObjectMoving and GetPlayerObjectMoveSpeed");
    Test_Check(GetPlayerObjectMovingTargetPos(npc, objectid, x, y, z) && x == 10.0 && z == 3.0, "objects: GetPlayerObjectMovingTargetPos is the target");
    x = 0.0;
    Test_Check(GetPlayerObjectTarget(npc, objectid, x, y, z) && x == 10.0, "objects: GetPlayerObjectTarget (old name) is the same");
    Test_Check(GetPlayerObjectMovingTargetRot(npc, objectid, x, y, z) && x == 1.0 && y == 2.0 && z == 3.0, "objects: GetPlayerObjectMovingTargetRot is the target rotation");
    // docs: StopPlayerObject has no specific return value; open.mp 1.6.7 returns true.
    Test_Check(StopPlayerObject(npc, objectid) && !IsPlayerObjectMoving(npc, objectid), "objects: StopPlayerObject stops it");

    // Attaching.
    new vehicleid, parent_object, parent_player, Float:rx, Float:ry, Float:rz;
    new const child = CreatePlayerObject(npc, 1271, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    Test_Check(GetPlayerObjectAttachedData(npc, child, vehicleid, parent_object, parent_player) && vehicleid == INVALID_VEHICLE_ID && parent_object == INVALID_OBJECT_ID && parent_player == INVALID_PLAYER_ID, "objects: a new player object isn't attached");
    Test_Check(AttachPlayerObjectToObject(npc, child, objectid, 1.0, 1.5, 2.0, 3.0, 4.0, 5.0, false), "objects: AttachPlayerObjectToObject returns true");
    Test_Check(GetPlayerObjectAttachedData(npc, child, vehicleid, parent_object, parent_player) && parent_object == objectid, "objects: GetPlayerObjectAttachedData shows the parent object");
    Test_Check(GetPlayerObjectAttachedOffset(npc, child, x, y, z, rx, ry, rz) && x == 1.0 && y == 1.5 && z == 2.0 && rx == 3.0 && ry == 4.0 && rz == 5.0, "objects: GetPlayerObjectAttachedOffset is the offset");
    Test_Check(!GetPlayerObjectSyncRotation(npc, child), "objects: GetPlayerObjectSyncRotation is false after syncRotation = false");
    Test_Check(AttachPlayerObjectToObject(npc, child, objectid, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, true) && GetPlayerObjectSyncRotation(npc, child), "objects: GetPlayerObjectSyncRotation is true after syncRotation = true");
    // docs: AttachPlayerObjectToPlayer has no specific return value (and was removed in
    // SA-MP 0.3); open.mp 1.6.7 has it, returns true and attaches it.
    Test_Check(AttachPlayerObjectToPlayer(npc, child, npc, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0), "objects: AttachPlayerObjectToPlayer returns true");
    GetPlayerObjectAttachedData(npc, child, vehicleid, parent_object, parent_player);
    Test_Check(parent_player == npc && parent_object == INVALID_OBJECT_ID && vehicleid == INVALID_VEHICLE_ID, "objects: GetPlayerObjectAttachedData shows the parent player");
    new const car = CreateVehicle(411, 0.0, 0.0, 3.0, 0.0, 1, 1, -1);
    Test_Check(AttachPlayerObjectToVehicle(npc, child, car, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0), "objects: AttachPlayerObjectToVehicle returns true");
    GetPlayerObjectAttachedData(npc, child, vehicleid, parent_object, parent_player);
    Test_Check(vehicleid == car && parent_object == INVALID_OBJECT_ID && parent_player == INVALID_PLAYER_ID, "objects: GetPlayerObjectAttachedData shows the parent vehicle");
    DestroyVehicle(car);

    // docs: BeginPlayerObjectEditing is false if the player or object isn't valid.
    Test_Check(BeginPlayerObjectEditing(npc, objectid) && EditPlayerObject(npc, child), "objects: BeginPlayerObjectEditing/EditPlayerObject are true for a real player object");
    EndObjectEditing(npc);

    // docs: GetPlayerSurfingPlayerObjectID is INVALID_OBJECT_ID when not surfing.
    Test_Check(GetPlayerSurfingPlayerObjectID(npc) == INVALID_OBJECT_ID, "objects: GetPlayerSurfingPlayerObjectID is INVALID_OBJECT_ID when not surfing");
    // Not in the docs: 0 (not INVALID_OBJECT_ID) for a player open.mp doesn't have.
    Test_Check(GetPlayerSurfingPlayerObjectID(0) == 0, "objects: GetPlayerSurfingPlayerObjectID is 0 for a simulated player");
    // docs: GetPlayerCameraTargetPlayerObject is INVALID_OBJECT_ID when not looking at one.
    Test_Check(ObjPg_NativeGetCameraTargetPObj(npc) == INVALID_OBJECT_ID, "objects: GetPlayerCameraTargetPlayerObj is INVALID_OBJECT_ID for an NPC");
    Test_Check(ObjPg_NativeGetCameraTargetPObj(0) == 0, "objects: GetPlayerCameraTargetPlayerObj is 0 for a simulated player");

    // docs: DestroyPlayerObject has no specific return value; open.mp 1.6.7 returns true, then false.
    Test_Check(DestroyPlayerObject(npc, child) && !IsValidPlayerObject(npc, child), "objects: DestroyPlayerObject destroys it");
    Test_Check(!DestroyPlayerObject(npc, child), "objects: DestroyPlayerObject is false the second time");
    Test_Check(DestroyPlayerObject(npc, objectid), "objects: DestroyPlayerObject the first one");
    return 1;
}

static stock ObjPg_TestPlayerObjectBadIDs()
{
    new const npc = ObjPg_TestNpc;
    new Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, a, b, c, txd[8], texture[8];
    new text[8], OBJECT_MATERIAL_SIZE:size, font[8], font_size, bool:bold, colour, background, OBJECT_MATERIAL_TEXT_ALIGN:align;
    new const real = CreatePlayerObject(npc, 1271, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    // A global object's ID is never one of the player's objects (they share IDs).
    new const global = CreateObject(1271, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    Test_Check(!IsValidPlayerObject(npc, global), "objects: a global object's ID isn't a player object");

    // Every bad object ID for the NPC, and the real object for players open.mp doesn't have.
    static const bad_players[] = { 0, INVALID_PLAYER_ID, -1, MAX_PLAYERS };
    for (new i; i < sizeof(ObjPg_TestBadIDs) + 1 + sizeof(bad_players); i++)
    {
        new playerid = npc, id;
        if (i < sizeof(ObjPg_TestBadIDs)) id = ObjPg_TestBadIDs[i];
        else if (i == sizeof(ObjPg_TestBadIDs)) id = global;
        else
        {
            playerid = bad_players[i - sizeof(ObjPg_TestBadIDs) - 1];
            id = real;
        }
        Test_Check(!IsValidPlayerObject(playerid, id), "objects: IsValidPlayerObject is false for a bad ID");
        // docs: GetPlayerObjectModel is -1 (bad object) or 0 (bad player).
        Test_Check(GetPlayerObjectModel(playerid, id) == (playerid == npc ? -1 : 0), "objects: GetPlayerObjectModel is -1 for a bad object, 0 for a bad player");
        // docs: GetPlayerObjectPos/SetPlayerObjectPos/SetPlayerObjectRot are false if the player or object doesn't exist.
        Test_Check(!GetPlayerObjectPos(playerid, id, x, y, z) && !GetPlayerObjectRot(playerid, id, x, y, z), "objects: GetPlayerObjectPos/Rot are false for a bad ID");
        Test_Check(!SetPlayerObjectPos(playerid, id, 1.0, 1.0, 1.0) && !SetPlayerObjectRot(playerid, id, 1.0, 1.0, 1.0), "objects: SetPlayerObjectPos/Rot are false for a bad ID");
        Test_Check(_:MovePlayerObject(playerid, id, 1.0, 1.0, 1.0, 1.0) == 0, "objects: MovePlayerObject returns 0 for a bad ID");
        Test_Check(!StopPlayerObject(playerid, id) && !IsPlayerObjectMoving(playerid, id), "objects: StopPlayerObject/IsPlayerObjectMoving are false for a bad ID");
        Test_Check(!DestroyPlayerObject(playerid, id), "objects: DestroyPlayerObject is false for a bad ID");
        Test_Check(GetPlayerObjectDrawDistance(playerid, id) == 0.0 && GetPlayerObjectMoveSpeed(playerid, id) == 0.0, "objects: player object draw distance and speed are 0.0 for a bad ID");
        // docs: these return false if the object doesn't exist.
        Test_Check(!GetPlayerObjectMovingTargetPos(playerid, id, x, y, z) && !GetPlayerObjectTarget(playerid, id, x, y, z) && !GetPlayerObjectMovingTargetRot(playerid, id, x, y, z), "objects: player object target getters are false for a bad ID");
        Test_Check(!GetPlayerObjectAttachedData(playerid, id, a, b, c) && !GetPlayerObjectAttachedOffset(playerid, id, x, y, z, rx, ry, rz), "objects: player object attached getters are false for a bad ID");
        Test_Check(!GetPlayerObjectSyncRotation(playerid, id), "objects: GetPlayerObjectSyncRotation is false for a bad ID");
        Test_Check(IsPlayerObjectMaterialSlotUsed(playerid, id, 0) == 0, "objects: IsPlayerObjectMaterialSlotUsed is 0 for a bad ID");
        Test_Check(!GetPlayerObjectMaterial(playerid, id, 0, a, txd, sizeof(txd), texture, sizeof(texture), b), "objects: GetPlayerObjectMaterial is false for a bad ID");
        Test_Check(!GetPlayerObjectMaterialText(playerid, id, 0, text, sizeof(text), size, font, sizeof(font), font_size, bold, colour, background, align), "objects: GetPlayerObjectMaterialText is false for a bad ID");
        Test_Check(!SetPlayerObjectMaterial(playerid, id, 0, 19341, "a", "b") && !SetPlayerObjectMaterialText(playerid, id, "x"), "objects: SetPlayerObjectMaterial(Text) are false for a bad ID");
        Test_Check(!ObjPg_NativeSetPlayerObjNoCamCol(playerid, id) && !IsPlayerObjectNoCameraCol(playerid, id), "objects: player object camera collision natives are false for a bad ID");
        // docs: AttachPlayerObjectToObject is false if the first object doesn't exist.
        Test_Check(!AttachPlayerObjectToObject(playerid, id, real, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0), "objects: AttachPlayerObjectToObject is false for a bad ID");
        Test_Check(!AttachPlayerObjectToPlayer(playerid, id, npc, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0) && !AttachPlayerObjectToVehicle(playerid, id, 1, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0), "objects: AttachPlayerObjectToPlayer/Vehicle are false for a bad ID");
        // docs: BeginPlayerObjectEditing is false if the player or object isn't valid.
        Test_Check(!BeginPlayerObjectEditing(playerid, id) && !EditPlayerObject(playerid, id), "objects: BeginPlayerObjectEditing is false for a bad ID");
    }
    DestroyPlayerObject(npc, real);
    DestroyObject(global);
    return 1;
}

// ==============================================================================================================================================================
// Attached objects (on the NPC)
// ==============================================================================================================================================================
static stock ObjPg_TestAttached()
{
    new const npc = ObjPg_TestNpc;
    new modelid, bone, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, Float:sx, Float:sy, Float:sz, colour1, colour2;

    Test_Check(!IsPlayerAttachedObjectSlotUsed(npc, 0), "objects: attached slot 0 starts empty");
    // docs: SetPlayerAttachedObject is 1 on success.
    Test_Check(SetPlayerAttachedObject(npc, 0, 1271, 2, 0.1, 0.2, 0.3, 10.0, 20.0, 30.0, 1.5, 2.0, 0.5, 0xFF00FF00, 0xFFFF0000), "objects: SetPlayerAttachedObject returns true");
    // docs: IsPlayerAttachedObjectSlotUsed is true for a used slot.
    Test_Check(IsPlayerAttachedObjectSlotUsed(npc, 0), "objects: IsPlayerAttachedObjectSlotUsed after SetPlayerAttachedObject");
    Test_Check(GetPlayerAttachedObject(npc, 0, modelid, bone, x, y, z, rx, ry, rz, sx, sy, sz, colour1, colour2), "objects: GetPlayerAttachedObject returns true");
    Test_Check(modelid == 1271 && bone == 2 && ObjPg_TestNear(x, 0.1) && ObjPg_TestNear(y, 0.2) && ObjPg_TestNear(z, 0.3) && rx == 10.0 && ry == 20.0 && rz == 30.0 && sx == 1.5 && sy == 2.0 && sz == 0.5, "objects: SetPlayerAttachedObject -> GetPlayerAttachedObject");
    Test_Check(colour1 == 0xFF00FF00 && colour2 == 0xFFFF0000, "objects: GetPlayerAttachedObject gives the material colours back");
    // docs: EditAttachedObject is 1 on success.
    Test_Check(EditAttachedObject(npc, 0), "objects: EditAttachedObject is true for a used slot");
    EndObjectEditing(npc);
    Test_Check(SetPlayerAttachedObject(npc, MAX_PLAYER_ATTACHED_OBJECTS - 1, 1271, 1) && IsPlayerAttachedObjectSlotUsed(npc, MAX_PLAYER_ATTACHED_OBJECTS - 1), "objects: the last attached slot works");
    RemovePlayerAttachedObject(npc, MAX_PLAYER_ATTACHED_OBJECTS - 1);

    // docs: SetPlayerAttachedObject is 0 on failure; open.mp 1.6.7 returns 1 for slot 10
    // or -1 and attaches nothing.
    Test_Check(SetPlayerAttachedObject(npc, MAX_PLAYER_ATTACHED_OBJECTS, 1271, 2) && SetPlayerAttachedObject(npc, -1, 1271, 2), "objects: SetPlayerAttachedObject returns true for a bad slot");
    Test_Check(!IsPlayerAttachedObjectSlotUsed(npc, MAX_PLAYER_ATTACHED_OBJECTS) && !IsPlayerAttachedObjectSlotUsed(npc, -1), "objects: a bad attached slot is never used");
    // Not in the docs: EditAttachedObject is true for an empty slot too.
    Test_Check(EditAttachedObject(npc, 1), "objects: EditAttachedObject is true for an empty slot");
    EndObjectEditing(npc);

    // docs: RemovePlayerAttachedObject is 1 on success, 0 on failure; open.mp 1.6.7
    // returns 1 for an empty slot too.
    Test_Check(RemovePlayerAttachedObject(npc, 0) && !IsPlayerAttachedObjectSlotUsed(npc, 0), "objects: RemovePlayerAttachedObject empties the slot");
    Test_Check(RemovePlayerAttachedObject(npc, 0), "objects: RemovePlayerAttachedObject is true for an empty slot");
    // docs: GetPlayerAttachedObject always returns true. It keeps the old data of an emptied slot.
    modelid = 0;
    Test_Check(GetPlayerAttachedObject(npc, 0, modelid) && modelid == 1271, "objects: GetPlayerAttachedObject keeps the data of an emptied slot");
    Test_Check(GetPlayerAttachedObject(npc, MAX_PLAYER_ATTACHED_OBJECTS, modelid), "objects: GetPlayerAttachedObject is true for slot 10");

    // A player open.mp doesn't have: everything fails.
    Test_Check(!SetPlayerAttachedObject(0, 0, 1271, 1) && !IsPlayerAttachedObjectSlotUsed(0, 0), "objects: SetPlayerAttachedObject is false for a simulated player");
    Test_Check(!RemovePlayerAttachedObject(0, 0) && !EditAttachedObject(0, 0), "objects: Remove/EditAttachedObject are false for a simulated player");
    // docs: GetPlayerAttachedObject always returns true; open.mp 1.6.7 returns false for a player it doesn't have.
    Test_Check(!GetPlayerAttachedObject(0, 0, modelid) && !GetPlayerAttachedObject(INVALID_PLAYER_ID, 0, modelid), "objects: GetPlayerAttachedObject is false for a player open.mp doesn't have");
    return 1;
}

// ==============================================================================================================================================================
// Custom models (artwork is off in the test server)
// ==============================================================================================================================================================
static stock ObjPg_TestModels()
{
    new dff[64], txd[64];
    // docs: artwork (useartwork / artwork.enable) must be on for these to work.
    Test_Check(!AddCharModel(7, 20001, "test.dff", "test.txd"), "objects: AddCharModel is false with artwork off");
    Test_Check(!AddSimpleModel(-1, 19379, -2000, "test.dff", "test.txd"), "objects: AddSimpleModel is false with artwork off");
    Test_Check(!AddSimpleModelTimed(-1, 19379, -2001, "test.dff", "test.txd", 6, 18), "objects: AddSimpleModelTimed is false with artwork off");
    // docs: IsValidCustomModel is false for an ID that isn't a custom model.
    Test_Check(!IsValidCustomModel(-2000) && !IsValidCustomModel(1271) && !IsValidCustomModel(20001), "objects: IsValidCustomModel is false without custom models");
    // docs: GetCustomModelPath has no documented return value; open.mp 1.6.7 returns false
    // for an ID that isn't a custom model.
    Test_Check(!GetCustomModelPath(-2000, dff, sizeof(dff), txd, sizeof(txd)), "objects: GetCustomModelPath is false for a model that isn't custom");
    // docs: 0 when it fails.
    Test_Check(FindModelFileNameFromCRC(0x12345678, dff) == 0 && FindTextureFileNameFromCRC(0x12345678, txd) == 0, "objects: Find...FileNameFromCRC are 0 for an unknown CRC");
    // docs: RedirectDownload is 0 when it fails: nobody is downloading here.
    Test_Check(!RedirectDownload(ObjPg_TestNpc, "http://127.0.0.1/models") && !RedirectDownload(0, "http://127.0.0.1/models"), "objects: RedirectDownload is false when the player isn't downloading");

    // The playground's file name check: no folders, the right extension.
    Test_Check(ObjPg_IsModelFileName("tree_01.dff", ".dff") && ObjPg_IsModelFileName("Tree-01.TXD", ".txd"), "objects: plain model file names are accepted");
    Test_Check(!ObjPg_IsModelFileName("../mysql.dff", ".dff") && !ObjPg_IsModelFileName("a/b.dff", ".dff") && !ObjPg_IsModelFileName("a\\b.dff", ".dff"), "objects: model file names with folders are refused");
    Test_Check(!ObjPg_IsModelFileName(".dff", ".dff") && !ObjPg_IsModelFileName("a.txd", ".dff") && !ObjPg_IsModelFileName("a.dff.txt", ".dff") && !ObjPg_IsModelFileName("", ".dff"), "objects: model file names need a name and the right extension");
    Test_Check(!ObjPg_IsModelFileName("abcdefghijklmnopqrstuvwxyz0123456789.dff", ".dff"), "objects: overlong model file names are refused");

    // The commands fail too (artwork is off) and don't count toward the limit.
    new const before = ObjPg_GetCustomModelCount();
    Test_Command("addcharmodel", "7 20001 test.dff test.txd");
    Test_Command("addsimplemodel", "-1 19379 -2000 test.dff test.txd");
    Test_Command("addsimplemodel", "-1 19379 -2001 test.dff test.txd 6 18");
    Test_Command("addsimplemodel", "-1 19379 -2002 ../../config.dff test.txd");
    Test_Check(ObjPg_GetCustomModelCount() == before && !IsValidCustomModel(-2000) && !IsValidCustomModel(-2001), "objects: failed custom model commands add nothing");
    return 1;
}

// ==============================================================================================================================================================
// The module's API: caps, ownership, cleanup
// ==============================================================================================================================================================
static stock ObjPg_TestModule()
{
    new const npc = ObjPg_TestNpc;
    static const bad_players[] = { -1, MAX_PLAYERS, cellmin, cellmax, INVALID_PLAYER_ID };
    for (new i; i < sizeof(bad_players); i++)
    {
        new const playerid = bad_players[i];
        Test_Check(ObjPg_CreateObject(playerid, 1271, 0.0, 0.0, 0.0) == INVALID_OBJECT_ID, "objects: bad player ID can't create objects");
        Test_Check(ObjPg_CreatePlayerObject(playerid, 1271, 0.0, 0.0, 0.0) == INVALID_OBJECT_ID, "objects: bad player ID can't create player objects");
        Test_Check(!ObjPg_SetAttached(playerid, 0, 1271, 1) && !ObjPg_OwnsAttached(playerid, 0), "objects: bad player ID can't attach");
        Test_Check(ObjPg_CountObjects(playerid) == 0 && ObjPg_CountPlayerObjects(playerid) == 0, "objects: bad player ID owns nothing");
        Test_Check(ObjPg_ReleaseAll(playerid) == 0 && ObjPg_ResetPlayer(playerid) == 0, "objects: bad player ID can't be cleaned up");
    }
    Test_Check(ObjPg_CreateObject(0, OBJPG_MAX_MODEL + 1, 0.0, 0.0, 0.0) == INVALID_OBJECT_ID && ObjPg_CreateObject(0, OBJPG_MIN_MODEL - 1, 0.0, 0.0, 0.0) == INVALID_OBJECT_ID, "objects: models out of range are refused");
    Test_Check(ObjPg_GetObjectOwner(INVALID_OBJECT_ID) == INVALID_PLAYER_ID, "objects: INVALID_OBJECT_ID has no owner");

    // Global objects: capped, owned, destroyed on release.
    new made[OBJPG_MAX_OBJECTS];
    for (new i; i < OBJPG_MAX_OBJECTS; i++)
    {
        made[i] = ObjPg_CreateObject(npc, 1271, 0.0, 0.0, 0.0);
        Test_Check(IsValidObject(made[i]) && ObjPg_OwnsObject(npc, made[i]) && ObjPg_GetObjectOwner(made[i]) == npc, "objects: ObjPg_CreateObject makes an owned object");
    }
    Test_Check(ObjPg_CreateObject(npc, 1271, 0.0, 0.0, 0.0) == INVALID_OBJECT_ID && ObjPg_CountObjects(npc) == OBJPG_MAX_OBJECTS, "objects: global objects are capped");
    Test_Check(!ObjPg_OwnsObject(0, made[0]) && !ObjPg_DestroyObject(0, made[0]) && IsValidObject(made[0]), "objects: another player can't destroy them");
    Test_Check(ObjPg_DestroyObject(npc, made[0]) && !IsValidObject(made[0]) && ObjPg_CountObjects(npc) == OBJPG_MAX_OBJECTS - 1, "objects: ObjPg_DestroyObject frees a slot");

    // Player objects.
    new player_made[OBJPG_MAX_PLAYER_OBJECTS];
    for (new i; i < OBJPG_MAX_PLAYER_OBJECTS; i++)
    {
        player_made[i] = ObjPg_CreatePlayerObject(npc, 1271, 0.0, 0.0, 0.0);
        Test_Check(IsValidPlayerObject(npc, player_made[i]) && ObjPg_OwnsPlayerObject(npc, player_made[i]), "objects: ObjPg_CreatePlayerObject makes an owned player object");
    }
    Test_Check(ObjPg_CreatePlayerObject(npc, 1271, 0.0, 0.0, 0.0) == INVALID_OBJECT_ID && ObjPg_CountPlayerObjects(npc) == OBJPG_MAX_PLAYER_OBJECTS, "objects: player objects are capped");
    Test_Check(ObjPg_CreatePlayerObject(0, 1271, 0.0, 0.0, 0.0) == INVALID_OBJECT_ID && ObjPg_CountPlayerObjects(0) == 0, "objects: a failed CreatePlayerObject takes no slot");

    // Attached objects: only the slots the playground set are removed.
    Test_Check(ObjPg_SetAttached(npc, 3, 1271, 1) && ObjPg_OwnsAttached(npc, 3), "objects: ObjPg_SetAttached owns the slot");
    Test_Check(!ObjPg_SetAttached(npc, MAX_PLAYER_ATTACHED_OBJECTS, 1271, 1) && !ObjPg_SetAttached(npc, -1, 1271, 1), "objects: ObjPg_SetAttached refuses bad slots");
    Test_Check(!ObjPg_SetAttached(0, 4, 1271, 1) && !ObjPg_OwnsAttached(0, 4), "objects: a failed SetPlayerAttachedObject owns nothing");
    SetPlayerAttachedObject(npc, 5, 1271, 1);  // as if another module set it
    Test_Check(!ObjPg_RemoveAttached(npc, 5) && IsPlayerAttachedObjectSlotUsed(npc, 5), "objects: ObjPg_RemoveAttached leaves other slots alone");

    ObjPg_ReleaseAll(npc);
    for (new i; i < OBJPG_MAX_OBJECTS; i++)
    {
        Test_Check(!IsValidObject(made[i]), "objects: ObjPg_ReleaseAll destroys the global objects");
    }
    for (new i; i < OBJPG_MAX_PLAYER_OBJECTS; i++)
    {
        Test_Check(!IsValidPlayerObject(npc, player_made[i]), "objects: ObjPg_ReleaseAll destroys the player objects");
    }
    Test_Check(ObjPg_CountObjects(npc) == 0 && ObjPg_CountPlayerObjects(npc) == 0, "objects: ObjPg_ReleaseAll forgets them");
    Test_Check(!IsPlayerAttachedObjectSlotUsed(npc, 3) && IsPlayerAttachedObjectSlotUsed(npc, 5), "objects: ObjPg_ReleaseAll removes only its own attached slots");
    RemovePlayerAttachedObject(npc, 5);
    return 1;
}

// ==============================================================================================================================================================
// Commands (player 0 for global objects, the NPC for player-level ones)
// ==============================================================================================================================================================
static stock ObjPg_TestCommandsGlobal()
{
    new Float:x, Float:y, Float:z, params[96];
    Test_ResetPlayer(0);
    ObjPg_ReleaseAll(0);

    Test_Command("objcreate", "", 0);
    new const objectid = ObjPg_GetObject(0, 0);
    Test_Check(IsValidObject(objectid) && GetObjectModel(objectid) == OBJPG_DEFAULT_MODEL, "objects: /objcreate makes a box");
    GetObjectPos(objectid, x, y, z);
    Test_Check(x == 1642.0 + OBJPG_SPAWN_DISTANCE && y == -2335.0 && z == 13.5, "objects: /objcreate puts it next to the player");
    Test_Command("objcreate", "99999", 0);
    Test_Command("objcreate", "1271 -5", 0);
    Test_Command("objcreate", "1271 5000", 0);
    Test_Check(ObjPg_CountObjects(0) == 1, "objects: /objcreate refuses bad models and draw distances");
    for (new i; i < OBJPG_MAX_OBJECTS + 2; i++) Test_Command("objcreate", "1271 200", 0);
    Test_Check(ObjPg_CountObjects(0) == OBJPG_MAX_OBJECTS, "objects: /objcreate stops at the cap");
    Test_Check(GetObjectDrawDistance(ObjPg_GetObject(0, 1)) == 200.0, "objects: /objcreate sets the draw distance");

    // Someone else's object: no command touches it.
    new const foreign = CreateObject(1271, 5.0, 5.0, 5.0, 0.0, 0.0, 0.0);
    format(params, sizeof(params), "%d 1 2 3", foreign);
    Test_Command("objpos", params, 0);
    Test_Command("objrot", params, 0);
    format(params, sizeof(params), "%d 1 0 0 5", foreign);
    Test_Command("objmove", params, 0);
    format(params, sizeof(params), "%d", foreign);
    Test_Command("objdestroy", params, 0);
    Test_Command("objnocamcol", params, 0);
    format(params, sizeof(params), "%d 0 19341 egg_texts easter_egg01", foreign);
    Test_Command("objmaterial", params, 0);
    GetObjectPos(foreign, x, y, z);
    Test_Check(IsValidObject(foreign) && x == 5.0 && !IsObjectMoving(foreign) && !IsObjectNoCameraCol(foreign) && IsObjectMaterialSlotUsed(foreign, 0) == 0, "objects: commands don't touch objects the player didn't make");
    format(params, sizeof(params), "%d object %d", objectid, foreign);
    Test_Command("objattach", params, 0);
    new vehicleid, parent_object, parent_player;
    GetObjectAttachedData(objectid, vehicleid, parent_object, parent_player);
    Test_Check(parent_object == INVALID_OBJECT_ID, "objects: /objattach refuses someone else's object as the parent");
    DestroyObject(foreign);

    format(params, sizeof(params), "%d 1.5 -2.5 3.5", objectid);
    Test_Command("objpos", params, 0);
    GetObjectPos(objectid, x, y, z);
    Test_Check(x == 1.5 && y == -2.5 && z == 3.5, "objects: /objpos sets the position");
    format(params, sizeof(params), "%d 99999 0 0", objectid);
    Test_Command("objpos", params, 0);
    GetObjectPos(objectid, x, y, z);
    Test_Check(x == 1.5, "objects: /objpos refuses coordinates out of range");
    format(params, sizeof(params), "%d 10 20 30", objectid);
    Test_Command("objrot", params, 0);
    GetObjectRot(objectid, x, y, z);
    Test_Check(ObjPg_TestNear(x, 10.0) && ObjPg_TestNear(y, 20.0) && ObjPg_TestNear(z, 30.0), "objects: /objrot sets the rotation");

    format(params, sizeof(params), "%d 1 0 0 0", objectid);
    Test_Command("objmove", params, 0);
    Test_Check(!IsObjectMoving(objectid), "objects: /objmove refuses speed 0");
    format(params, sizeof(params), "%d 10 0 0 5", objectid);
    Test_Command("objmove", params, 0);
    GetObjectMovingTargetPos(objectid, x, y, z);
    Test_Check(IsObjectMoving(objectid) && x == 11.5 && y == -2.5 && GetObjectMoveSpeed(objectid) == 5.0, "objects: /objmove moves it by the offset");
    format(params, sizeof(params), "%d", objectid);
    Test_Command("objmoveinfo", params, 0);
    Test_Command("objstop", params, 0);
    Test_Check(!IsObjectMoving(objectid), "objects: /objstop stops it");

    format(params, sizeof(params), "%d 2 19341 egg_texts easter_egg01 FF00FF00", objectid);
    Test_Command("objmaterial", params, 0);
    new modelid, txd[32], texture[32], colour;
    GetObjectMaterial(objectid, 2, modelid, txd, sizeof(txd), texture, sizeof(texture), colour);
    Test_Check(IsObjectMaterialSlotUsed(objectid, 2) == 1 && modelid == 19341 && colour == 0xFF00FF00, "objects: /objmaterial sets the material");
    format(params, sizeof(params), "%d 16 19341 egg_texts easter_egg01", objectid);
    Test_Command("objmaterial", params, 0);
    Test_Check(IsObjectMaterialSlotUsed(objectid, 16) == 0, "objects: /objmaterial refuses slot 16");
    // The player's text is shown as it is, not used as a format string.
    format(params, sizeof(params), "%d 3 100%% %%s %%d", objectid);
    Test_Command("objtext", params, 0);
    new text[64], OBJECT_MATERIAL_SIZE:size, font[32], font_size, bool:bold, background, OBJECT_MATERIAL_TEXT_ALIGN:align;
    GetObjectMaterialText(objectid, 3, text, sizeof(text), size, font, sizeof(font), font_size, bold, colour, background, align);
    Test_Check(IsObjectMaterialSlotUsed(objectid, 3) == 1 && !strcmp(text, "100% %s %d"), "objects: /objtext sets the text as typed");
    format(params, sizeof(params), "%d 2", objectid);
    Test_Command("objslot", params, 0);
    format(params, sizeof(params), "%d 3", objectid);
    Test_Command("objslot", params, 0);
    format(params, sizeof(params), "%d", objectid);
    Test_Command("objnocamcol", params, 0);
    Test_Check(IsObjectNoCameraCol(objectid), "objects: /objnocamcol turns camera collision off");
    Test_Command("objinfo", params, 0);

    // /objdefaultcamcol is server-wide: set and put back.
    Test_Command("objdefaultcamcol", "1", 0);
    Test_Check(ObjPg_GetDefaultCameraCol(), "objects: /objdefaultcamcol 1");
    Test_Command("objdefaultcamcol", "2", 0);
    Test_Check(ObjPg_GetDefaultCameraCol(), "objects: /objdefaultcamcol refuses 2");
    Test_Command("objdefaultcamcol", "0", 0);
    Test_Check(!ObjPg_GetDefaultCameraCol(), "objects: /objdefaultcamcol 0");

    // Attaching to another one of your objects, a vehicle, a player.
    new const second = ObjPg_GetObject(0, 1);
    format(params, sizeof(params), "%d object %d 0 0 1 0 0 0 0", objectid, second);
    Test_Command("objattach", params, 0);
    GetObjectAttachedData(objectid, vehicleid, parent_object, parent_player);
    Test_Check(parent_object == second && !GetObjectSyncRotation(objectid), "objects: /objattach object attaches it");
    format(params, sizeof(params), "%d object %d", objectid, objectid);
    Test_Command("objattach", params, 0);
    GetObjectAttachedData(objectid, vehicleid, parent_object, parent_player);
    Test_Check(parent_object == second, "objects: /objattach refuses attaching an object to itself");
    format(params, sizeof(params), "%d vehicle %d", objectid, INVALID_VEHICLE_ID);
    Test_Command("objattach", params, 0);
    format(params, sizeof(params), "%d player %d", objectid, INVALID_PLAYER_ID);
    Test_Command("objattach", params, 0);
    format(params, sizeof(params), "%d nothing 1", objectid);
    Test_Command("objattach", params, 0);
    GetObjectAttachedData(objectid, vehicleid, parent_object, parent_player);
    Test_Check(parent_object == second && vehicleid == INVALID_VEHICLE_ID && parent_player == INVALID_PLAYER_ID, "objects: /objattach refuses bad targets");
    format(params, sizeof(params), "%d", objectid);
    Test_Command("objattachinfo", params, 0);
    Test_Command("objedit", params, 0);
    Test_Command("objselect", "", 0);
    Test_Command("objendedit", "", 0);
    Test_Command("objlist", "", 0);
    Test_Command("objhelp", "4", 0);

    Test_Command("objdestroy", params, 0);
    Test_Check(!IsValidObject(objectid) && ObjPg_CountObjects(0) == OBJPG_MAX_OBJECTS - 1, "objects: /objdestroy destroys it");

    new const left = ObjPg_GetObject(0, 1);
    Test_Command("objcleanup", "", 0);
    Test_Check(!IsValidObject(left) && ObjPg_CountObjects(0) == 0, "objects: /objcleanup destroys them all");

    // /cleanup (OnPlaygroundCleanup) and leaving do too.
    Test_Command("objcreate", "", 0);
    new const cleaned = ObjPg_GetObject(0, 0);
    pawn_call_public("OnPlaygroundCleanup", "d", 0);
    Test_Check(!IsValidObject(cleaned) && ObjPg_CountObjects(0) == 0, "objects: /cleanup destroys the objects");
    Test_Command("objcreate", "", 0);
    new const leaving = ObjPg_GetObject(0, 0);
    pawn_call_public("OnPlayerDisconnect", "dd", 0, 1);
    Test_Check(!IsValidObject(leaving) && ObjPg_CountObjects(0) == 0, "objects: leaving destroys the objects");
    Test_ResetPlayer(0);
    return 1;
}

static stock ObjPg_TestCommandsPlayer()
{
    new const npc = ObjPg_TestNpc;
    new Float:x, Float:y, Float:z, params[96];

    // A simulated player can't have player objects: refused, nothing tracked.
    Test_Command("pobjcreate", "", 0);
    Test_Check(ObjPg_CountPlayerObjects(0) == 0, "objects: /pobjcreate fails for a simulated player");

    Test_Command("pobjcreate", "1271 50", npc);
    new const objectid = ObjPg_GetPlayerObject(npc, 0);
    Test_Check(IsValidPlayerObject(npc, objectid) && GetPlayerObjectDrawDistance(npc, objectid) == 50.0, "objects: /pobjcreate makes a player object");
    for (new i; i < OBJPG_MAX_PLAYER_OBJECTS + 1; i++) Test_Command("pobjcreate", "", npc);
    Test_Check(ObjPg_CountPlayerObjects(npc) == OBJPG_MAX_PLAYER_OBJECTS, "objects: /pobjcreate stops at the cap");

    // A player object made by someone else (another module) isn't touched.
    new const foreign = CreatePlayerObject(npc, 1271, 5.0, 5.0, 5.0, 0.0, 0.0, 0.0);
    format(params, sizeof(params), "%d 1 2 3", foreign);
    Test_Command("pobjpos", params, npc);
    format(params, sizeof(params), "%d", foreign);
    Test_Command("pobjdestroy", params, npc);
    GetPlayerObjectPos(npc, foreign, x, y, z);
    Test_Check(IsValidPlayerObject(npc, foreign) && x == 5.0, "objects: commands don't touch player objects the player didn't make");
    DestroyPlayerObject(npc, foreign);

    format(params, sizeof(params), "%d 4 5 6", objectid);
    Test_Command("pobjpos", params, npc);
    GetPlayerObjectPos(npc, objectid, x, y, z);
    Test_Check(x == 4.0 && y == 5.0 && z == 6.0, "objects: /pobjpos sets the position");
    format(params, sizeof(params), "%d 0 0 90", objectid);
    Test_Command("pobjrot", params, npc);
    GetPlayerObjectRot(npc, objectid, x, y, z);
    Test_Check(ObjPg_TestNear(z, 90.0), "objects: /pobjrot sets the rotation");
    format(params, sizeof(params), "%d 0 0 10 2", objectid);
    Test_Command("pobjmove", params, npc);
    GetPlayerObjectMovingTargetPos(npc, objectid, x, y, z);
    Test_Check(IsPlayerObjectMoving(npc, objectid) && z == 16.0, "objects: /pobjmove moves it by the offset");
    format(params, sizeof(params), "%d", objectid);
    Test_Command("pobjmoveinfo", params, npc);
    Test_Command("pobjstop", params, npc);
    Test_Check(!IsPlayerObjectMoving(npc, objectid), "objects: /pobjstop stops it");
    format(params, sizeof(params), "%d 0 19341 egg_texts easter_egg01", objectid);
    Test_Command("pobjmaterial", params, npc);
    Test_Check(IsPlayerObjectMaterialSlotUsed(npc, objectid, 0) == 1, "objects: /pobjmaterial sets the material");
    format(params, sizeof(params), "%d 1 Hello %%s", objectid);
    Test_Command("pobjtext", params, npc);
    new text[64], OBJECT_MATERIAL_SIZE:size, font[32], font_size, bool:bold, colour, background, OBJECT_MATERIAL_TEXT_ALIGN:align;
    GetPlayerObjectMaterialText(npc, objectid, 1, text, sizeof(text), size, font, sizeof(font), font_size, bold, colour, background, align);
    Test_Check(IsPlayerObjectMaterialSlotUsed(npc, objectid, 1) == 1 && !strcmp(text, "Hello %s"), "objects: /pobjtext sets the text as typed");
    format(params, sizeof(params), "%d 1", objectid);
    Test_Command("pobjslot", params, npc);
    format(params, sizeof(params), "%d 0", objectid);
    Test_Command("pobjslot", params, npc);
    format(params, sizeof(params), "%d", objectid);
    Test_Command("pobjnocamcol", params, npc);
    Test_Check(IsPlayerObjectNoCameraCol(npc, objectid), "objects: /pobjnocamcol turns camera collision off");
    Test_Command("pobjinfo", params, npc);

    new const second = ObjPg_GetPlayerObject(npc, 1);
    new vehicleid, parent_object, parent_player;
    format(params, sizeof(params), "%d object %d", objectid, second);
    Test_Command("pobjattach", params, npc);
    GetPlayerObjectAttachedData(npc, objectid, vehicleid, parent_object, parent_player);
    Test_Check(parent_object == second, "objects: /pobjattach object attaches it");
    format(params, sizeof(params), "%d vehicle %d", objectid, INVALID_VEHICLE_ID);
    Test_Command("pobjattach", params, npc);
    format(params, sizeof(params), "%d object %d", objectid, objectid);
    Test_Command("pobjattach", params, npc);
    GetPlayerObjectAttachedData(npc, objectid, vehicleid, parent_object, parent_player);
    Test_Check(parent_object == second && vehicleid == INVALID_VEHICLE_ID, "objects: /pobjattach refuses bad targets");
    format(params, sizeof(params), "%d", objectid);
    Test_Command("pobjattachinfo", params, npc);
    Test_Command("pobjedit", params, npc);
    EndObjectEditing(npc);
    Test_Command("pobjsurfing", "", npc);
    Test_Command("pobjlist", "", npc);
    Test_Command("pobjdestroy", params, npc);
    Test_Check(!IsValidPlayerObject(npc, objectid) && ObjPg_CountPlayerObjects(npc) == OBJPG_MAX_PLAYER_OBJECTS - 1, "objects: /pobjdestroy destroys it");

    // Attached objects.
    Test_Command("attobj", "2 1271 2 0.1 0 0 0 0 0 1 1 1 FF0000FF", npc);
    new modelid, bone, Float:rx, Float:ry, Float:rz, Float:sx, Float:sy, Float:sz, colour1, colour2;
    GetPlayerAttachedObject(npc, 2, modelid, bone, x, y, z, rx, ry, rz, sx, sy, sz, colour1, colour2);
    Test_Check(ObjPg_OwnsAttached(npc, 2) && IsPlayerAttachedObjectSlotUsed(npc, 2) && modelid == 1271 && bone == 2 && colour1 == 0xFF0000FF, "objects: /attobj attaches it");
    Test_Command("attobj", "10 1271 2", npc);
    Test_Command("attobj", "1 1271 19", npc);
    Test_Command("attobj", "1 1271 2 0 0 0 0 0 0 500 1 1", npc);
    Test_Check(!ObjPg_OwnsAttached(npc, 1) && !IsPlayerAttachedObjectSlotUsed(npc, 1), "objects: /attobj refuses bad slots, bones and scales");
    SetPlayerAttachedObject(npc, 6, 1240, 1);  // as if another module set it
    Test_Command("attobj", "6 1271 2", npc);
    GetPlayerAttachedObject(npc, 6, modelid);
    Test_Check(!ObjPg_OwnsAttached(npc, 6) && modelid == 1240, "objects: /attobj doesn't replace another module's slot");
    Test_Command("attobjremove", "6", npc);
    Test_Check(IsPlayerAttachedObjectSlotUsed(npc, 6), "objects: /attobjremove leaves another module's slot");
    RemovePlayerAttachedObject(npc, 6);
    Test_Command("attobjinfo", "2", npc);
    Test_Command("attobjedit", "2", npc);
    EndObjectEditing(npc);
    Test_Command("attobjremove", "2", npc);
    Test_Check(!ObjPg_OwnsAttached(npc, 2) && !IsPlayerAttachedObjectSlotUsed(npc, 2), "objects: /attobjremove removes it");
    Test_Command("attobj", "2 1271 2", npc);

    // Custom model lookups.
    Test_Command("custommodel", "-2000", npc);
    Test_Command("findmodelcrc", "DEADBEEF", npc);
    Test_Command("findtexturecrc", "DEADBEEF", npc);
    Test_Command("redirectdownload", "http://127.0.0.1/", npc);

    // /objcleanup removes everything (the NPC keeps nothing for later).
    new const last = ObjPg_GetPlayerObject(npc, 1);
    Test_Command("objcleanup", "", npc);
    Test_Check(!IsValidPlayerObject(npc, last) && ObjPg_CountPlayerObjects(npc) == 0 && !IsPlayerAttachedObjectSlotUsed(npc, 2), "objects: /objcleanup removes player and attached objects");
    return 1;
}

// docs: CreateObject returns INVALID_OBJECT_ID when the object limit (MAX_OBJECTS) is reached.
static stock ObjPg_TestPoolFull()
{
    new List:made = list_new(), objectid;
    for (new i; i <= MAX_OBJECTS; i++)
    {
        objectid = CreateObject(1271, 0.0, 0.0, -50.0, 0.0, 0.0, 0.0);
        if (objectid == INVALID_OBJECT_ID) break;
        list_add(made, objectid);
    }
    Test_Check(objectid == INVALID_OBJECT_ID, "objects: CreateObject is INVALID_OBJECT_ID when the pool is full");
    Test_Check(ObjPg_CreateObject(0, 1271, 0.0, 0.0, 0.0) == INVALID_OBJECT_ID && ObjPg_CountObjects(0) == 0, "objects: a full pool takes no slot");
    Test_Command("objcreate", "", 0);
    Test_Check(ObjPg_CountObjects(0) == 0, "objects: /objcreate reports a full pool");
    // Global and player objects share the pool.
    Test_Check(CreatePlayerObject(ObjPg_TestNpc, 1271, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0) == INVALID_OBJECT_ID, "objects: CreatePlayerObject is INVALID_OBJECT_ID when the pool is full");
    for (new Iter:it = list_iter(made); iter_inside(it); iter_move_next(it))
    {
        DestroyObject(iter_get(it));
    }
    list_delete(made);
    return 1;
}

static stock ObjPg_TestFuzz()
{
    for (new i; i < sizeof(ObjPg_TestCommands); i++)
    {
        Test_FuzzCommand(ObjPg_TestCommands[i], 30, 0);
        Test_FuzzCommand(ObjPg_TestCommands[i], 10, ObjPg_TestNpc);
    }
    // Random input may have made things or flipped the server-wide default: undo it.
    ObjPg_ReleaseAll(0);
    ObjPg_ReleaseAll(ObjPg_TestNpc);
    ObjPg_SetDefaultCameraCol(false);
    EndObjectEditing(ObjPg_TestNpc);
    Test_Check(ObjPg_CountObjects(0) == 0 && ObjPg_CountPlayerObjects(ObjPg_TestNpc) == 0 && !ObjPg_GetDefaultCameraCol(), "objects: fuzzed commands leave nothing behind");
    return 1;
}

// ==============================================================================================================================================================
// Async: objects reaching their target, and the NPC leaving
// ==============================================================================================================================================================
forward ObjPg_TestMoving();
public ObjPg_TestMoving()
{
    new const npc = ObjPg_TestNpc;
    new Float:x, Float:y, Float:z;
    new const objectid = ObjPg_CreateObject(npc, 1271, 0.0, 0.0, 10.0);
    new const player_object = ObjPg_CreatePlayerObject(npc, 1271, 0.0, 0.0, 10.0);
    Test_Check(_:MoveObject(objectid, 2.0, 0.0, 10.0, 20.0) == 100, "objects: MoveObject 2 m at 20 m/s takes 100 ms");
    Test_Check(_:MovePlayerObject(npc, player_object, 0.0, 2.0, 10.0, 20.0) == 100, "objects: MovePlayerObject 2 m at 20 m/s takes 100 ms");
    wait_ms(300);
    Test_Check(!IsObjectMoving(objectid) && GetObjectPos(objectid, x, y, z) && ObjPg_TestNear(x, 2.0) && ObjPg_TestNear(z, 10.0), "objects: a moved object stops at its target");
    Test_Check(!IsPlayerObjectMoving(npc, player_object) && GetPlayerObjectPos(npc, player_object, x, y, z) && ObjPg_TestNear(y, 2.0), "objects: a moved player object stops at its target");

    // The NPC leaves: its global object goes with it.
    ObjPg_SetAttached(npc, 0, 1271, 1);
    NPC_Destroy(npc);
    wait_ms(50);
    Test_Check(!IsValidObject(objectid) && ObjPg_CountObjects(npc) == 0, "objects: a leaving player's objects are destroyed");
    Test_Check(ObjPg_CountPlayerObjects(npc) == 0 && !ObjPg_OwnsAttached(npc, 0), "objects: a leaving player's player objects are forgotten");
    ObjPg_TestNpc = INVALID_PLAYER_ID;
    Test_EndAsync();
    return 1;
}
