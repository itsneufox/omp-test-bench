/*
    !        neufox's OMP Test Bench: Players Commands (character)
    *        Created by itsneufox

    ?        Description:
             Your own health, armour, skin, position, angle, interior,
             virtual world, velocity, fighting style, skills, special action,
             animations, drunk level and gravity. Without a value, each
             command shows the current one (the getter).
*/

CMD:myhealth(playerid, params[])
{
    new Float:health;
    if (isnull(params))
    {
        GetPlayerHealth(playerid, health);
        return SendInfoMessage(playerid, "GetPlayerHealth: %.1f. Change it: /myhealth [0.0-1000.0]", health);
    }
    if (sscanf(params, "f", health) || !(0.0 <= health <= 1000.0))
    {
        return SendUsageMessage(playerid, "/myhealth [0.0-1000.0] (0 kills you)");
    }
    new const bool:result = SetPlayerHealth(playerid, health);
    SendSuccessMessage(playerid, "SetPlayerHealth(%.1f) returned %d.", health, _:result);
    return 1;
}

CMD:myarmour(playerid, params[])
{
    new Float:armour;
    if (isnull(params))
    {
        GetPlayerArmour(playerid, armour);
        return SendInfoMessage(playerid, "GetPlayerArmour: %.1f. Change it: /myarmour [0.0-1000.0]", armour);
    }
    if (sscanf(params, "f", armour) || !(0.0 <= armour <= 1000.0))
    {
        return SendUsageMessage(playerid, "/myarmour [0.0-1000.0]");
    }
    new const bool:result = SetPlayerArmour(playerid, armour);
    SendSuccessMessage(playerid, "SetPlayerArmour(%.1f) returned %d.", armour, _:result);
    return 1;
}

CMD:myskin(playerid, params[])
{
    new skin;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerSkin: %d, GetPlayerCustomSkin: %d. Change it: /myskin [0-311]", GetPlayerSkin(playerid), GetPlayerCustomSkin(playerid));
    }
    if (sscanf(params, "i", skin) || !(0 <= skin <= 311))
    {
        return SendUsageMessage(playerid, "/myskin [0-311] (for this life only; /skin saves it)");
    }
    new const bool:result = SetPlayerSkin(playerid, skin);
    SendSuccessMessage(playerid, "SetPlayerSkin(%d) returned %d.", skin, _:result);
    return 1;
}

CMD:mypos(playerid, params[])
{
    new Float:x, Float:y, Float:z;
    if (isnull(params))
    {
        GetPlayerPos(playerid, x, y, z);
        return SendInfoMessage(playerid, "GetPlayerPos: %.2f, %.2f, %.2f. Move: /mypos [x] [y] [z]", x, y, z);
    }
    if (sscanf(params, "fff", x, y, z) || !(-20000.0 <= x <= 20000.0) || !(-20000.0 <= y <= 20000.0) || !(-1000.0 <= z <= 20000.0))
    {
        return SendUsageMessage(playerid, "/mypos [x] [y] [z] (within +-20000)");
    }
    new const bool:result = SetPlayerPos(playerid, x, y, z);
    SendSuccessMessage(playerid, "SetPlayerPos(%.2f, %.2f, %.2f) returned %d.", x, y, z, _:result);
    return 1;
}

CMD:myposfindz(playerid, params[])
{
    new Float:x, Float:y, Float:z;
    if (sscanf(params, "ffF(0.0)", x, y, z) || !(-20000.0 <= x <= 20000.0) || !(-20000.0 <= y <= 20000.0) || !(-1000.0 <= z <= 20000.0))
    {
        return SendUsageMessage(playerid, "/myposfindz [x] [y] [z] (the client finds the ground; only works near you)");
    }
    new const bool:result = SetPlayerPosFindZ(playerid, x, y, z);
    SendSuccessMessage(playerid, "SetPlayerPosFindZ(%.2f, %.2f, %.2f) returned %d.", x, y, z, _:result);
    return 1;
}

CMD:myangle(playerid, params[])
{
    new Float:angle;
    if (isnull(params))
    {
        GetPlayerFacingAngle(playerid, angle);
        return SendInfoMessage(playerid, "GetPlayerFacingAngle: %.2f. Change it: /myangle [0-360]", angle);
    }
    if (sscanf(params, "f", angle) || !(0.0 <= angle <= 360.0))
    {
        return SendUsageMessage(playerid, "/myangle [0-360]");
    }
    new const bool:result = SetPlayerFacingAngle(playerid, angle);
    SendSuccessMessage(playerid, "SetPlayerFacingAngle(%.2f) returned %d.", angle, _:result);
    return 1;
}

CMD:myinterior(playerid, params[])
{
    new interior;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerInterior: %d. Change it: /myinterior [0-255]", GetPlayerInterior(playerid));
    }
    if (sscanf(params, "i", interior) || !(0 <= interior <= 255))
    {
        return SendUsageMessage(playerid, "/myinterior [0-255]");
    }
    new const bool:result = SetPlayerInterior(playerid, interior);
    SendSuccessMessage(playerid, "SetPlayerInterior(%d) returned %d.", interior, _:result);
    return 1;
}

CMD:myworld(playerid, params[])
{
    new world;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerVirtualWorld: %d. Change it: /myworld [0-2147483647]", GetPlayerVirtualWorld(playerid));
    }
    if (sscanf(params, "i", world) || world < 0)
    {
        return SendUsageMessage(playerid, "/myworld [0-2147483647]");
    }
    new const bool:result = SetPlayerVirtualWorld(playerid, world);
    SendSuccessMessage(playerid, "SetPlayerVirtualWorld(%d) returned %d.", world, _:result);
    return 1;
}

CMD:myvelocity(playerid, params[])
{
    new Float:x, Float:y, Float:z;
    if (isnull(params))
    {
        GetPlayerVelocity(playerid, x, y, z);
        return SendInfoMessage(playerid, "GetPlayerVelocity: %.3f, %.3f, %.3f. Push: /myvelocity [x] [y] [z]", x, y, z);
    }
    if (sscanf(params, "fff", x, y, z) || floatabs(x) > 10.0 || floatabs(y) > 10.0 || floatabs(z) > 10.0)
    {
        return SendUsageMessage(playerid, "/myvelocity [x] [y] [z] (-10.0 to 10.0 each)");
    }
    new const bool:result = SetPlayerVelocity(playerid, x, y, z);
    SendSuccessMessage(playerid, "SetPlayerVelocity(%.2f, %.2f, %.2f) returned %d.", x, y, z, _:result);
    return 1;
}

CMD:mydistance(playerid, params[])
{
    new Float:x, Float:y, Float:z, Float:range;
    if (sscanf(params, "fffF(10.0)", x, y, z, range) || range < 0.0)
    {
        return SendUsageMessage(playerid, "/mydistance [x] [y] [z] [range] (distance to a point, and in range of it?)");
    }
    SendInfoMessage(playerid, "GetPlayerDistanceFromPoint: %.2f. IsPlayerInRangeOfPoint(%.1f): %d.", GetPlayerDistanceFromPoint(playerid, x, y, z), range, _:IsPlayerInRangeOfPoint(playerid, range, x, y, z));
    return 1;
}

CMD:myfightstyle(playerid, params[])
{
    new style;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerFightingStyle: %d. Change it: /myfightstyle [4, 5, 6, 7, 15 or 16]", _:GetPlayerFightingStyle(playerid));
    }
    if (sscanf(params, "i", style) || (style != 4 && style != 5 && style != 6 && style != 7 && style != 15 && style != 16))
    {
        return SendUsageMessage(playerid, "/myfightstyle [4 normal, 5 boxing, 6 kung fu, 7 knee head, 15 grab kick, 16 elbow]");
    }
    new const bool:result = SetPlayerFightingStyle(playerid, FIGHT_STYLE:style);
    SendSuccessMessage(playerid, "SetPlayerFightingStyle(%d) returned %d.", style, _:result);
    return 1;
}

CMD:myskill(playerid, params[])
{
    new skill, level = -1;
    if (sscanf(params, "iI(-1)", skill, level) || !(0 <= skill <= 10) || level < -1 || level > 999)
    {
        return SendUsageMessage(playerid, "/myskill [skill 0-10] [level 0-999] (no level: show it)");
    }
    if (level == -1)
    {
        return SendInfoMessage(playerid, "GetPlayerSkillLevel(%d): %d.", skill, GetPlayerSkillLevel(playerid, WEAPONSKILL:skill));
    }
    new const bool:result = SetPlayerSkillLevel(playerid, WEAPONSKILL:skill, level);
    SendSuccessMessage(playerid, "SetPlayerSkillLevel(%d, %d) returned %d.", skill, level, _:result);
    return 1;
}

CMD:myspecialaction(playerid, params[])
{
    new action;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerSpecialAction: %d. Change it: /myspecialaction [id]", _:GetPlayerSpecialAction(playerid));
    }
    if (sscanf(params, "i", action) || !(0 <= action <= 68))
    {
        return SendUsageMessage(playerid, "/myspecialaction [0-68] (2 jetpack, 5-8 dance, 10 hands up, 24 cuffed, 68 pissing)");
    }
    new const bool:result = SetPlayerSpecialAction(playerid, SPECIAL_ACTION:action);
    SendSuccessMessage(playerid, "SetPlayerSpecialAction(%d) returned %d.", action, _:result);
    return 1;
}

CMD:myanim(playerid, params[])
{
    new library[32], name[32], bool:loop;
    if (sscanf(params, "s[32]s[32]L(0)", library, name, loop))
    {
        return SendUsageMessage(playerid, "/myanim [library] [name] [loop 1 or 0] (e.g. /myanim DANCING dance_loop 1)");
    }
    new const bool:result = ApplyAnimation(playerid, library, name, 4.1, loop, false, false, false, 0, SYNC_ALL);
    SendSuccessMessage(playerid, "ApplyAnimation(%s, %s) returned %d. /myclearanim stops it.", library, name, _:result);
    return 1;
}

CMD:myclearanim(playerid, params[])
{
    new const bool:result = ClearAnimations(playerid, SYNC_ALL);
    SendSuccessMessage(playerid, "ClearAnimations returned %d.", _:result);
    return 1;
}

CMD:myaniminfo(playerid, params[])
{
    new library[32], name[32];
    new const index = GetPlayerAnimationIndex(playerid);
    GetAnimationName(index, library, sizeof(library), name, sizeof(name));
    SendInfoMessage(playerid, "GetPlayerAnimationIndex: %d (%s %s), GetPlayerAnimFlags: %d, GetPlayerAnimationFlags: %d.", index, library, name, GetPlayerAnimFlags(playerid), GetPlayerAnimationFlags(playerid));
    return 1;
}

CMD:mydrunk(playerid, params[])
{
    new level;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerDrunkLevel: %d. Change it: /mydrunk [0-50000]", GetPlayerDrunkLevel(playerid));
    }
    if (sscanf(params, "i", level) || !(0 <= level <= 50000))
    {
        return SendUsageMessage(playerid, "/mydrunk [0-50000] (over 2000 is drunk)");
    }
    new const bool:result = SetPlayerDrunkLevel(playerid, level);
    SendSuccessMessage(playerid, "SetPlayerDrunkLevel(%d) returned %d.", level, _:result);
    return 1;
}

CMD:mygravity(playerid, params[])
{
    new Float:gravity;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerGravity: %.4f. Change it: /mygravity [-0.1 to 0.1] (default 0.008)", GetPlayerGravity(playerid));
    }
    if (sscanf(params, "f", gravity) || !(-0.1 <= gravity <= 0.1))
    {
        return SendUsageMessage(playerid, "/mygravity [-0.1 to 0.1] (default 0.008)");
    }
    new const bool:result = SetPlayerGravity(playerid, gravity);
    SendSuccessMessage(playerid, "SetPlayerGravity(%.4f) returned %d.", gravity, _:result);
    return 1;
}

CMD:mystate(playerid, params[])
{
    new Float:w, Float:x, Float:y, Float:z;
    GetPlayerRotationQuat(playerid, w, x, y, z);
    SendInfoMessage(playerid, "GetPlayerState: %d, IsPlayerSpawned: %d, IsPlayerControllable: %d, IsPlayerCuffed: %d, IsPlayerInDriveByMode: %d.", _:GetPlayerState(playerid), _:IsPlayerSpawned(playerid), _:IsPlayerControllable(playerid), _:IsPlayerCuffed(playerid), _:IsPlayerInDriveByMode(playerid));
    SendInfoMessage(playerid, "IsPlayerConnected: %d, IsPlayerNPC: %d, IsPlayerUsingOfficialClient: %d, IsPlayerUsingOmp: %d.", IsPlayerConnected(playerid), _:IsPlayerNPC(playerid), _:IsPlayerUsingOfficialClient(playerid), _:IsPlayerUsingOmp(playerid));
    SendInfoMessage(playerid, "GetPlayerRotationQuat: %.2f, %.2f, %.2f, %.2f. GetPlayerZAim: %.2f, GetPlayerAimZ: %.2f.", w, x, y, z, GetPlayerZAim(playerid), GetPlayerAimZ(playerid));
    new KEY:keys, updown, leftright;
    GetPlayerKeys(playerid, keys, updown, leftright);
    SendInfoMessage(playerid, "GetPlayerKeys: keys %d, up/down %d, left/right %d. GetPlayerTargetPlayer: %d, GetPlayerTargetActor: %d.", _:keys, updown, leftright, GetPlayerTargetPlayer(playerid), GetPlayerTargetActor(playerid));
    GetPlayerSurfingOffsets(playerid, x, y, z);
    SendInfoMessage(playerid, "GetPlayerSurfingVehicleID: %d, GetPlayerSurfingObjectID: %d, GetPlayerSurfingOffsets: %.2f, %.2f, %.2f.", GetPlayerSurfingVehicleID(playerid), GetPlayerSurfingObjectID(playerid), x, y, z);
    return 1;
}
