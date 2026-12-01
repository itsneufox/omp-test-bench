/*
    !        neufox's OMP Test Bench: NPC Commands (info)
    *        Created by itsneufox

    ?        Description:
             Reading an NPC (every /check... command).

             Most commands act on your tracked NPC (see api.inc).
*/

CMD:checkarmour(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:armour = NPC_GetArmour(npcid);

    SendSuccessMessage(playerid, "NPC %d has %.1f% armour", npcid, armour);
    return 1;
}

CMD:checkammo(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new ammo = NPC_GetAmmo(npcid);

    SendSuccessMessage(playerid, "NPC %d has %d bullets remaining on total ammo", npcid, ammo);
    return 1;
}

CMD:checkclip(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new clip = NPC_GetAmmoInClip(npcid);

    SendSuccessMessage(playerid, "NPC %d has %d bullets remaining on the clip", npcid, clip);
    return 1;
}

CMD:checkfacingangle(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:angle;
    NPC_GetFacingAngle(npcid, angle);

    SendSuccessMessage(playerid, "NPC %d facing angle: %.2f", npcid, angle);
    return 1;
}

CMD:checkrot(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:rotX, Float:rotY, Float:rotZ;
    NPC_GetRot(npcid, rotX, rotY, rotZ);

    SendSuccessMessage(playerid, "NPC %d rotation: X=%.2f, Y=%.2f, Z=%.2f", npcid, rotX, rotY, rotZ);
    return 1;
}

CMD:checkskin(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new skinid = NPC_GetSkin(npcid);

    SendSuccessMessage(playerid, "NPC %d skin: %d", npcid, skinid);
    return 1;
}

CMD:checkcustomskin(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new customskinid = NPC_GetCustomSkin(npcid);

    if (customskinid == -1)
    {
        SendErrorMessage(playerid, "NPC %d has no custom skin set", npcid);
    }
    else
    {
        SendSuccessMessage(playerid, "NPC %d custom skin: %d", npcid, customskinid);
    }
    return 1;
}

CMD:checkspecialaction(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new action = NPC_GetSpecialAction(npcid);

    SendSuccessMessage(playerid, "NPC %d special action: %d", npcid, action);
    return 1;
}

CMD:checksurfingobject(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new objectid = NPC_GetSurfingObject(npcid);

    if (objectid == INVALID_OBJECT_ID)
        SendInfoMessage(playerid, "NPC %d is not surfing on any object.", npcid);
    else
        SendSuccessMessage(playerid, "NPC %d is surfing on object: %d", npcid, objectid);
    return 1;
}

CMD:checksurfingplayerobject(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new objectid = NPC_GetSurfingPlayerObject(npcid);

    if (objectid == INVALID_OBJECT_ID)
        SendInfoMessage(playerid, "NPC %d is not surfing on any player object.", npcid);
    else
        SendSuccessMessage(playerid, "NPC %d is surfing on player object: %d", npcid, objectid);
    return 1;
}

CMD:checksurfingvehicle(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new vehicleid = NPC_GetSurfingVehicle(npcid);

    if (vehicleid == INVALID_VEHICLE_ID)
        SendInfoMessage(playerid, "NPC %d is not surfing on any vehicle.", npcid);
    else
        SendSuccessMessage(playerid, "NPC %d is surfing on vehicle: %d", npcid, vehicleid);
    return 1;
}

CMD:checksurfingoffset(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:offsetX, Float:offsetY, Float:offsetZ;
    NPC_GetSurfingOffsets(npcid, offsetX, offsetY, offsetZ);

    SendSuccessMessage(playerid, "NPC %d surfing offset: X=%.2f, Y=%.2f, Z=%.2f", npcid, offsetX, offsetY, offsetZ);
    return 1;
}

CMD:checkvehicle(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new vehicleid = NPC_GetVehicle(npcid);

    if (vehicleid == INVALID_VEHICLE_ID)
        SendInfoMessage(playerid, "NPC %d is not in any vehicle.", npcid);
    else
        SendSuccessMessage(playerid, "NPC %d is in vehicle: %d", npcid, vehicleid);
    return 1;
}

CMD:checkvehicleid(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new vehicleid = NPC_GetVehicleID(npcid);

    if (vehicleid == INVALID_VEHICLE_ID)
        SendInfoMessage(playerid, "NPC %d is not in any vehicle.", npcid);
    else
        SendSuccessMessage(playerid, "NPC %d vehicle ID: %d", npcid, vehicleid);
    return 1;
}

CMD:checkvehicleseat(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    if (NPC_GetVehicle(npcid) == INVALID_VEHICLE_ID)
        return SendInfoMessage(playerid, "NPC %d is not in any vehicle.", npcid);

    new seatid = NPC_GetVehicleSeat(npcid);

    SendSuccessMessage(playerid, "NPC %d vehicle seat: %d", npcid, seatid);
    return 1;
}

CMD:checkvehicletrainspeed(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    if (NPC_GetVehicle(npcid) == INVALID_VEHICLE_ID)
        return SendInfoMessage(playerid, "NPC %d is not in any vehicle.", npcid);

    new Float:speed = NPC_GetVehicleTrainSpeed(npcid);

    SendSuccessMessage(playerid, "NPC %d vehicle train speed: %.2f", npcid, speed);
    return 1;
}

CMD:checkvelocity(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:velX, Float:velY, Float:velZ;
    NPC_GetVelocity(npcid, velX, velY, velZ);

    SendSuccessMessage(playerid, "NPC %d velocity: X=%.2f, Y=%.2f, Z=%.2f", npcid, velX, velY, velZ);
    return 1;
}

CMD:checkvirtualworld(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new vw = NPC_GetVirtualWorld(npcid);

    SendSuccessMessage(playerid, "NPC %d virtual world: %d", npcid, vw);
    return 1;
}

CMD:checkweapon(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weapon = NPC_GetWeapon(npcid);

    SendSuccessMessage(playerid, "NPC %d weapon: %d", npcid, weapon);
    return 1;
}

CMD:checkweaponaccuracy(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weapon = NPC_GetWeapon(npcid);
    new Float:accuracy = NPC_GetWeaponAccuracy(npcid, WEAPON:weapon);

    SendSuccessMessage(playerid, "NPC %d weapon %d accuracy: %.2f", npcid, weapon, accuracy);
    return 1;
}

CMD:checkweaponactualclipsize(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weapon = NPC_GetWeapon(npcid);
    new clipsize = NPC_GetWeaponActualClipSize(npcid, WEAPON:weapon);

    SendSuccessMessage(playerid, "NPC %d weapon actual clip size: %d", npcid, clipsize);
    return 1;
}

CMD:checkweaponactualreloadtime(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weapon = NPC_GetWeapon(npcid);
    new reloadtime = NPC_GetWeaponActualReloadTime(npcid, WEAPON:weapon);

    SendSuccessMessage(playerid, "NPC %d weapon actual reload time: %d ms", npcid, reloadtime);
    return 1;
}

CMD:checkweaponclipsize(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weapon = NPC_GetWeapon(npcid);
    new clipsize = NPC_GetWeaponClipSize(npcid, WEAPON:weapon);

    SendSuccessMessage(playerid, "NPC %d weapon clip size: %d", npcid, clipsize);
    return 1;
}

CMD:checkweaponreloadtime(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weapon = NPC_GetWeapon(npcid);
    new reloadtime = NPC_GetWeaponReloadTime(npcid, WEAPON:weapon);

    SendSuccessMessage(playerid, "NPC %d weapon reload time: %d ms", npcid, reloadtime);
    return 1;
}

CMD:checkweaponskill(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new pistol = NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_PISTOL);
    new silenced = NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_PISTOL_SILENCED);
    new deagle = NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_DESERT_EAGLE);
    new shotgun = NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_SHOTGUN);
    new micro = NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_MICRO_UZI);
    new mp5 = NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_MP5);
    new ak47 = NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_AK47);
    new m4 = NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_M4);
    new sniper = NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_SNIPERRIFLE);

    SendSuccessMessage(playerid, "NPC %d weapon skills:", npcid);
    SendClientMessage(playerid, COLOUR_WHITE, "Pistol:%d Silenced:%d Deagle:%d Shotgun:%d", pistol, silenced, deagle, shotgun);
    SendClientMessage(playerid, COLOUR_WHITE, "Micro:%d MP5:%d AK47:%d M4:%d Sniper:%d", micro, mp5, ak47, m4, sniper);
    return 1;
}

CMD:checkweaponshoottime(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weapon = NPC_GetWeapon(npcid);
    new shoottime = NPC_GetWeaponShootTime(npcid, WEAPON:weapon);

    SendSuccessMessage(playerid, "NPC %d weapon %d shoot time: %d ms", npcid, weapon, shoottime);
    return 1;
}

CMD:checkweaponstate(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weaponstate = NPC_GetWeaponState(npcid);

    new state_name[32];
    Npc_GetWeaponStateName(weaponstate, state_name);
    SendSuccessMessage(playerid, "NPC %d weapon state: %s (%d)", npcid, state_name, weaponstate);
    return 1;
}

CMD:checkpathpointinrange(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new pathid;
    if (sscanf(params, "i", pathid))
        return SendUsageMessage(playerid, "/checkpathpointinrange [pathid]");

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    new bool:hasPoint = NPC_HasPathPointInRange(pathid, x, y, z, 50.0);

    SendSuccessMessage(playerid, "Path %d has point near your position (%.2f, %.2f, %.2f): %s", pathid, x, y, z, hasPoint ? "Yes" : "No");
    return 1;
}

CMD:checkaiming(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isAiming = NPC_IsAiming(npcid);

    SendSuccessMessage(playerid, "NPC %d is aiming: %s", npcid, isAiming ? "Yes" : "No");
    return 1;
}

CMD:checkaimingat(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isAimingAtPlayer = NPC_IsAimingAtPlayer(npcid, playerid);

    SendSuccessMessage(playerid, "NPC %d is aiming at you: %s", npcid, isAimingAtPlayer ? "Yes" : "No");
    return 1;
}

CMD:checkwhonpcaiming(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new targetid = NPC_GetPlayerAimingAt(npcid);

    if (targetid == INVALID_PLAYER_ID)
        SendSuccessMessage(playerid, "NPC %d is not aiming at any player", npcid);
    else
    {
        new targetName[MAX_PLAYER_NAME];
        GetPlayerName(targetid, targetName, sizeof(targetName));
        SendSuccessMessage(playerid, "NPC %d is aiming at player %s (ID %d)", npcid, targetName, targetid);
    }
    return 1;
}

CMD:checkanystreamedin(playerid, params[])
{
    new bool:anyStreamed = NPC_IsAnyStreamedIn(playerid);

    SendSuccessMessage(playerid, "Any NPCs streamed in for you: %s", anyStreamed ? "Yes" : "No");
    return 1;
}

CMD:checkdead(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isDead = NPC_IsDead(npcid);

    SendSuccessMessage(playerid, "NPC %d is dead: %s", npcid, isDead ? "Yes" : "No");
    return 1;
}

CMD:checkenteringvehicle(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isEntering = NPC_IsEnteringVehicle(npcid);

    SendSuccessMessage(playerid, "NPC %d is entering vehicle: %s", npcid, isEntering ? "Yes" : "No");
    return 1;
}

CMD:checkinfiniteammo(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:infiniteAmmo = NPC_IsInfiniteAmmoEnabled(npcid);

    SendSuccessMessage(playerid, "NPC %d infinite ammo enabled: %s", npcid, infiniteAmmo ? "Yes" : "No");
    return 1;
}

CMD:checkinvulnerable(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isInvulnerable = NPC_IsInvulnerable(npcid);

    SendSuccessMessage(playerid, "NPC %d is invulnerable: %s", npcid, isInvulnerable ? "Yes" : "No");
    return 1;
}

CMD:checkmeleeattacking(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isMeleeAttacking = NPC_IsMeleeAttacking(npcid);

    SendSuccessMessage(playerid, "NPC %d is melee attacking: %s", npcid, isMeleeAttacking ? "Yes" : "No");
    return 1;
}

CMD:checkmoving(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isMoving = NPC_IsMoving(npcid);

    SendSuccessMessage(playerid, "NPC %d is moving: %s", npcid, isMoving ? "Yes" : "No");
    return 1;
}

CMD:checkmovingtowardme(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isMovingToPlayer = NPC_IsMovingToPlayer(npcid, playerid);

    SendSuccessMessage(playerid, "NPC %d is moving toward you: %s", npcid, isMovingToPlayer ? "Yes" : "No");
    return 1;
}

CMD:checkwhonpcmoving(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new targetid = NPC_GetPlayerMovingTo(npcid);

    if (targetid == INVALID_PLAYER_ID)
        SendSuccessMessage(playerid, "NPC %d is not moving toward any player", npcid);
    else
    {
        new targetName[MAX_PLAYER_NAME];
        GetPlayerName(targetid, targetName, sizeof(targetName));
        SendSuccessMessage(playerid, "NPC %d is moving toward player %s (ID %d)", npcid, targetName, targetid);
    }
    return 1;
}

CMD:checkplayingplayback(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isPlayingPlayback = NPC_IsPlayingPlayback(npcid);

    SendSuccessMessage(playerid, "NPC %d is playing playback: %s", npcid, isPlayingPlayback ? "Yes" : "No");
    return 1;
}

CMD:checkplaybackpaused(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isPlaybackPaused = NPC_IsPlaybackPaused(npcid);

    SendSuccessMessage(playerid, "NPC %d playback paused: %s", npcid, isPlaybackPaused ? "Yes" : "No");
    return 1;
}

CMD:checknodeopen(playerid, params[])
{
    new nodeid;
    if (sscanf(params, "i", nodeid))
        return SendUsageMessage(playerid, "/checknodeopen [nodeid]");

    new bool:isNodeOpen = NPC_IsNodeOpen(nodeid);

    SendSuccessMessage(playerid, "Node %d is open: %s", nodeid, isNodeOpen ? "Yes" : "No");
    return 1;
}

CMD:checkplayingnode(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isPlayingNode = NPC_IsPlayingNode(npcid);

    SendSuccessMessage(playerid, "NPC %d is playing node: %s", npcid, isPlayingNode ? "Yes" : "No");
    return 1;
}

CMD:checknodepaused(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isNodePaused = NPC_IsPlayingNodePaused(npcid);

    SendSuccessMessage(playerid, "NPC %d node paused: %s", npcid, isNodePaused ? "Yes" : "No");
    return 1;
}

CMD:checkreloadenabled(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isReloadEnabled = NPC_IsReloadEnabled(npcid);

    SendSuccessMessage(playerid, "NPC %d reload enabled: %s", npcid, isReloadEnabled ? "Yes" : "No");
    return 1;
}

CMD:checkreloading(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isReloading = NPC_IsReloading(npcid);

    SendSuccessMessage(playerid, "NPC %d is reloading: %s", npcid, isReloading ? "Yes" : "No");
    return 1;
}

CMD:checkshooting(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isShooting = NPC_IsShooting(npcid);

    SendSuccessMessage(playerid, "NPC %d is shooting: %s", npcid, isShooting ? "Yes" : "No");
    return 1;
}

CMD:checkspawned(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isSpawned = NPC_IsSpawned(npcid);

    SendSuccessMessage(playerid, "NPC %d is spawned: %s", npcid, isSpawned ? "Yes" : "No");
    return 1;
}

CMD:checkstreamedin(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:isStreamedIn = NPC_IsStreamedIn(npcid, playerid);

    SendSuccessMessage(playerid, "NPC %d is streamed in for you: %s", npcid, isStreamedIn ? "Yes" : "No");
    return 1;
}

CMD:checkvalid(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    new bool:isValid = NPC_IsValid(npcid);

    SendSuccessMessage(playerid, "NPC %d is valid: %s", npcid, isValid ? "Yes" : "No");
    return 1;
}

CMD:checkvalidpath(playerid, params[])
{
    new pathid;
    if (sscanf(params, "i", pathid))
        return SendUsageMessage(playerid, "/checkvalidpath [pathid]");

    new bool:isValidPath = NPC_IsValidPath(pathid);

    SendSuccessMessage(playerid, "Path %d is valid: %s", pathid, isValidPath ? "Yes" : "No");
    return 1;
}

CMD:checkvalidrecord(playerid, params[])
{
    new recordid;
    if (sscanf(params, "i", recordid))
        return SendUsageMessage(playerid, "/checkvalidrecord [recordid]");

    new bool:isValidRecord = NPC_IsValidRecord(recordid);

    SendSuccessMessage(playerid, "Record %d is valid: %s", recordid, isValidRecord ? "Yes" : "No");
    return 1;
}

CMD:checksirenused(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new veh = NPC_GetVehicle(npcid);
    if (veh == INVALID_VEHICLE_ID)
        return SendInfoMessage(playerid, "NPC %d is not in any vehicle.", npcid);

    new bool:sirenUsed = NPC_IsVehicleSirenUsed(npcid);

    SendSuccessMessage(playerid, "NPC %d vehicle siren used: %s", npcid, sirenUsed ? "Yes" : "No");
    return 1;
}

CMD:checkrecordcount(playerid, params[])
{
    new count = NPC_GetRecordCount();
    SendSuccessMessage(playerid, "Total records loaded: %d", count);
    return 1;
}

CMD:checknodetype(playerid, params[])
{
    new nodeid;
    if (sscanf(params, "i", nodeid))
        return SendUsageMessage(playerid, "/checknodetype [nodeid]");

    if (nodeid < 0 || nodeid > 63)
        return SendErrorMessage(playerid, "Invalid node ID. Must be between 0 and 63.");

    new nodetype = NPC_GetNodeType(nodeid);

    SendSuccessMessage(playerid, "Node %d type: %d", nodeid, nodetype);
    return 1;
}

CMD:checknodepointpos(playerid, params[])
{
    new nodeid;
    if (sscanf(params, "i", nodeid))
        return SendUsageMessage(playerid, "/checknodepointpos [nodeid]");

    if (nodeid < 0 || nodeid > 63)
        return SendErrorMessage(playerid, "Invalid node ID. Must be between 0 and 63.");

    new Float:x, Float:y, Float:z;
    new bool:success = NPC_GetNodePointPosition(nodeid, x, y, z);

    if (success)
        SendSuccessMessage(playerid, "Node %d point position: %.2f, %.2f, %.2f", nodeid, x, y, z);
    else
        SendErrorMessage(playerid, "Failed to get node %d point position", nodeid);
    return 1;
}

CMD:checknodepointcount(playerid, params[])
{
    new nodeid;
    if (sscanf(params, "i", nodeid))
        return SendUsageMessage(playerid, "/checknodepointcount [nodeid]");

    if (nodeid < 0 || nodeid > 63)
        return SendErrorMessage(playerid, "Invalid node ID. Must be between 0 and 63.");

    new count = NPC_GetNodePointCount(nodeid);

    SendSuccessMessage(playerid, "Node %d has %d points", nodeid, count);
    return 1;
}

CMD:checknodeinfo(playerid, params[])
{
    new nodeid;
    if (sscanf(params, "i", nodeid))
        return SendUsageMessage(playerid, "/checknodeinfo [nodeid]");

    if (nodeid < 0 || nodeid > 63)
        return SendErrorMessage(playerid, "Invalid node ID. Must be between 0 and 63.");

    new vehnodes, pednodes, navinode;
    new bool:success = NPC_GetNodeInfo(nodeid, vehnodes, pednodes, navinode);

    if (success)
        SendSuccessMessage(playerid, "Node %d info - Vehicle nodes: %d, Ped nodes: %d, Navi node: %d", nodeid, vehnodes, pednodes, navinode);
    else
        SendErrorMessage(playerid, "Failed to get node %d info", nodeid);
    return 1;
}

CMD:checkvehiclegearstate(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    if (NPC_GetVehicle(npcid) == INVALID_VEHICLE_ID)
        return SendInfoMessage(playerid, "NPC %d is not in any vehicle.", npcid);

    new LANDING_GEAR_STATE:gearState = NPC_GetVehicleGearState(npcid);

    if (gearState == LANDING_GEAR_STATE_UP)
        SendSuccessMessage(playerid, "NPC %d: Landing gear UP", npcid);
    else
        SendSuccessMessage(playerid, "NPC %d: Landing gear DOWN", npcid);

    return 1;
}

CMD:checkvehiclehealth(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    if (NPC_GetVehicle(npcid) == INVALID_VEHICLE_ID)
        return SendInfoMessage(playerid, "NPC %d is not in any vehicle.", npcid);

    new Float:health = NPC_GetVehicleHealth(npcid);

    SendSuccessMessage(playerid, "NPC %d vehicle health: %.2f", npcid, health);
    return 1;
}

CMD:checkvehiclehydra(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    if (NPC_GetVehicle(npcid) == INVALID_VEHICLE_ID)
        return SendInfoMessage(playerid, "NPC %d is not in any vehicle.", npcid);

    new thrusters = NPC_GetVehicleHydraThrusters(npcid);

    if (thrusters == 0)
        SendSuccessMessage(playerid, "NPC %d: Hydra thrusters FORWARD (0)", npcid);
    else
        SendSuccessMessage(playerid, "NPC %d: Hydra thrusters BACKWARD (1)", npcid);

    return 1;
}

CMD:checkfightingstyle(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new style = NPC_GetFightingStyle(npcid);

    SendSuccessMessage(playerid, "NPC %d fighting style: %d", npcid, style);
    return 1;
}

CMD:checkhealth(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:health = NPC_GetHealth(npcid);

    SendSuccessMessage(playerid, "NPC %d health: %.2f", npcid, health);
    return 1;
}

CMD:checkinterior(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new interior = NPC_GetInterior(npcid);

    SendSuccessMessage(playerid, "NPC %d interior: %d", npcid, interior);
    return 1;
}

CMD:checkkeys(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new keys, updown, leftright;
    NPC_GetKeys(npcid, keys, updown, leftright);

    SendSuccessMessage(playerid, "NPC %d keys: %d, updown: %d, leftright: %d", npcid, keys, updown, leftright);
    return 1;
}

CMD:checkpathcount(playerid, params[])
{
    new count = NPC_GetPathCount();

    SendSuccessMessage(playerid, "Total NPC paths: %d", count);
    return 1;
}

CMD:checkpathpoint(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new pathid = Npc_GetPatrolPath(playerid);
    if (pathid == INVALID_PATH_ID)
        return SendInfoMessage(playerid, "No patrol path assigned.");

    new pointindex = NPC_GetCurrentPathPointIndex(npcid);
    new Float:x, Float:y, Float:z, Float:stopRange;

    if (!NPC_GetPathPoint(pathid, pointindex, x, y, z, stopRange))
        return SendInfoMessage(playerid, "Failed to get path point.");

    SendSuccessMessage(playerid, "NPC %d path point %d: %.2f, %.2f, %.2f", npcid, pointindex, x, y, z);
    return 1;
}

CMD:checkpathpointcount(playerid, params[])
{
    new pathid = Npc_GetPatrolPath(playerid);
    if (pathid == INVALID_PATH_ID)
        return SendInfoMessage(playerid, "No patrol path assigned.");

    new count = NPC_GetPathPointCount(pathid);

    SendSuccessMessage(playerid, "Path %d has %d points", pathid, count);
    return 1;
}

CMD:checkpos(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:x, Float:y, Float:z;
    NPC_GetPos(npcid, x, y, z);

    SendSuccessMessage(playerid, "NPC %d position: %.2f, %.2f, %.2f", npcid, x, y, z);
    return 1;
}

CMD:checkposmovingto(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    if (!NPC_IsMoving(npcid))
        return SendErrorMessage(playerid, "NPC %d is not moving", npcid);

    new Float:x, Float:y, Float:z;
    NPC_GetPosMovingTo(npcid, x, y, z);

    SendSuccessMessage(playerid, "NPC %d target position: %.2f, %.2f, %.2f", npcid, x, y, z);
    return 1;
}

CMD:checkvehiclepos(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:x, Float:y, Float:z;
    if (!NPC_GetVehiclePos(npcid, x, y, z))
        return SendErrorMessage(playerid, "NPC %d: no vehicle position.", npcid);

    SendSuccessMessage(playerid, "NPC %d vehicle position: %.2f, %.2f, %.2f", npcid, x, y, z);
    return 1;
}

CMD:checkvehiclerot(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:x, Float:y, Float:z;
    if (!NPC_GetVehicleRot(npcid, x, y, z))
        return SendErrorMessage(playerid, "NPC %d: no vehicle rotation.", npcid);

    SendSuccessMessage(playerid, "NPC %d vehicle rotation: X=%.2f, Y=%.2f, Z=%.2f", npcid, x, y, z);
    return 1;
}

CMD:checkenteringvehicleid(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new const vehicleid = NPC_GetEnteringVehicleID(npcid);
    if (vehicleid == INVALID_VEHICLE_ID)
        return SendInfoMessage(playerid, "NPC %d is not getting into a vehicle.", npcid);

    new const seat = NPC_GetEnteringVehicleSeat(npcid), same = NPC_GetEnteringVehicle(npcid);
    SendSuccessMessage(playerid, "NPC %d is getting into vehicle %d (NPC_GetEnteringVehicle: %d), seat %d", npcid, vehicleid, same, seat);
    return 1;
}
