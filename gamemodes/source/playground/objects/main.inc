/*
    !        neufox's OMP Test Bench: Objects Playground
    *        Created by itsneufox

    ?        Description:
             Every open.mp global and player object natives as something you can try in game.
             /objhelp lists the commands. They live in the commands_ files.
*/
// ==============================================================================================================================================================
#include "source/playground/objects/api"

#include <pp_hooks>

#include "source/playground/objects/commands_global"
#include "source/playground/objects/commands_player"
#include "source/playground/objects/commands_attached"
#include "source/playground/objects/commands_models"
#include "source/playground/objects/help"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerConnect(playerid)
{
    ObjPg_ResetPlayer(playerid);
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    ObjPg_ReleaseAll(playerid);
    ObjPg_ResetPlayer(playerid);
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    ObjPg_ReleaseAll(playerid);
    return 0;
}

// /objedit and /pobjedit: the client moved the object. Global objects don't
// move on the server by themselves, so the final position is applied here
// (and a cancel puts the client's copy back where the server has it).
hook OnPlayerEditObject(playerid, playerobject, objectid, EDIT_RESPONSE:response, Float:fX, Float:fY, Float:fZ, Float:fRotX, Float:fRotY, Float:fRotZ)
{
    if (playerobject)
    {
        if (!ObjPg_OwnsPlayerObject(playerid, objectid))
        {
            return 0;
        }
        if (response == EDIT_RESPONSE_FINAL)
        {
            SetPlayerObjectPos(playerid, objectid, fX, fY, fZ);
            SetPlayerObjectRot(playerid, objectid, fRotX, fRotY, fRotZ);
            SendSuccessMessage(playerid, "Player object %d saved at %.2f, %.2f, %.2f.", objectid, fX, fY, fZ);
        }
        else if (response == EDIT_RESPONSE_CANCEL)
        {
            new Float:x, Float:y, Float:z;
            GetPlayerObjectPos(playerid, objectid, x, y, z);
            SetPlayerObjectPos(playerid, objectid, x, y, z);
            SendInfoMessage(playerid, "Editing player object %d cancelled.", objectid);
        }
        return 0;
    }
    if (!ObjPg_OwnsObject(playerid, objectid))
    {
        return 0;
    }
    if (response == EDIT_RESPONSE_FINAL)
    {
        SetObjectPos(objectid, fX, fY, fZ);
        SetObjectRot(objectid, fRotX, fRotY, fRotZ);
        SendSuccessMessage(playerid, "Object %d saved at %.2f, %.2f, %.2f.", objectid, fX, fY, fZ);
    }
    else if (response == EDIT_RESPONSE_CANCEL)
    {
        new Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz;
        GetObjectPos(objectid, x, y, z);
        GetObjectRot(objectid, rx, ry, rz);
        SetObjectPos(objectid, x, y, z);
        SetObjectRot(objectid, rx, ry, rz);
        SendInfoMessage(playerid, "Editing object %d cancelled.", objectid);
    }
    return 0;
}

// /objselect: clicking one of your own objects starts editing it.
hook OnPlayerSelectObject(playerid, SELECT_OBJECT:type, objectid, modelid, Float:fX, Float:fY, Float:fZ)
{
    SendInfoMessage(playerid, "Selected %s object %d (model %d) at %.2f, %.2f, %.2f.", type == SELECT_OBJECT_PLAYER_OBJECT ? "player" : "global", objectid, modelid, fX, fY, fZ);
    if (type == SELECT_OBJECT_GLOBAL_OBJECT && ObjPg_OwnsObject(playerid, objectid))
    {
        BeginObjectEditing(playerid, objectid);
    }
    else if (type == SELECT_OBJECT_PLAYER_OBJECT && ObjPg_OwnsPlayerObject(playerid, objectid))
    {
        BeginPlayerObjectEditing(playerid, objectid);
    }
    else
    {
        EndObjectEditing(playerid);
        SendInfoMessage(playerid, "That isn't one of your objects, so it can't be edited.");
    }
    return 0;
}

// /attobjedit: apply the edit to the slot (or put the old one back on cancel).
hook OnPlayerEditAttachedObject(playerid, EDIT_RESPONSE:response, index, modelid, boneid, Float:fOffsetX, Float:fOffsetY, Float:fOffsetZ, Float:fRotX, Float:fRotY, Float:fRotZ, Float:fScaleX, Float:fScaleY, Float:fScaleZ)
{
    if (!ObjPg_OwnsAttached(playerid, index))
    {
        return 0;
    }
    if (response == EDIT_RESPONSE_FINAL)
    {
        new model, bone, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, Float:sx, Float:sy, Float:sz, colour1, colour2;
        GetPlayerAttachedObject(playerid, index, model, bone, x, y, z, rx, ry, rz, sx, sy, sz, colour1, colour2);
        ObjPg_SetAttached(playerid, index, modelid, boneid, fOffsetX, fOffsetY, fOffsetZ, fRotX, fRotY, fRotZ, fScaleX, fScaleY, fScaleZ, colour1, colour2);
        SendSuccessMessage(playerid, "Attached object slot %d saved.", index);
    }
    else
    {
        new model, bone, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, Float:sx, Float:sy, Float:sz, colour1, colour2;
        GetPlayerAttachedObject(playerid, index, model, bone, x, y, z, rx, ry, rz, sx, sy, sz, colour1, colour2);
        ObjPg_SetAttached(playerid, index, model, bone, x, y, z, rx, ry, rz, sx, sy, sz, colour1, colour2);
        SendInfoMessage(playerid, "Editing attached object slot %d cancelled.", index);
    }
    return 0;
}

hook OnObjectMoved(objectid)
{
    new const owner = ObjPg_GetObjectOwner(objectid);
    if (owner != INVALID_PLAYER_ID)
    {
        SendInfoMessage(owner, "Object %d finished moving.", objectid);
    }
    return 0;
}

hook OnPlayerObjectMoved(playerid, objectid)
{
    if (ObjPg_OwnsPlayerObject(playerid, objectid))
    {
        SendInfoMessage(playerid, "Player object %d finished moving.", objectid);
    }
    return 0;
}
