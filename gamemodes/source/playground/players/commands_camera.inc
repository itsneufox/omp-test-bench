/*
    !        neufox's OMP Test Bench: Players Commands (camera and spectating)
    *        Created by itsneufox

    ?        Description:
             Your camera: position, look-at, moving it, attaching it to an
             object, widescreen, camera targets, spectating, last shot.
             /mycambehind (or /playerreset) puts the camera back.
*/

CMD:mycampos(playerid, params[])
{
    new Float:x, Float:y, Float:z;
    if (sscanf(params, "fff", x, y, z))
    {
        // No position: 10 m above you.
        GetPlayerPos(playerid, x, y, z);
        z += 10.0;
    }
    new const bool:pos = SetPlayerCameraPos(playerid, x, y, z);
    GetPlayerPos(playerid, x, y, z);
    new const bool:look = SetPlayerCameraLookAt(playerid, x, y, z, CAMERA_CUT);
    SendSuccessMessage(playerid, "SetPlayerCameraPos returned %d, SetPlayerCameraLookAt (at you) returned %d. /mycambehind puts it back.", _:pos, _:look);
    return 1;
}

CMD:mycamlookat(playerid, params[])
{
    new Float:x, Float:y, Float:z, bool:move;
    if (sscanf(params, "fffL(0)", x, y, z, move))
    {
        return SendUsageMessage(playerid, "/mycamlookat [x] [y] [z] [smooth 1 or 0]");
    }
    new const bool:result = SetPlayerCameraLookAt(playerid, x, y, z, move ? CAMERA_MOVE : CAMERA_CUT);
    SendSuccessMessage(playerid, "SetPlayerCameraLookAt returned %d.", _:result);
    return 1;
}

CMD:mycambehind(playerid, params[])
{
    new const bool:result = SetCameraBehindPlayer(playerid);
    SendSuccessMessage(playerid, "SetCameraBehindPlayer returned %d.", _:result);
    return 1;
}

CMD:mycammove(playerid, params[])
{
    new time;
    if (sscanf(params, "I(5000)", time) || !(100 <= time <= 60000))
    {
        return SendUsageMessage(playerid, "/mycammove [ms 100-60000] (flies the camera from above you to the side)");
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    new const bool:pos = InterpolateCameraPos(playerid, x, y, z + 30.0, x + 20.0, y + 20.0, z + 5.0, time, CAMERA_MOVE);
    new const bool:look = InterpolateCameraLookAt(playerid, x + 5.0, y, z, x, y, z, time, CAMERA_MOVE);
    SendSuccessMessage(playerid, "InterpolateCameraPos returned %d, InterpolateCameraLookAt returned %d. /mycambehind puts it back.", _:pos, _:look);
    return 1;
}

CMD:mycamobject(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid) || objectid < 0)
    {
        return SendUsageMessage(playerid, "/mycamobject [object ID] (/createobject makes one)");
    }
    new const bool:result = AttachCameraToObject(playerid, objectid);
    SendSuccessMessage(playerid, "AttachCameraToObject(%d) returned %d. /mycambehind puts it back.", objectid, _:result);
    return 1;
}

CMD:mycamplayerobject(playerid, params[])
{
    new objectid;
    if (sscanf(params, "i", objectid) || objectid < 0)
    {
        return SendUsageMessage(playerid, "/mycamplayerobject [player object ID]");
    }
    new const bool:result = AttachCameraToPlayerObject(playerid, objectid);
    SendSuccessMessage(playerid, "AttachCameraToPlayerObject(%d) returned %d. /mycambehind puts it back.", objectid, _:result);
    return 1;
}

CMD:mycaminfo(playerid, params[])
{
    new Float:x, Float:y, Float:z, Float:fx, Float:fy, Float:fz;
    GetPlayerCameraPos(playerid, x, y, z);
    GetPlayerCameraFrontVector(playerid, fx, fy, fz);
    SendInfoMessage(playerid, "GetPlayerCameraPos: %.2f, %.2f, %.2f. GetPlayerCameraFrontVector: %.2f, %.2f, %.2f.", x, y, z, fx, fy, fz);
    SendInfoMessage(playerid, "GetPlayerCameraMode: %d, GetPlayerCameraAspectRatio: %.4f, GetPlayerCameraZoom: %.2f, IsPlayerWidescreenToggled: %d.", _:GetPlayerCameraMode(playerid), GetPlayerCameraAspectRatio(playerid), GetPlayerCameraZoom(playerid), _:IsPlayerWidescreenToggled(playerid));
    SendInfoMessage(playerid, "IsPlayerCameraTargetEnabled: %d. Looking at player %d, actor %d, object %d, vehicle %d.", _:IsPlayerCameraTargetEnabled(playerid), GetPlayerCameraTargetPlayer(playerid), GetPlayerCameraTargetActor(playerid), GetPlayerCameraTargetObject(playerid), GetPlayerCameraTargetVehicle(playerid));
    return 1;
}

CMD:mycamtarget(playerid, params[])
{
    new bool:enable;
    if (sscanf(params, "l", enable))
    {
        return SendUsageMessage(playerid, "/mycamtarget [1 or 0] (lets /mycaminfo see what you look at)");
    }
    new const bool:result = EnablePlayerCameraTarget(playerid, enable);
    SendSuccessMessage(playerid, "EnablePlayerCameraTarget(%d) returned %d.", _:enable, _:result);
    return 1;
}

CMD:mywidescreen(playerid, params[])
{
    new bool:wide;
    if (sscanf(params, "l", wide))
    {
        return SendUsageMessage(playerid, "/mywidescreen [1 or 0]");
    }
    new const bool:result = TogglePlayerWidescreen(playerid, wide);
    SendSuccessMessage(playerid, "TogglePlayerWidescreen(%d) returned %d.", _:wide, _:result);
    return 1;
}

CMD:myspectate(playerid, params[])
{
    new what[8], id;
    if (sscanf(params, "s[8]I(-1)", what, id))
    {
        return SendUsageMessage(playerid, "/myspectate player [id], /myspectate vehicle [id] or /myspectate off");
    }
    if (!strcmp(what, "off", true))
    {
        new const bool:result = TogglePlayerSpectating(playerid, false);
        return SendSuccessMessage(playerid, "TogglePlayerSpectating(0) returned %d (you respawn).", _:result);
    }
    if (!strcmp(what, "player", true))
    {
        if (id == playerid || !IsPlayerConnected(id))
        {
            return SendErrorMessage(playerid, "Pick another player who's online.");
        }
        new const bool:toggle = TogglePlayerSpectating(playerid, true);
        new const bool:result = PlayerSpectatePlayer(playerid, id, SPECTATE_MODE_NORMAL);
        return SendSuccessMessage(playerid, "TogglePlayerSpectating returned %d, PlayerSpectatePlayer(%d) returned %d. /myspectate off stops.", _:toggle, id, _:result);
    }
    if (!strcmp(what, "vehicle", true))
    {
        if (!IsValidVehicle(id))
        {
            return SendErrorMessage(playerid, "There's no vehicle %d.", id);
        }
        new const bool:toggle = TogglePlayerSpectating(playerid, true);
        new const bool:result = PlayerSpectateVehicle(playerid, id, SPECTATE_MODE_NORMAL);
        return SendSuccessMessage(playerid, "TogglePlayerSpectating returned %d, PlayerSpectateVehicle(%d) returned %d. /myspectate off stops.", _:toggle, id, _:result);
    }
    return SendUsageMessage(playerid, "/myspectate player [id], /myspectate vehicle [id] or /myspectate off");
}

CMD:myspectateinfo(playerid, params[])
{
    SendInfoMessage(playerid, "GetPlayerSpectateType: %d (0 none, 1 vehicle, 2 player), GetPlayerSpectateID: %d.", GetPlayerSpectateType(playerid), GetPlayerSpectateID(playerid));
    return 1;
}

CMD:mylastshot(playerid, params[])
{
    new Float:ox, Float:oy, Float:oz, Float:hx, Float:hy, Float:hz;
    new const bool:result = GetPlayerLastShotVectors(playerid, ox, oy, oz, hx, hy, hz);
    SendInfoMessage(playerid, "GetPlayerLastShotVectors returned %d: from %.2f, %.2f, %.2f to %.2f, %.2f, %.2f.", _:result, ox, oy, oz, hx, hy, hz);
    return 1;
}
