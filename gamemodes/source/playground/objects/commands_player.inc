/*
    !        neufox's OMP Test Bench: Object Commands (player objects)
    *        Created by itsneufox

    ?        Description:
             Player objects (CreatePlayerObject): only you see them. Each
             command only acts on the player objects you made (/pobjlist).
*/

CMD:pobjcreate(playerid, params[])
{
    new modelid, Float:draw_distance;
    if (sscanf(params, "I(1271)F(0.0)", modelid, draw_distance))
    {
        return SendUsageMessage(playerid, "/pobjcreate [model] [draw distance]");
    }
    if (!ObjPg_IsModel(modelid))
    {
        return SendErrorMessage(playerid, "Model must be between %d and %d.", OBJPG_MIN_MODEL, OBJPG_MAX_MODEL);
    }
    if (!(0.0 <= draw_distance <= OBJPG_MAX_DRAW_DISTANCE))
    {
        return SendErrorMessage(playerid, "Draw distance must be between 0 and %.0f (0 is the default).", OBJPG_MAX_DRAW_DISTANCE);
    }
    if (ObjPg_CountPlayerObjects(playerid) >= OBJPG_MAX_PLAYER_OBJECTS)
    {
        return SendErrorMessage(playerid, "You already have %d player objects. /pobjdestroy one or /objcleanup.", OBJPG_MAX_PLAYER_OBJECTS);
    }
    new Float:x, Float:y, Float:z;
    ObjPg_GetSpawnPos(playerid, x, y, z);
    new const objectid = ObjPg_CreatePlayerObject(playerid, modelid, x, y, z, draw_distance);
    if (objectid == INVALID_OBJECT_ID)
    {
        return SendErrorMessage(playerid, "CreatePlayerObject returned INVALID_OBJECT_ID (pool full, or open.mp has no such player).");
    }
    SendSuccessMessage(playerid, "Player object %d (model %d) created next to you. /pobjinfo %d", objectid, modelid, objectid);
    return 1;
}

CMD:pobjdestroy(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/pobjdestroy [object id]");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    ObjPg_DestroyPlayerObject(playerid, objectid);
    SendSuccessMessage(playerid, "Player object %d destroyed (IsValidPlayerObject: %d).", objectid, IsValidPlayerObject(playerid, objectid));
    return 1;
}

CMD:pobjlist(playerid, params[])
{
    new const count = ObjPg_CountPlayerObjects(playerid);
    if (count == 0)
    {
        return SendInfoMessage(playerid, "You have no player objects. /pobjcreate makes one.");
    }
    SendInfoMessage(playerid, "Your player objects (%d of %d):", count, OBJPG_MAX_PLAYER_OBJECTS);
    for (new slot; slot < OBJPG_MAX_PLAYER_OBJECTS; slot++)
    {
        new const objectid = ObjPg_GetPlayerObject(playerid, slot);
        if (objectid != INVALID_OBJECT_ID)
        {
            SendInfoMessage(playerid, "  Player object %d: model %d, valid %d", objectid, GetPlayerObjectModel(playerid, objectid), IsValidPlayerObject(playerid, objectid));
        }
    }
    return 1;
}

CMD:pobjinfo(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/pobjinfo [object id]");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    new Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz;
    GetPlayerObjectPos(playerid, objectid, x, y, z);
    GetPlayerObjectRot(playerid, objectid, rx, ry, rz);
    SendInfoMessage(playerid, "Player object %d: valid %d, model %d, type %d (1 global, 2 player)", objectid, IsValidPlayerObject(playerid, objectid), GetPlayerObjectModel(playerid, objectid), GetObjectType(playerid, objectid));
    SendInfoMessage(playerid, "Position %.2f, %.2f, %.2f, rotation %.2f, %.2f, %.2f", x, y, z, rx, ry, rz);
    SendInfoMessage(playerid, "Draw distance %.2f, no camera collision %d, moving %d", GetPlayerObjectDrawDistance(playerid, objectid), IsPlayerObjectNoCameraCol(playerid, objectid), IsPlayerObjectMoving(playerid, objectid));
    return 1;
}

CMD:pobjpos(playerid, params[])
{
    new objectid, Float:x, Float:y, Float:z;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/pobjpos [object id] [x y z] (no position: show it)");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    if (sscanf(params, "{i}fff", x, y, z))
    {
        GetPlayerObjectPos(playerid, objectid, x, y, z);
        return SendInfoMessage(playerid, "Player object %d is at %.2f, %.2f, %.2f.", objectid, x, y, z);
    }
    if (!ObjPg_IsCoord(x) || !ObjPg_IsCoord(y) || !ObjPg_IsCoord(z))
    {
        return SendErrorMessage(playerid, "Coordinates must be between -%.0f and %.0f.", OBJPG_MAX_COORD, OBJPG_MAX_COORD);
    }
    SetPlayerObjectPos(playerid, objectid, x, y, z);
    SendSuccessMessage(playerid, "Player object %d moved to %.2f, %.2f, %.2f.", objectid, x, y, z);
    return 1;
}

CMD:pobjrot(playerid, params[])
{
    new objectid, Float:rx, Float:ry, Float:rz;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/pobjrot [object id] [rx ry rz] (no rotation: show it)");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    if (sscanf(params, "{i}fff", rx, ry, rz))
    {
        GetPlayerObjectRot(playerid, objectid, rx, ry, rz);
        return SendInfoMessage(playerid, "Player object %d rotation: %.2f, %.2f, %.2f.", objectid, rx, ry, rz);
    }
    if (!ObjPg_IsCoord(rx) || !ObjPg_IsCoord(ry) || !ObjPg_IsCoord(rz))
    {
        return SendErrorMessage(playerid, "Angles must be between -%.0f and %.0f.", OBJPG_MAX_COORD, OBJPG_MAX_COORD);
    }
    SetPlayerObjectRot(playerid, objectid, rx, ry, rz);
    SendSuccessMessage(playerid, "Player object %d rotated to %.2f, %.2f, %.2f.", objectid, rx, ry, rz);
    return 1;
}

CMD:pobjmove(playerid, params[])
{
    new objectid, Float:dx, Float:dy, Float:dz, Float:speed, Float:rx, Float:ry, Float:rz;
    if (sscanf(params, "iffffF(-1000.0)F(-1000.0)F(-1000.0)", objectid, dx, dy, dz, speed, rx, ry, rz))
    {
        return SendUsageMessage(playerid, "/pobjmove [object id] [dx dy dz] [speed] [rx ry rz] (moves by dx/dy/dz from where it is)");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    if (!(0.0 < speed <= OBJPG_MAX_SPEED))
    {
        return SendErrorMessage(playerid, "Speed must be above 0 and at most %.0f.", OBJPG_MAX_SPEED);
    }
    new Float:x, Float:y, Float:z;
    GetPlayerObjectPos(playerid, objectid, x, y, z);
    x += dx;
    y += dy;
    z += dz;
    if (!ObjPg_IsCoord(x) || !ObjPg_IsCoord(y) || !ObjPg_IsCoord(z) || !ObjPg_IsCoord(rx) || !ObjPg_IsCoord(ry) || !ObjPg_IsCoord(rz))
    {
        return SendErrorMessage(playerid, "Target and angles must be between -%.0f and %.0f.", OBJPG_MAX_COORD, OBJPG_MAX_COORD);
    }
    new const time = MovePlayerObject(playerid, objectid, x, y, z, speed, rx, ry, rz);
    SendSuccessMessage(playerid, "Player object %d moving to %.2f, %.2f, %.2f (MovePlayerObject: %d ms).", objectid, x, y, z, time);
    return 1;
}

CMD:pobjstop(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/pobjstop [object id]");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    StopPlayerObject(playerid, objectid);
    SendSuccessMessage(playerid, "Player object %d stopped (IsPlayerObjectMoving: %d).", objectid, IsPlayerObjectMoving(playerid, objectid));
    return 1;
}

CMD:pobjmoveinfo(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/pobjmoveinfo [object id]");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    new Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz;
    GetPlayerObjectMovingTargetPos(playerid, objectid, x, y, z);
    GetPlayerObjectMovingTargetRot(playerid, objectid, rx, ry, rz);
    SendInfoMessage(playerid, "Player object %d: moving %d, speed %.2f", objectid, IsPlayerObjectMoving(playerid, objectid), GetPlayerObjectMoveSpeed(playerid, objectid));
    SendInfoMessage(playerid, "Target %.2f, %.2f, %.2f, target rotation %.2f, %.2f, %.2f", x, y, z, rx, ry, rz);
    return 1;
}

CMD:pobjmaterial(playerid, params[])
{
    new objectid, slot, modelid, txd[32], texture[32], colour;
    if (sscanf(params, "iiis[32]s[32]X(0)", objectid, slot, modelid, txd, texture, colour))
    {
        return SendUsageMessage(playerid, "/pobjmaterial [object id] [slot 0-15] [model] [txd] [texture] [ARGB colour, hex]");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    if (!ObjPg_IsMaterialSlot(slot))
    {
        return SendErrorMessage(playerid, "Material slot must be between 0 and %d.", MAX_OBJECT_MATERIAL_SLOTS - 1);
    }
    if (!ObjPg_IsModel(modelid))
    {
        return SendErrorMessage(playerid, "Model must be between %d and %d.", OBJPG_MIN_MODEL, OBJPG_MAX_MODEL);
    }
    new const bool:ok = SetPlayerObjectMaterial(playerid, objectid, slot, modelid, txd, texture, colour);
    SendSuccessMessage(playerid, "SetPlayerObjectMaterial(%d, %d, %d, \"%s\", \"%s\", 0x%08x): %d", objectid, slot, modelid, txd, texture, colour, ok);
    return 1;
}

CMD:pobjtext(playerid, params[])
{
    new objectid, slot, text[64];
    if (sscanf(params, "iis[64]", objectid, slot, text))
    {
        return SendUsageMessage(playerid, "/pobjtext [object id] [slot 0-15] [text]");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    if (!ObjPg_IsMaterialSlot(slot))
    {
        return SendErrorMessage(playerid, "Material slot must be between 0 and %d.", MAX_OBJECT_MATERIAL_SLOTS - 1);
    }
    // The text is a format string in open.mp, so the player's text goes in as an argument.
    new const bool:ok = SetPlayerObjectMaterialText(playerid, objectid, "%s", slot, OBJECT_MATERIAL_SIZE_256x128, "Arial", 24, true, 0xFFFFFFFF, 0xFF000000, OBJECT_MATERIAL_TEXT_ALIGN_CENTRE, text);
    SendSuccessMessage(playerid, "SetPlayerObjectMaterialText on player object %d slot %d: %d", objectid, slot, ok);
    return 1;
}

CMD:pobjslot(playerid, params[])
{
    new objectid, slot;
    if (sscanf(params, "ii", objectid, slot))
    {
        return SendUsageMessage(playerid, "/pobjslot [object id] [slot 0-15]");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    if (!ObjPg_IsMaterialSlot(slot))
    {
        return SendErrorMessage(playerid, "Material slot must be between 0 and %d.", MAX_OBJECT_MATERIAL_SLOTS - 1);
    }
    new const usage = IsPlayerObjectMaterialSlotUsed(playerid, objectid, slot);
    SendInfoMessage(playerid, "Player object %d slot %d: %s (%d)", objectid, slot, ObjPg_SlotUsageName(usage), usage);
    // open.mp reports 1 for a material and for a text, so both readings are shown.
    if (usage != 0)
    {
        new modelid, txd[32], texture[32], colour;
        GetPlayerObjectMaterial(playerid, objectid, slot, modelid, txd, sizeof(txd), texture, sizeof(texture), colour);
        SendInfoMessage(playerid, "Model %d, txd \"%s\", texture \"%s\", colour 0x%08x", modelid, txd, texture, colour);
        new text[64], OBJECT_MATERIAL_SIZE:size, font[32], font_size, bool:bold, background, OBJECT_MATERIAL_TEXT_ALIGN:align;
        GetPlayerObjectMaterialText(playerid, objectid, slot, text, sizeof(text), size, font, sizeof(font), font_size, bold, colour, background, align);
        SendInfoMessage(playerid, "Text \"%s\", size %d, font \"%s\" %d, bold %d, colour 0x%08x, background 0x%08x, align %d", text, _:size, font, font_size, bold, colour, background, _:align);
    }
    return 1;
}

CMD:pobjnocamcol(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/pobjnocamcol [object id] (only works past 3000 units from the map centre)");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    new const bool:ok = ObjPg_NativeSetPlayerObjNoCamCol(playerid, objectid);
    SendSuccessMessage(playerid, "SetPlayerObjectNoCameraCol(%d): %d, IsPlayerObjectNoCameraCol: %d", objectid, ok, IsPlayerObjectNoCameraCol(playerid, objectid));
    return 1;
}

CMD:pobjattach(playerid, params[])
{
    new objectid, kind[8], targetid, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, sync;
    if (sscanf(params, "is[8]iF(0.0)F(0.0)F(0.0)F(0.0)F(0.0)F(0.0)I(1)", objectid, kind, targetid, x, y, z, rx, ry, rz, sync))
    {
        return SendUsageMessage(playerid, "/pobjattach [object id] [vehicle/object/player] [target id] [x y z] [rx ry rz] [sync rotation 1/0]");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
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
        ok = AttachPlayerObjectToVehicle(playerid, objectid, targetid, x, y, z, rx, ry, rz);
    }
    else if (!strcmp(kind, "object", true))
    {
        if (targetid == objectid)
        {
            return SendErrorMessage(playerid, "Attach it to another one of your player objects.");
        }
        if (!ObjPg_RequirePlayerObject(playerid, targetid)) return 1;
        ok = AttachPlayerObjectToObject(playerid, objectid, targetid, x, y, z, rx, ry, rz, sync != 0);
    }
    else if (!strcmp(kind, "player", true))
    {
        if (!IsPlayerConnected(targetid))
        {
            return SendErrorMessage(playerid, "Player %d isn't connected.", targetid);
        }
        ok = AttachPlayerObjectToPlayer(playerid, objectid, targetid, x, y, z, rx, ry, rz);
    }
    else
    {
        return SendErrorMessage(playerid, "Attach to a vehicle, a player object or a player.");
    }
    SendSuccessMessage(playerid, "Player object %d attached to %s %d: %d. /pobjattachinfo %d", objectid, kind, targetid, ok, objectid);
    return 1;
}

CMD:pobjattachinfo(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/pobjattachinfo [object id]");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    new vehicleid, parent_object, parent_player, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz;
    GetPlayerObjectAttachedData(playerid, objectid, vehicleid, parent_object, parent_player);
    GetPlayerObjectAttachedOffset(playerid, objectid, x, y, z, rx, ry, rz);
    SendInfoMessage(playerid, "Player object %d attached to vehicle %d, object %d, player %d (65535: none), sync rotation %d", objectid, vehicleid, parent_object, parent_player, GetPlayerObjectSyncRotation(playerid, objectid));
    SendInfoMessage(playerid, "Offset %.2f, %.2f, %.2f, rotation %.2f, %.2f, %.2f", x, y, z, rx, ry, rz);
    return 1;
}

CMD:pobjedit(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid))
    {
        return SendUsageMessage(playerid, "/pobjedit [object id]");
    }
    if (!ObjPg_RequirePlayerObject(playerid, objectid)) return 1;
    if (!BeginPlayerObjectEditing(playerid, objectid))
    {
        return SendErrorMessage(playerid, "BeginPlayerObjectEditing failed.");
    }
    SendSuccessMessage(playerid, "Editing player object %d. Save to keep the new position, ESC to cancel.", objectid);
    return 1;
}

CMD:pobjsurfing(playerid, params[])
{
    SendInfoMessage(playerid, "Surfing player object: %d, camera on player object: %d (65535: none; needs EnablePlayerCameraTarget)", GetPlayerSurfingPlayerObjectID(playerid), ObjPg_NativeGetCameraTargetPObj(playerid));
    return 1;
}
