/*
    !        neufox's OMP Test Bench: Players Commands (your world)
    *        Created by itsneufox

    ?        Description:
             Things only you see: wanted level, weather, time and clock, shop
             name, audio streams, explosions, sounds, world bounds, removed
             buildings, map icons, stunt bonus, crime reports and vehicle
             collisions.
*/

CMD:mywanted(playerid, params[])
{
    new level;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerWantedLevel: %d. Change it: /mywanted [0-6]", GetPlayerWantedLevel(playerid));
    }
    if (sscanf(params, "i", level) || !(0 <= level <= 6))
    {
        return SendUsageMessage(playerid, "/mywanted [0-6]");
    }
    new const bool:result = SetPlayerWantedLevel(playerid, level);
    SendSuccessMessage(playerid, "SetPlayerWantedLevel(%d) returned %d.", level, _:result);
    return 1;
}

CMD:myweather(playerid, params[])
{
    new weather;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerWeather: %d. Change it: /myweather [0-255]", GetPlayerWeather(playerid));
    }
    if (sscanf(params, "i", weather) || !(0 <= weather <= 255))
    {
        return SendUsageMessage(playerid, "/myweather [0-255] (0-20 are the real ones)");
    }
    new const bool:result = SetPlayerWeather(playerid, weather);
    SendSuccessMessage(playerid, "SetPlayerWeather(%d) returned %d (only you see it).", weather, _:result);
    return 1;
}

CMD:mytime(playerid, params[])
{
    new hour, minute;
    if (isnull(params))
    {
        GetPlayerTime(playerid, hour, minute);
        return SendInfoMessage(playerid, "GetPlayerTime: %02d:%02d. Change it: /mytime [hour] [minute]", hour, minute);
    }
    if (sscanf(params, "iI(0)", hour, minute) || !(0 <= hour <= 23) || !(0 <= minute <= 59))
    {
        return SendUsageMessage(playerid, "/mytime [0-23] [0-59] (the server clock sets it back every minute)");
    }
    new const bool:result = SetPlayerTime(playerid, hour, minute);
    SendSuccessMessage(playerid, "SetPlayerTime(%d, %d) returned %d.", hour, minute, _:result);
    return 1;
}

CMD:myclock(playerid, params[])
{
    new bool:show;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "PlayerHasClockEnabled: %d. Change it: /myclock [1 or 0]", _:PlayerHasClockEnabled(playerid));
    }
    if (sscanf(params, "l", show))
    {
        return SendUsageMessage(playerid, "/myclock [1 or 0]");
    }
    new const bool:result = TogglePlayerClock(playerid, show);
    SendSuccessMessage(playerid, "TogglePlayerClock(%d) returned %d.", _:show, _:result);
    return 1;
}

CMD:myshopname(playerid, params[])
{
    new name[32];
    if (sscanf(params, "s[32]", name))
    {
        return SendUsageMessage(playerid, "/myshopname [name] (FDPIZA, FDBURG, FDCHICK, AMMUN1, ... inside the matching interior)");
    }
    new const bool:result = SetPlayerShopName(playerid, name);
    SendSuccessMessage(playerid, "SetPlayerShopName(%s) returned %d.", name, _:result);
    return 1;
}

CMD:myaudio(playerid, params[])
{
    new url[128];
    if (sscanf(params, "s[128]", url) || strfind(url, "://") == -1)
    {
        return SendUsageMessage(playerid, "/myaudio [http(s):// url] (/mystopaudio stops it)");
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    new const bool:result = PlayAudioStreamForPlayer(playerid, url, x, y, z, 50.0, true);
    SendSuccessMessage(playerid, "PlayAudioStreamForPlayer returned %d (heard within 50 m of here).", _:result);
    return 1;
}

CMD:mystopaudio(playerid, params[])
{
    new const bool:result = StopAudioStreamForPlayer(playerid);
    SendSuccessMessage(playerid, "StopAudioStreamForPlayer returned %d.", _:result);
    return 1;
}

CMD:myexplosion(playerid, params[])
{
    new type, Float:radius;
    if (sscanf(params, "iF(5.0)", type, radius) || !(0 <= type <= 13) || !(0.0 <= radius <= 50.0))
    {
        return SendUsageMessage(playerid, "/myexplosion [type 0-13] [radius 0-50] (10 m in front of you, only you see it)");
    }
    new Float:x, Float:y, Float:z, Float:angle;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);
    x += 10.0 * floatsin(-angle, degrees);
    y += 10.0 * floatcos(-angle, degrees);
    new const bool:result = CreateExplosionForPlayer(playerid, x, y, z, type, radius);
    SendSuccessMessage(playerid, "CreateExplosionForPlayer(type %d, radius %.1f) returned %d.", type, radius, _:result);
    return 1;
}

CMD:mysound(playerid, params[])
{
    new sound;
    if (sscanf(params, "i", sound) || sound < 0)
    {
        return SendUsageMessage(playerid, "/mysound [sound id] (e.g. 1057 checkpoint, 1139 race start)");
    }
    new const bool:result = PlayerPlaySound(playerid, sound, 0.0, 0.0, 0.0);
    SendSuccessMessage(playerid, "PlayerPlaySound(%d) returned %d.", sound, _:result);
    return 1;
}

CMD:mybounds(playerid, params[])
{
    new Float:max_x, Float:min_x, Float:max_y, Float:min_y;
    if (isnull(params))
    {
        GetPlayerWorldBounds(playerid, max_x, min_x, max_y, min_y);
        return SendInfoMessage(playerid, "GetPlayerWorldBounds: x %.1f to %.1f, y %.1f to %.1f. Change: /mybounds [size] or /mybounds clear", min_x, max_x, min_y, max_y);
    }
    if (!strcmp(params, "clear", true))
    {
        new const bool:result = ClearPlayerWorldBounds(playerid);
        return SendSuccessMessage(playerid, "ClearPlayerWorldBounds returned %d.", _:result);
    }
    new Float:size;
    if (sscanf(params, "f", size) || !(5.0 <= size <= 20000.0))
    {
        return SendUsageMessage(playerid, "/mybounds [half size 5-20000] (a box around you) or /mybounds clear");
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    new const bool:result = SetPlayerWorldBounds(playerid, x + size, x - size, y + size, y - size);
    SendSuccessMessage(playerid, "SetPlayerWorldBounds (%.0f m around you) returned %d. /mybounds clear undoes it.", size, _:result);
    return 1;
}

CMD:myremovebuilding(playerid, params[])
{
    new model, Float:radius;
    if (sscanf(params, "iF(10.0)", model, radius) || model < -1 || model > 20000 || !(0.0 < radius <= 50.0))
    {
        return SendUsageMessage(playerid, "/myremovebuilding [model or -1 for all] [radius up to 50] (until you reconnect)");
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    new const bool:result = RemoveBuildingForPlayer(playerid, model, x, y, z, radius);
    SendSuccessMessage(playerid, "RemoveBuildingForPlayer returned %d. GetPlayerBuildingsRemoved: %d. They come back when you reconnect.", _:result, GetPlayerBuildingsRemoved(playerid));
    return 1;
}

CMD:mymapicon(playerid, params[])
{
    new iconid, marker, colour;
    if (sscanf(params, "iiX(0)", iconid, marker, colour) || !(0 <= iconid < PLAYERS_MAX_MAP_ICONS) || !(0 <= marker <= 63))
    {
        return SendUsageMessage(playerid, "/mymapicon [icon slot 0-%d] [marker 0-63] [colour hex] (at your position)", PLAYERS_MAX_MAP_ICONS - 1);
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    new const bool:result = Players_SetMapIcon(playerid, iconid, x, y, z, marker, colour, MAPICON_GLOBAL);
    SendSuccessMessage(playerid, "SetPlayerMapIcon(%d, marker %d) returned %d. /myremovemapicon %d removes it.", iconid, marker, _:result, iconid);
    return 1;
}

CMD:myremovemapicon(playerid, params[])
{
    new iconid;
    if (sscanf(params, "i", iconid) || !(0 <= iconid < PLAYERS_MAX_MAP_ICONS))
    {
        return SendUsageMessage(playerid, "/myremovemapicon [icon slot 0-%d]", PLAYERS_MAX_MAP_ICONS - 1);
    }
    new const bool:result = Players_RemoveMapIcon(playerid, iconid);
    SendSuccessMessage(playerid, "RemovePlayerMapIcon(%d) returned %d.", iconid, _:result);
    return 1;
}

CMD:mystuntbonus(playerid, params[])
{
    new bool:enable;
    if (sscanf(params, "l", enable))
    {
        return SendUsageMessage(playerid, "/mystuntbonus [1 or 0]");
    }
    new const bool:result = EnableStuntBonusForPlayer(playerid, enable);
    SendSuccessMessage(playerid, "EnableStuntBonusForPlayer(%d) returned %d.", _:enable, _:result);
    return 1;
}

CMD:mycrimereport(playerid, params[])
{
    new crime;
    if (sscanf(params, "i", crime) || !(3 <= crime <= 22))
    {
        return SendUsageMessage(playerid, "/mycrimereport [crime 3-22] (you are the suspect)");
    }
    new const bool:result = PlayCrimeReportForPlayer(playerid, playerid, crime);
    SendSuccessMessage(playerid, "PlayCrimeReportForPlayer(crime %d) returned %d.", crime, _:result);
    return 1;
}

CMD:mycollisions(playerid, params[])
{
    new bool:disable;
    if (sscanf(params, "l", disable))
    {
        return SendUsageMessage(playerid, "/mycollisions [1 to disable, 0 to enable] (collisions with other players' vehicles)");
    }
    new const bool:result = DisableRemoteVehicleCollisions(playerid, disable);
    SendSuccessMessage(playerid, "DisableRemoteVehicleCollisions(%d) returned %d.", _:disable, _:result);
    return 1;
}
