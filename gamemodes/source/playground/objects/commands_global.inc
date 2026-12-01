/*
    !        neufox's OMP Test Bench: Object Commands (global objects)
    *        Created by itsneufox

    ?        Description:
             Global objects (CreateObject): everyone sees them. Each command
             only acts on your own objects (/objlist).
*/

CMD:objcreate(playerid, params[])
{
    new modelid, Float:draw_distance;
    if (sscanf(params, "I(1271)F(0.0)", modelid, draw_distance))
    {
        return SendUsageMessage(playerid, "/objcreate [model] [draw distance]");
    }
    if (!ObjPg_IsModel(modelid))
    {
        return SendErrorMessage(playerid, "Model must be between %d and %d.", OBJPG_MIN_MODEL, OBJPG_MAX_MODEL);
    }
    if (!(0.0 <= draw_distance <= OBJPG_MAX_DRAW_DISTANCE))
    {
        return SendErrorMessage(playerid, "Draw distance must be between 0 and %.0f (0 is the default).", OBJPG_MAX_DRAW_DISTANCE);
    }
    if (ObjPg_CountObjects(playerid) >= OBJPG_MAX_OBJECTS)
    {
        return SendErrorMessage(playerid, "You already have %d objects. /objdestroy one or /objcleanup.", OBJPG_MAX_OBJECTS);
    }
    new Float:x, Float:y, Float:z;
    ObjPg_GetSpawnPos(playerid, x, y, z);
    new const objectid = ObjPg_CreateObject(playerid, modelid, x, y, z, draw_distance);
    if (objectid == INVALID_OBJECT_ID)
    {
        return SendErrorMessage(playerid, "CreateObject returned INVALID_OBJECT_ID: the object pool is full.");
    }
    SendSuccessMessage(playerid, "Object %d (model %d) created next to you. /objinfo %d", objectid, modelid, objectid);
    return 1;
}

CMD:objdestroy(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/objdestroy [object id]");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    ObjPg_DestroyObject(playerid, objectid);
    SendSuccessMessage(playerid, "Object %d destroyed (IsValidObject: %d).", objectid, IsValidObject(objectid));
    return 1;
}

CMD:objlist(playerid, params[])
{
    new const count = ObjPg_CountObjects(playerid);
    if (count == 0)
    {
        return SendInfoMessage(playerid, "You have no objects. /objcreate makes one.");
    }
    SendInfoMessage(playerid, "Your objects (%d of %d):", count, OBJPG_MAX_OBJECTS);
    for (new slot; slot < OBJPG_MAX_OBJECTS; slot++)
    {
        new const objectid = ObjPg_GetObject(playerid, slot);
        if (objectid != INVALID_OBJECT_ID)
        {
            SendInfoMessage(playerid, "  Object %d: model %d, valid %d", objectid, GetObjectModel(objectid), IsValidObject(objectid));
        }
    }
    return 1;
}

CMD:objinfo(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/objinfo [object id]");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    new Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz;
    GetObjectPos(objectid, x, y, z);
    GetObjectRot(objectid, rx, ry, rz);
    SendInfoMessage(playerid, "Object %d: valid %d, model %d, type %d (1 global, 2 player)", objectid, IsValidObject(objectid), GetObjectModel(objectid), GetObjectType(playerid, objectid));
    SendInfoMessage(playerid, "Position %.2f, %.2f, %.2f, rotation %.2f, %.2f, %.2f", x, y, z, rx, ry, rz);
    SendInfoMessage(playerid, "Draw distance %.2f, no camera collision %d, moving %d", GetObjectDrawDistance(objectid), IsObjectNoCameraCol(objectid), IsObjectMoving(objectid));
    return 1;
}

CMD:objpos(playerid, params[])
{
    new objectid, Float:x, Float:y, Float:z;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/objpos [object id] [x y z] (no position: show it)");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    if (sscanf(params, "{i}fff", x, y, z))
    {
        GetObjectPos(objectid, x, y, z);
        return SendInfoMessage(playerid, "Object %d is at %.2f, %.2f, %.2f.", objectid, x, y, z);
    }
    if (!ObjPg_IsCoord(x) || !ObjPg_IsCoord(y) || !ObjPg_IsCoord(z))
    {
        return SendErrorMessage(playerid, "Coordinates must be between -%.0f and %.0f.", OBJPG_MAX_COORD, OBJPG_MAX_COORD);
    }
    SetObjectPos(objectid, x, y, z);
    SendSuccessMessage(playerid, "Object %d moved to %.2f, %.2f, %.2f.", objectid, x, y, z);
    return 1;
}

CMD:objrot(playerid, params[])
{
    new objectid, Float:rx, Float:ry, Float:rz;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/objrot [object id] [rx ry rz] (no rotation: show it)");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    if (sscanf(params, "{i}fff", rx, ry, rz))
    {
        GetObjectRot(objectid, rx, ry, rz);
        return SendInfoMessage(playerid, "Object %d rotation: %.2f, %.2f, %.2f.", objectid, rx, ry, rz);
    }
    if (!ObjPg_IsCoord(rx) || !ObjPg_IsCoord(ry) || !ObjPg_IsCoord(rz))
    {
        return SendErrorMessage(playerid, "Angles must be between -%.0f and %.0f.", OBJPG_MAX_COORD, OBJPG_MAX_COORD);
    }
    SetObjectRot(objectid, rx, ry, rz);
    SendSuccessMessage(playerid, "Object %d rotated to %.2f, %.2f, %.2f.", objectid, rx, ry, rz);
    return 1;
}

CMD:objmove(playerid, params[])
{
    new objectid, Float:dx, Float:dy, Float:dz, Float:speed, Float:rx, Float:ry, Float:rz;
    if (sscanf(params, "iffffF(-1000.0)F(-1000.0)F(-1000.0)", objectid, dx, dy, dz, speed, rx, ry, rz))
    {
        return SendUsageMessage(playerid, "/objmove [object id] [dx dy dz] [speed] [rx ry rz] (moves by dx/dy/dz from where it is)");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    if (!(0.0 < speed <= OBJPG_MAX_SPEED))
    {
        return SendErrorMessage(playerid, "Speed must be above 0 and at most %.0f.", OBJPG_MAX_SPEED);
    }
    new Float:x, Float:y, Float:z;
    GetObjectPos(objectid, x, y, z);
    x += dx;
    y += dy;
    z += dz;
    if (!ObjPg_IsCoord(x) || !ObjPg_IsCoord(y) || !ObjPg_IsCoord(z) || !ObjPg_IsCoord(rx) || !ObjPg_IsCoord(ry) || !ObjPg_IsCoord(rz))
    {
        return SendErrorMessage(playerid, "Target and angles must be between -%.0f and %.0f.", OBJPG_MAX_COORD, OBJPG_MAX_COORD);
    }
    new const time = MoveObject(objectid, x, y, z, speed, rx, ry, rz);
    SendSuccessMessage(playerid, "Object %d moving to %.2f, %.2f, %.2f (MoveObject: %d ms).", objectid, x, y, z, time);
    return 1;
}

CMD:objstop(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/objstop [object id]");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    StopObject(objectid);
    SendSuccessMessage(playerid, "Object %d stopped (IsObjectMoving: %d).", objectid, IsObjectMoving(objectid));
    return 1;
}

CMD:objmoveinfo(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/objmoveinfo [object id]");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    new Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz;
    GetObjectMovingTargetPos(objectid, x, y, z);
    GetObjectMovingTargetRot(objectid, rx, ry, rz);
    SendInfoMessage(playerid, "Object %d: moving %d, speed %.2f", objectid, IsObjectMoving(objectid), GetObjectMoveSpeed(objectid));
    SendInfoMessage(playerid, "Target %.2f, %.2f, %.2f, target rotation %.2f, %.2f, %.2f", x, y, z, rx, ry, rz);
    return 1;
}

CMD:objmaterial(playerid, params[])
{
    new objectid, slot, modelid, txd[32], texture[32], colour;
    if (sscanf(params, "iiis[32]s[32]X(0)", objectid, slot, modelid, txd, texture, colour))
    {
        return SendUsageMessage(playerid, "/objmaterial [object id] [slot 0-15] [model] [txd] [texture] [ARGB colour, hex]");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    if (!ObjPg_IsMaterialSlot(slot))
    {
        return SendErrorMessage(playerid, "Material slot must be between 0 and %d.", MAX_OBJECT_MATERIAL_SLOTS - 1);
    }
    if (!ObjPg_IsModel(modelid))
    {
        return SendErrorMessage(playerid, "Model must be between %d and %d.", OBJPG_MIN_MODEL, OBJPG_MAX_MODEL);
    }
    new const bool:ok = SetObjectMaterial(objectid, slot, modelid, txd, texture, colour);
    SendSuccessMessage(playerid, "SetObjectMaterial(%d, %d, %d, \"%s\", \"%s\", 0x%08x): %d", objectid, slot, modelid, txd, texture, colour, ok);
    return 1;
}

CMD:objtext(playerid, params[])
{
    new objectid, slot, text[64];
    if (sscanf(params, "iis[64]", objectid, slot, text))
    {
        return SendUsageMessage(playerid, "/objtext [object id] [slot 0-15] [text]");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    if (!ObjPg_IsMaterialSlot(slot))
    {
        return SendErrorMessage(playerid, "Material slot must be between 0 and %d.", MAX_OBJECT_MATERIAL_SLOTS - 1);
    }
    // The text is a format string in open.mp, so the player's text goes in as an argument.
    new const bool:ok = SetObjectMaterialText(objectid, "%s", slot, OBJECT_MATERIAL_SIZE_256x128, "Arial", 24, true, 0xFFFFFFFF, 0xFF000000, OBJECT_MATERIAL_TEXT_ALIGN_CENTRE, text);
    SendSuccessMessage(playerid, "SetObjectMaterialText on object %d slot %d: %d", objectid, slot, ok);
    return 1;
}

CMD:objslot(playerid, params[])
{
    new objectid, slot;
    if (sscanf(params, "ii", objectid, slot))
    {
        return SendUsageMessage(playerid, "/objslot [object id] [slot 0-15]");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    if (!ObjPg_IsMaterialSlot(slot))
    {
        return SendErrorMessage(playerid, "Material slot must be between 0 and %d.", MAX_OBJECT_MATERIAL_SLOTS - 1);
    }
    new const usage = IsObjectMaterialSlotUsed(objectid, slot);
    SendInfoMessage(playerid, "Object %d slot %d: %s (%d)", objectid, slot, ObjPg_SlotUsageName(usage), usage);
    // open.mp reports 1 for a material and for a text, so both readings are shown.
    if (usage != 0)
    {
        new modelid, txd[32], texture[32], colour;
        GetObjectMaterial(objectid, slot, modelid, txd, sizeof(txd), texture, sizeof(texture), colour);
        SendInfoMessage(playerid, "Model %d, txd \"%s\", texture \"%s\", colour 0x%08x", modelid, txd, texture, colour);
        new text[64], OBJECT_MATERIAL_SIZE:size, font[32], font_size, bool:bold, background, OBJECT_MATERIAL_TEXT_ALIGN:align;
        GetObjectMaterialText(objectid, slot, text, sizeof(text), size, font, sizeof(font), font_size, bold, colour, background, align);
        SendInfoMessage(playerid, "Text \"%s\", size %d, font \"%s\" %d, bold %d, colour 0x%08x, background 0x%08x, align %d", text, _:size, font, font_size, bold, colour, background, _:align);
    }
    return 1;
}

CMD:objnocamcol(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/objnocamcol [object id] (only works past 3000 units from the map centre)");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    new const bool:ok = SetObjectNoCameraCollision(objectid);
    SendSuccessMessage(playerid, "SetObjectNoCameraCollision(%d): %d, IsObjectNoCameraCol: %d", objectid, ok, IsObjectNoCameraCol(objectid));
    return 1;
}

CMD:objdefaultcamcol(playerid, params[])
{
    new disable;
    if (sscanf(params, "i", disable) || !(0 <= disable <= 1))
    {
        return SendUsageMessage(playerid, "/objdefaultcamcol [1: new objects have no camera collision, 0: they do] (now %d)", ObjPg_GetDefaultCameraCol());
    }
    ObjPg_SetDefaultCameraCol(bool:disable);
    SendClientMessageToAll(COLOUR_WHITE, EMBED_BLUE "[INFO] " EMBED_WHITE "%s set the default object camera collision: new objects %s camera collision.", ReturnPlayerName(playerid), disable ? "have no" : "have");
    return 1;
}

CMD:objattach(playerid, params[])
{
    new objectid, kind[8], targetid, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, sync;
    if (sscanf(params, "is[8]iF(0.0)F(0.0)F(0.0)F(0.0)F(0.0)F(0.0)I(1)", objectid, kind, targetid, x, y, z, rx, ry, rz, sync))
    {
        return SendUsageMessage(playerid, "/objattach [object id] [vehicle/object/player] [target id] [x y z] [rx ry rz] [sync rotation 1/0]");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    if (!ObjPg_IsCoord(x) || !ObjPg_IsCoord(y) || !ObjPg_IsCoord(z) || !ObjPg_IsCoord(rx) || !ObjPg_IsCoord(ry) || !ObjPg_IsCoord(rz))
    {
        return SendErrorMessage(playerid, "Offsets and angles must be between -%.0f and %.0f.", OBJPG_MAX_COORD, OBJPG_MAX_COORD);
    }
    new bool:ok;
    if (!strcmp(kind, "vehicle", true))
    {
        if (!IsValidVehicle(targetid))
        {
            return SendErrorMessage(playerid, "Vehicle %d doesn't exist.", targetid);
        }
        ok = AttachObjectToVehicle(objectid, targetid, x, y, z, rx, ry, rz);
    }
    else if (!strcmp(kind, "object", true))
    {
        if (targetid == objectid)
        {
            return SendErrorMessage(playerid, "Attach it to another one of your objects.");
        }
        if (!ObjPg_RequireObject(playerid, targetid)) return 1;
        ok = AttachObjectToObject(objectid, targetid, x, y, z, rx, ry, rz, sync != 0);
    }
    else if (!strcmp(kind, "player", true))
    {
        if (!IsPlayerConnected(targetid))
        {
            return SendErrorMessage(playerid, "Player %d isn't connected.", targetid);
        }
        ok = AttachObjectToPlayer(objectid, targetid, x, y, z, rx, ry, rz);
    }
    else
    {
        return SendErrorMessage(playerid, "Attach to a vehicle, an object or a player.");
    }
    SendSuccessMessage(playerid, "Object %d attached to %s %d: %d. /objattachinfo %d", objectid, kind, targetid, ok, objectid);
    return 1;
}

CMD:objattachinfo(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/objattachinfo [object id]");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    new vehicleid, parent_object, parent_player, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz;
    GetObjectAttachedData(objectid, vehicleid, parent_object, parent_player);
    GetObjectAttachedOffset(objectid, x, y, z, rx, ry, rz);
    SendInfoMessage(playerid, "Object %d attached to vehicle %d, object %d, player %d (65535: none), sync rotation %d", objectid, vehicleid, parent_object, parent_player, GetObjectSyncRotation(objectid));
    SendInfoMessage(playerid, "Offset %.2f, %.2f, %.2f, rotation %.2f, %.2f, %.2f", x, y, z, rx, ry, rz);
    return 1;
}

CMD:objedit(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/objedit [object id]");
    }
    if (!ObjPg_RequireObject(playerid, objectid)) return 1;
    if (!BeginObjectEditing(playerid, objectid))
    {
        return SendErrorMessage(playerid, "BeginObjectEditing failed.");
    }
    SendSuccessMessage(playerid, "Editing object %d. Save to keep the new position, ESC to cancel.", objectid);
    return 1;
}

CMD:objselect(playerid, params[])
{
    if (!BeginObjectSelecting(playerid))
    {
        return SendErrorMessage(playerid, "BeginObjectSelecting failed.");
    }
    SendSuccessMessage(playerid, "Click an object. Your own ones start editing; ESC stops.");
    return 1;
}

CMD:objendedit(playerid, params[])
{
    SendInfoMessage(playerid, "EndObjectEditing: %d", EndObjectEditing(playerid));
    return 1;
}

CMD:objcleanup(playerid, params[])
{
    ObjPg_ReleaseAll(playerid);
    SendSuccessMessage(playerid, "Your objects, player objects and attached objects were removed.");
    return 1;
}
