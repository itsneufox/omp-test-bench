/*
    !        neufox's OMP Test Bench: Object Commands (attached objects)
    *        Created by itsneufox

    ?        Description:
             Objects attached to your own body (SetPlayerAttachedObject,
             slots 0-9). /attobjremove and /objcleanup only remove the slots
             you set with /attobj.
*/

CMD:attobj(playerid, params[])
{
    new slot, modelid, bone, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, Float:sx, Float:sy, Float:sz, colour1, colour2;
    if (sscanf(params, "iiiF(0.0)F(0.0)F(0.0)F(0.0)F(0.0)F(0.0)F(1.0)F(1.0)F(1.0)X(0)X(0)", slot, modelid, bone, x, y, z, rx, ry, rz, sx, sy, sz, colour1, colour2))
    {
        return SendUsageMessage(playerid, "/attobj [slot 0-9] [model] [bone 1-18] [x y z] [rx ry rz] [sx sy sz] [colour1] [colour2]");
    }
    if (!ObjPg_IsAttachedSlot(slot))
    {
        return SendErrorMessage(playerid, "Slot must be between 0 and %d.", MAX_PLAYER_ATTACHED_OBJECTS - 1);
    }
    if (!ObjPg_IsModel(modelid))
    {
        return SendErrorMessage(playerid, "Model must be between %d and %d.", OBJPG_MIN_MODEL, OBJPG_MAX_MODEL);
    }
    if (!(1 <= bone <= 18))
    {
        return SendErrorMessage(playerid, "Bone must be between 1 and 18.");
    }
    if (!ObjPg_IsCoord(x) || !ObjPg_IsCoord(y) || !ObjPg_IsCoord(z) || !ObjPg_IsCoord(rx) || !ObjPg_IsCoord(ry) || !ObjPg_IsCoord(rz)
        || !(-100.0 <= sx <= 100.0) || !(-100.0 <= sy <= 100.0) || !(-100.0 <= sz <= 100.0))
    {
        return SendErrorMessage(playerid, "Offsets/angles must be within %.0f and scales within 100.", OBJPG_MAX_COORD);
    }
    if (IsPlayerAttachedObjectSlotUsed(playerid, slot) && !ObjPg_OwnsAttached(playerid, slot))
    {
        return SendErrorMessage(playerid, "Slot %d is used by something else. Pick another slot.", slot);
    }
    if (!ObjPg_SetAttached(playerid, slot, modelid, bone, x, y, z, rx, ry, rz, sx, sy, sz, colour1, colour2))
    {
        return SendErrorMessage(playerid, "SetPlayerAttachedObject failed.");
    }
    SendSuccessMessage(playerid, "Model %d attached to bone %d in slot %d. /attobjedit %d to move it.", modelid, bone, slot, slot);
    return 1;
}

CMD:attobjremove(playerid, params[])
{
    new slot;
    if (sscanf(params, "i", slot))
    {
        return SendUsageMessage(playerid, "/attobjremove [slot 0-9]");
    }
    if (!ObjPg_OwnsAttached(playerid, slot))
    {
        return SendErrorMessage(playerid, "You didn't set slot %d with /attobj.", slot);
    }
    ObjPg_RemoveAttached(playerid, slot);
    SendSuccessMessage(playerid, "Slot %d removed (IsPlayerAttachedObjectSlotUsed: %d).", slot, IsPlayerAttachedObjectSlotUsed(playerid, slot));
    return 1;
}

CMD:attobjinfo(playerid, params[])
{
    new slot;
    if (sscanf(params, "i", slot) || !ObjPg_IsAttachedSlot(slot))
    {
        return SendUsageMessage(playerid, "/attobjinfo [slot 0-9]");
    }
    if (!IsPlayerAttachedObjectSlotUsed(playerid, slot))
    {
        return SendInfoMessage(playerid, "Slot %d is empty.", slot);
    }
    new modelid, bone, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, Float:sx, Float:sy, Float:sz, colour1, colour2;
    GetPlayerAttachedObject(playerid, slot, modelid, bone, x, y, z, rx, ry, rz, sx, sy, sz, colour1, colour2);
    SendInfoMessage(playerid, "Slot %d: model %d, bone %d, colours 0x%08x 0x%08x", slot, modelid, bone, colour1, colour2);
    SendInfoMessage(playerid, "Offset %.2f, %.2f, %.2f, rotation %.2f, %.2f, %.2f, scale %.2f, %.2f, %.2f", x, y, z, rx, ry, rz, sx, sy, sz);
    return 1;
}

CMD:attobjedit(playerid, params[])
{
    new slot;
    if (sscanf(params, "i", slot))
    {
        return SendUsageMessage(playerid, "/attobjedit [slot 0-9]");
    }
    if (!ObjPg_OwnsAttached(playerid, slot))
    {
        return SendErrorMessage(playerid, "You didn't set slot %d with /attobj.", slot);
    }
    if (!EditAttachedObject(playerid, slot))
    {
        return SendErrorMessage(playerid, "EditAttachedObject failed.");
    }
    SendSuccessMessage(playerid, "Editing slot %d. Save to keep it, ESC to cancel.", slot);
    return 1;
}
