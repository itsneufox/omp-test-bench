/*
    !        neufox's OMP Test Bench: NPC Commands (settings)
    *        Created by itsneufox

    ?        Description:
             Changing an NPC (weapon, health, skin, keys, surfing...).

             Most commands act on your tracked NPC (see api.inc).
*/

CMD:togglepanel(playerid, params[])
{
    if (Npc_TogglePanel(playerid))
    {
        SendSuccessMessage(playerid, "NPC debug panel shown.");
    }
    else
    {
        SendInfoMessage(playerid, "NPC debug panel hidden. /togglepanel shows it again.");
    }
    return 1;
}
alias:togglepanel("npcpanel")

CMD:toggleinfiniteammo(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    new bool:infinite = NPC_IsInfiniteAmmoEnabled(npcid);
    NPC_EnableInfiniteAmmo(npcid, !infinite);
    SendSuccessMessage(playerid, "NPC %d infinite ammo: %s", npcid, !infinite ? "Enabled" : "Disabled");

    return 1;
}

CMD:togglereload(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    new bool:reload = NPC_IsReloadEnabled(npcid);
    NPC_EnableReloading(npcid, !reload);
    SendSuccessMessage(playerid, "NPC %d reloading: %s", npcid, !reload ? "Enabled" : "Disabled");

    return 1;
}

CMD:setweapon(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weaponid;
    if (sscanf(params, "i", weaponid))
        return SendUsageMessage(playerid, "/setweapon [weaponid]");
    if (weaponid < 0 || weaponid > 46)
        return SendErrorMessage(playerid, "Invalid weapon ID. Must be between 0 and 46.");

    NPC_SetWeapon(npcid, WEAPON:weaponid);
    SendSuccessMessage(playerid, "NPC %d weapon set to %d", npcid, weaponid);

    return 1;
}

CMD:setammo(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new ammo;
    if (sscanf(params, "i", ammo))
        return SendUsageMessage(playerid, "/setammo [ammo]");
    if (ammo < 0)
        return SendErrorMessage(playerid, "Ammo must be positive.");

    NPC_SetAmmo(npcid, ammo);
    SendSuccessMessage(playerid, "NPC %d ammo set to %d", npcid, ammo);

    return 1;
}

CMD:setammoclip(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new ammo;
    if (sscanf(params, "i", ammo))
        return SendUsageMessage(playerid, "/setammoclip [ammo]");
    if (ammo < 0)
        return SendErrorMessage(playerid, "Ammo must be positive.");

    NPC_SetAmmoInClip(npcid, ammo);
    SendSuccessMessage(playerid, "NPC %d clip ammo set to %d", npcid, ammo);

    return 1;
}

CMD:sethealth(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:health;
    if (sscanf(params, "f", health))
        return SendUsageMessage(playerid, "/sethealth [health]");
    if (health < 0.0 || health > 100.0)
        return SendErrorMessage(playerid, "Health must be between 0.0 and 100.0.");

    NPC_SetHealth(npcid, health);
    SendSuccessMessage(playerid, "NPC %d health set to %.1f", npcid, health);

    return 1;
}

CMD:setarmour(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:armour;
    if (sscanf(params, "f", armour))
        return SendUsageMessage(playerid, "/setarmour [armour]");
    if (armour < 0.0 || armour > 100.0)
        return SendErrorMessage(playerid, "Armour must be between 0.0 and 100.0.");

    NPC_SetArmour(npcid, armour);
    SendSuccessMessage(playerid, "NPC %d armour set to %.1f", npcid, armour);

    return 1;
}

CMD:setfacingangle(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:angle;
    if (sscanf(params, "f", angle))
        return SendUsageMessage(playerid, "/setfacingangle [angle]");
    if (angle < 0.0 || angle > 360.0)
        return SendErrorMessage(playerid, "Angle must be between 0.0 and 360.0.");

    NPC_SetFacingAngle(npcid, angle);
    SendSuccessMessage(playerid, "NPC %d facing angle set to %.1f", npcid, angle);

    return 1;
}

CMD:setposhere(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    NPC_SetPos(npcid, x + 2.0, y, z);
    SendSuccessMessage(playerid, "NPC %d teleported to your position", npcid);

    return 1;
}

CMD:setrandomrot(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:x = float(random(360));
    new Float:y = float(random(360));
    new Float:z = float(random(360));

    NPC_SetRot(npcid, x, y, z);
    SendSuccessMessage(playerid, "NPC %d rotation randomized", npcid);

    return 1;
}

CMD:setspecialaction(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new actionid;
    if (sscanf(params, "i", actionid))
        return SendUsageMessage(playerid, "/setspecialaction [actionid]");

    NPC_SetSpecialAction(npcid, SPECIAL_ACTION:actionid);
    SendSuccessMessage(playerid, "NPC %d special action set to %d", npcid, actionid);

    return 1;
}

CMD:setsurfingobject(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new objectid;
    if (sscanf(params, "i", objectid))
        return SendUsageMessage(playerid, "/setsurfingobject [objectid]");

    NPC_SetSurfingObject(npcid, objectid);
    SendSuccessMessage(playerid, "NPC %d surfing object set to %d", npcid, objectid);

    return 1;
}

CMD:setsurfingoffset(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:x, Float:y, Float:z;
    if (sscanf(params, "fff", x, y, z))
        return SendUsageMessage(playerid, "/setsurfingoffset [x] [y] [z]");

    NPC_SetSurfingOffsets(npcid, x, y, z);
    SendSuccessMessage(playerid, "NPC %d surfing offset set to %.2f, %.2f, %.2f", npcid, x, y, z);
    return 1;
}

CMD:setsurfingplayerobject(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new objectid;
    if (sscanf(params, "i", objectid))
        return SendUsageMessage(playerid, "/setsurfingplayerobject [objectid]");

    NPC_SetSurfingPlayerObject(npcid, objectid);
    SendSuccessMessage(playerid, "NPC %d surfing player object set to %d", npcid, objectid);

    return 1;
}

CMD:setsurfingvehicle(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new vehicleid;
    if (sscanf(params, "i", vehicleid))
        return SendUsageMessage(playerid, "/setsurfingvehicle [vehicleid]");

    NPC_SetSurfingVehicle(npcid, vehicleid);
    SendSuccessMessage(playerid, "NPC %d surfing vehicle set to %d", npcid, vehicleid);

    return 1;
}

CMD:setvehiclegearstate(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new gearState;
    if (sscanf(params, "i", gearState))
        return SendUsageMessage(playerid, "/setvehiclegearstate [gear state]");

    NPC_SetVehicleGearState(npcid, LANDING_GEAR_STATE:gearState);
    SendSuccessMessage(playerid, "NPC %d vehicle gear state set to %d", npcid, gearState);

    return 1;
}

CMD:setvehiclehealth(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:health;
    if (sscanf(params, "f", health))
        return SendUsageMessage(playerid, "/setvehiclehealth [health]");

    NPC_SetVehicleHealth(npcid, health);
    SendSuccessMessage(playerid, "NPC %d vehicle health set to %.2f", npcid, health);

    return 1;
}

CMD:sethydrathrusters(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new direction;
    if (sscanf(params, "i", direction))
        return SendUsageMessage(playerid, "/sethydrathrusters [direction]");

    NPC_SetVehicleHydraThrusters(npcid, direction);
    SendSuccessMessage(playerid, "NPC %d hydra thrusters set to %d", npcid, direction);

    return 1;
}

CMD:settrainspeed(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:speed;
    if (sscanf(params, "f", speed))
        return SendUsageMessage(playerid, "/settrainspeed [speed]");

    NPC_SetVehicleTrainSpeed(npcid, speed);
    SendSuccessMessage(playerid, "NPC %d train speed set to %.2f", npcid, speed);

    return 1;
}

CMD:setvelocity(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:x, Float:y, Float:z;
    if (sscanf(params, "fff", x, y, z))
        return SendUsageMessage(playerid, "/setvelocity [x] [y] [z]");

    NPC_SetVelocity(npcid, x, y, z);
    SendSuccessMessage(playerid, "NPC %d velocity set to %.2f, %.2f, %.2f", npcid, x, y, z);
    return 1;
}

CMD:toggleinvulnerable(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:invulnerable = NPC_IsInvulnerable(npcid);
    NPC_SetInvulnerable(npcid, !invulnerable);
    SendSuccessMessage(playerid, "NPC %d invulnerable: %s", npcid, !invulnerable ? "Enabled" : "Disabled");

    return 1;
}

CMD:setkeys(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    // updown and leftright are optional (0 if left out).
    new keys, updown, leftright;
    if (sscanf(params, "iI(0)I(0)", keys, updown, leftright))
        return SendUsageMessage(playerid, "/setkeys [keys] [updown] [leftright]");

    NPC_SetKeys(npcid, updown, leftright, keys);
    SendSuccessMessage(playerid, "NPC %d keys: keys=%d, ud=%d, lr=%d", npcid, keys, updown, leftright);
    return 1;
}

CMD:setinterior(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new interiorid;
    if (sscanf(params, "i", interiorid))
        return SendUsageMessage(playerid, "/setinterior [interiorid]");
    if (interiorid < 0 || interiorid > 255)
        return SendErrorMessage(playerid, "Interior ID must be between 0 and 255.");

    NPC_SetInterior(npcid, interiorid);
    SendSuccessMessage(playerid, "NPC %d interior set to %d", npcid, interiorid);

    return 1;
}

CMD:setvirtualworld(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new vw;
    if (sscanf(params, "i", vw))
        return SendUsageMessage(playerid, "/setvirtualworld [vw]");
    if (vw < 0)
        return SendErrorMessage(playerid, "Virtual world must be positive.");

    NPC_SetVirtualWorld(npcid, vw);
    SendSuccessMessage(playerid, "NPC %d virtual world set to %d", npcid, vw);

    return 1;
}

CMD:setfightingstyle(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new styleid;
    if (sscanf(params, "i", styleid))
        return SendUsageMessage(playerid, "/setfightingstyle [styleid]");
    // Valid fighting styles: 4, 5, 6, 7, 15, 16
    if (styleid != 4 && styleid != 5 && styleid != 6 && styleid != 7 && styleid != 15 && styleid != 16)
        return SendErrorMessage(playerid, "Invalid style. Valid: 4(Normal), 5(Boxing), 6(KungFu), 7(KneeHead), 15(GrabKick), 16(Elbow)");

    NPC_SetFightingStyle(npcid, FIGHT_STYLE:styleid);
    SendSuccessMessage(playerid, "NPC %d fighting style set to %d", npcid, styleid);

    return 1;
}

CMD:setskin(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new skinid;
    if (sscanf(params, "i", skinid))
        return SendUsageMessage(playerid, "/setskin [skinid]");
    if (skinid < 0 || skinid > 311)
        return SendErrorMessage(playerid, "Skin ID must be between 0 and 311.");

    NPC_SetSkin(npcid, skinid);
    SendSuccessMessage(playerid, "NPC %d skin set to %d", npcid, skinid);

    return 1;
}

CMD:resetsurfing(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    NPC_ResetSurfingData(npcid);
    SendSuccessMessage(playerid, "NPC %d surfing data has been reset.", npcid);
    return 1;
}

CMD:setweaponaccuracy(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weapon = NPC_GetWeapon(npcid);
    new Float:accuracy;
    if (sscanf(params, "f", accuracy))
        return SendUsageMessage(playerid, "/setweaponaccuracy [accuracy]");

    NPC_SetWeaponAccuracy(npcid, WEAPON:weapon, accuracy);
    SendSuccessMessage(playerid, "NPC %d weapon %d accuracy set to %.2f", npcid, weapon, accuracy);
    return 1;
}

CMD:setweaponclipsize(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weapon = NPC_GetWeapon(npcid);
    new clipsize;
    if (sscanf(params, "i", clipsize))
        return SendUsageMessage(playerid, "/setweaponclipsize [clipsize]");

    NPC_SetWeaponClipSize(npcid, WEAPON:weapon, clipsize);
    SendSuccessMessage(playerid, "NPC %d weapon %d clip size set to %d", npcid, weapon, clipsize);
    return 1;
}

CMD:setweaponreloadtime(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weapon = NPC_GetWeapon(npcid);
    new reloadtime;
    if (sscanf(params, "i", reloadtime))
        return SendUsageMessage(playerid, "/setweaponreloadtime [reloadtime]");

    NPC_SetWeaponReloadTime(npcid, WEAPON:weapon, reloadtime);
    SendSuccessMessage(playerid, "NPC %d weapon %d reload time set to %d ms", npcid, weapon, reloadtime);
    return 1;
}

CMD:setweaponskill(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new level;
    if (sscanf(params, "i", level))
        return SendUsageMessage(playerid, "/setweaponskill [level]");

    NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL_PISTOL, level);
    NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL_PISTOL_SILENCED, level);
    NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL_DESERT_EAGLE, level);
    NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL_SHOTGUN, level);
    NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL_MICRO_UZI, level);
    NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL_MP5, level);
    NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL_AK47, level);
    NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL_M4, level);
    NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL_SNIPERRIFLE, level);

    SendSuccessMessage(playerid, "NPC %d all weapon skills set to %d", npcid, level);
    return 1;
}

CMD:setweaponshoottime(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weapon = NPC_GetWeapon(npcid);
    new shoottime;
    if (sscanf(params, "i", shoottime))
        return SendUsageMessage(playerid, "/setweaponshoottime [shoottime]");

    NPC_SetWeaponShootTime(npcid, WEAPON:weapon, shoottime);
    SendSuccessMessage(playerid, "NPC %d weapon %d shoot time set to %d ms", npcid, weapon, shoottime);
    return 1;
}

CMD:setweaponstate(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new weaponstate;
    if (sscanf(params, "i", weaponstate))
        return SendUsageMessage(playerid, "/setweaponstate [weaponstate]");


    // WEAPONSTATE_UNKNOWN (-1) to WEAPONSTATE_RELOADING (3).
    if (!(-1 <= weaponstate <= 3))
        return SendErrorMessage(playerid, "Weapon states go from -1 (unknown) to 3 (reloading).");

    new state_name[32];
    Npc_GetWeaponStateName(weaponstate, state_name);
    NPC_SetWeaponState(npcid, WEAPONSTATE:weaponstate);
    SendSuccessMessage(playerid, "NPC %d weapon state set to: %s (%d)", npcid, state_name, weaponstate);
    return 1;
}

CMD:facepos(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:x, Float:y, Float:z;
    if (sscanf(params, "fff", x, y, z))
        return SendUsageMessage(playerid, "/facepos [x] [y] [z]");

    if (!NPC_SetAngleToPos(npcid, x, y, z))
        return SendErrorMessage(playerid, "NPC %d can't turn.", npcid);

    new Float:angle;
    NPC_GetFacingAngle(npcid, angle);
    SendSuccessMessage(playerid, "NPC %d now faces %.2f, %.2f, %.2f (angle %.1f)", npcid, x, y, z, angle);
    return 1;
}

CMD:faceme(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    if (!NPC_SetAngleToPlayer(npcid, playerid))
        return SendErrorMessage(playerid, "NPC %d can't turn to you.", npcid);

    new Float:angle;
    NPC_GetFacingAngle(npcid, angle);
    SendSuccessMessage(playerid, "NPC %d now faces you (angle %.1f)", npcid, angle);
    return 1;
}
