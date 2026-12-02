/*
    !        neufox's OMP Test Bench: NPC Playground Tests
    *        Created by itsneufox

    ?        Description:
             NPCs are real in the test server (only players are simulated),
             so these tests make real NPCs and run every NPC command on them.
             They use simulated players 1 and 2 and wait for server ticks
             (NPCs are destroyed a tick later), so they run on their own
             "thread" (Npc_Test_Run) while the other module tests go on.

             Then every native in omp_npc.inc is called directly and checked
             against its docs page (Npc_TestNatives). Where open.mp 1.6.7 does
             something else, the check says what it really does, with a
             "docs:" comment. At most three NPCs at once, all destroyed.
*/
static const Npc_TestCommands[][] = {
        "aim", "aimfire", "hostile", "guard", "friendly", "applydance",
        "setdance", "getanim", "resetanim", "npcshoot", "npcmeleeattack", "npcstopmelee",
        "checkarmour", "checkammo", "checkclip", "checkfacingangle", "checkrot", "checkskin",
        "checkcustomskin", "checkspecialaction", "checksurfingobject", "checksurfingplayerobject", "checksurfingvehicle", "checksurfingoffset",
        "checkvehicle", "checkvehicleid", "checkvehicleseat", "checkvehicletrainspeed", "checkvelocity", "checkvirtualworld",
        "checkweapon", "checkweaponaccuracy", "checkweaponactualclipsize", "checkweaponactualreloadtime", "checkweaponclipsize", "checkweaponreloadtime",
        "checkweaponskill", "checkweaponshoottime", "checkweaponstate", "checkpathpointinrange", "checkaiming", "checkaimingat",
        "checkwhonpcaiming", "checkanystreamedin", "checkdead", "checkenteringvehicle", "checkinfiniteammo", "checkinvulnerable",
        "checkmeleeattacking", "checkmoving", "checkmovingtowardme", "checkwhonpcmoving", "checkplayingplayback", "checkplaybackpaused",
        "checknodeopen", "checkplayingnode", "checknodepaused", "checkreloadenabled", "checkreloading", "checkshooting",
        "checkspawned", "checkstreamedin", "checkvalid", "checkvalidpath", "checkvalidrecord", "checksirenused",
        "checkrecordcount", "checknodetype", "checknodepointpos", "checknodepointcount", "checknodeinfo", "checkvehiclegearstate",
        "checkvehiclehealth", "checkvehiclehydra", "checkfightingstyle", "checkhealth", "checkinterior", "checkkeys",
        "checkpathcount", "checkpathpoint", "checkpathpointcount", "checkpos", "checkposmovingto", "createnpc",
        "createunarmednpc", "destroynpc", "respawnnpc", "claimnpc", "countnpcs", "npckill",
        "createpatrol", "clearpatrol", "deletepatrol", "addpatrolpos", "removepatrolpoint", "startpatrol",
        "startplayback", "startplaybackex", "stopplayback", "pauseplayback", "npcloadrecord", "npcunloadrecord",
        "npcunloadallrecords", "npcmove", "npcmovetoplayer", "npcstopmove", "npcopennode", "npcclosenode",
        "npcpausenode", "npcresumenode", "npcstopnode", "npcsetnodepoint", "npcchangenode", "npcupdatenodepoint",
        "npcplaynode", "toggleinfiniteammo", "togglereload", "setweapon", "setammo", "setammoclip",
        "sethealth", "setarmour", "setfacingangle", "setposhere", "setrandomrot", "setspecialaction",
        "setsurfingobject", "setsurfingoffset", "setsurfingplayerobject", "setsurfingvehicle", "setvehiclegearstate", "setvehiclehealth",
        "sethydrathrusters", "settrainspeed", "setvelocity", "toggleinvulnerable", "setkeys", "setinterior",
        "setvirtualworld", "setfightingstyle", "setskin", "resetsurfing", "setweaponaccuracy", "setweaponclipsize",
        "setweaponreloadtime", "setweaponskill", "setweaponshoottime", "setweaponstate", "npcenterbike", "npcentercar",
        "npcentertrain", "npcenterhydra", "npcexit", "checkenterveh", "stopcheckenterveh", "npcusesiren",
        "npcputinvehicle", "npcremovefromvehicle", "npchelp", "playgroundstatus",
        "facepos", "faceme", "clearanim", "setvehiclepos", "setvehiclerot", "checkvehiclepos",
        "checkvehiclerot", "checkenteringvehicleid", "npcdestroyallpaths"
};

// ==============================================================================================================================================================
// Every NPC native, called directly and checked against its open.mp docs page
// (docs/scripting/functions/NPC_*.md). Where open.mp 1.6.7 does something else,
// the test checks what it really does and says so in a "docs:" comment.
// ==============================================================================================================================================================

// Where the native tests put their NPCs (away from the command tests).
#define NPC_TEST_X                  (1650.0)
#define NPC_TEST_Y                  (-2350.0)
#define NPC_TEST_Z                  (13.5)

// The node file the node tests write (and remove again): node 63, two points.
#define NPC_TEST_NODE               (63)
#define NPC_TEST_NODE_FILE          "NPCs/nodes/NODES63.DAT"

static stock bool:Npc_TestNear(const Float:value, const Float:expected, const Float:range = 0.01)
{
    return floatabs(value - expected) <= range;
}

// A spawned NPC for the native tests, or INVALID_NPC_ID.
static stock Npc_TestSpawn(const name[], const Float:x, const Float:y, const Float:z)
{
    new const npcid = NPC_Create(name);
    if (!(0 <= npcid < MAX_NPCS) || !NPC_IsValid(npcid))
    {
        return INVALID_NPC_ID;
    }
    NPC_Spawn(npcid);
    NPC_SetPos(npcid, x, y, z);
    return npcid;
}

// Every native that takes an NPC ID, with an ID that isn't an NPC.
static stock Npc_TestBadNpc(const npcid)
{
    new Float:x, Float:y, Float:z, a, b, c, d, Float:f, bool:l1, bool:l2, bool:l3, bool:l4;

    // Core
    Test_Check(!NPC_IsValid(npcid), "npcs: NPC_IsValid(bad) is false");
    Test_Check(!NPC_Destroy(npcid), "npcs: NPC_Destroy(bad) is false");
    Test_Check(!NPC_IsDead(npcid), "npcs: NPC_IsDead(bad) is false");
    Test_Check(!NPC_Spawn(npcid), "npcs: NPC_Spawn(bad) is false");
    Test_Check(!NPC_Respawn(npcid), "npcs: NPC_Respawn(bad) is false");
    Test_Check(!NPC_IsSpawned(npcid), "npcs: NPC_IsSpawned(bad) is false");

    // Position and movement
    Test_Check(!NPC_SetPos(npcid, 1.0, 2.0, 3.0), "npcs: NPC_SetPos(bad) is false");
    Test_Check(!NPC_GetPos(npcid, x, y, z), "npcs: NPC_GetPos(bad) is false");
    Test_Check(!NPC_SetVehiclePos(npcid, 1.0, 2.0, 3.0), "npcs: NPC_SetVehiclePos(bad) is false");
    Test_Check(!NPC_GetVehiclePos(npcid, x, y, z), "npcs: NPC_GetVehiclePos(bad) is false");
    Test_Check(!NPC_SetRot(npcid, 0.0, 0.0, 90.0), "npcs: NPC_SetRot(bad) is false");
    Test_Check(!NPC_GetRot(npcid, x, y, z), "npcs: NPC_GetRot(bad) is false");
    Test_Check(!NPC_SetVehicleRot(npcid, 0.0, 0.0, 90.0), "npcs: NPC_SetVehicleRot(bad) is false");
    Test_Check(!NPC_GetVehicleRot(npcid, x, y, z), "npcs: NPC_GetVehicleRot(bad) is false");
    Test_Check(!NPC_SetFacingAngle(npcid, 90.0), "npcs: NPC_SetFacingAngle(bad) is false");
    Test_Check(!NPC_GetFacingAngle(npcid, f), "npcs: NPC_GetFacingAngle(bad) is false");
    Test_Check(!NPC_SetAngleToPos(npcid, 1.0, 2.0, 3.0), "npcs: NPC_SetAngleToPos(bad) is false");
    Test_Check(!NPC_SetAngleToPlayer(npcid, 0), "npcs: NPC_SetAngleToPlayer(bad) is false");
    Test_Check(!NPC_SetVirtualWorld(npcid, 5), "npcs: NPC_SetVirtualWorld(bad) is false");
    // docs: "Returns the virtual world ID, or 0 on error."
    Test_Check(NPC_GetVirtualWorld(npcid) == 0, "npcs: NPC_GetVirtualWorld(bad) is 0");
    Test_Check(!NPC_Move(npcid, 1.0, 2.0, 3.0), "npcs: NPC_Move(bad) is false");
    Test_Check(!NPC_MoveToPlayer(npcid, 0), "npcs: NPC_MoveToPlayer(bad) is false");
    Test_Check(!NPC_StopMove(npcid), "npcs: NPC_StopMove(bad) is false");
    Test_Check(!NPC_IsMoving(npcid), "npcs: NPC_IsMoving(bad) is false");
    Test_Check(!NPC_IsMovingToPlayer(npcid, 0), "npcs: NPC_IsMovingToPlayer(bad) is false");
    Test_Check(!NPC_SetVelocity(npcid, 1.0, 1.0, 1.0), "npcs: NPC_SetVelocity(bad) is false");
    Test_Check(!NPC_GetVelocity(npcid, x, y, z), "npcs: NPC_GetVelocity(bad) is false");
    Test_Check(!NPC_GetPosMovingTo(npcid, x, y, z), "npcs: NPC_GetPosMovingTo(bad) is false");

    // Appearance
    Test_Check(!NPC_SetSkin(npcid, 1), "npcs: NPC_SetSkin(bad) is false");
    // docs: "or -1 if invalid"; open.mp 1.6.7 returns 0 (skin 0 is CJ).
    Test_Check(NPC_GetSkin(npcid) == 0, "npcs: NPC_GetSkin(bad) is 0");
    // docs: "-1 if ... the NPC is invalid"; open.mp 1.6.7 returns 0.
    Test_Check(NPC_GetCustomSkin(npcid) == 0, "npcs: NPC_GetCustomSkin(bad) is 0");
    Test_Check(!NPC_IsStreamedIn(npcid, 0), "npcs: NPC_IsStreamedIn(bad) is false");
    Test_Check(!NPC_IsAnyStreamedIn(npcid), "npcs: NPC_IsAnyStreamedIn(bad) is false");
    Test_Check(!NPC_SetInterior(npcid, 1), "npcs: NPC_SetInterior(bad) is false");
    Test_Check(NPC_GetInterior(npcid) == 0, "npcs: NPC_GetInterior(bad) is 0");

    // Health and combat
    Test_Check(!NPC_SetHealth(npcid, 50.0), "npcs: NPC_SetHealth(bad) is false");
    Test_Check(NPC_GetHealth(npcid) == 0.0, "npcs: NPC_GetHealth(bad) is 0.0");
    Test_Check(!NPC_SetArmour(npcid, 50.0), "npcs: NPC_SetArmour(bad) is false");
    Test_Check(NPC_GetArmour(npcid) == 0.0, "npcs: NPC_GetArmour(bad) is 0.0");
    Test_Check(!NPC_SetInvulnerable(npcid, true), "npcs: NPC_SetInvulnerable(bad) is false");
    Test_Check(!NPC_IsInvulnerable(npcid), "npcs: NPC_IsInvulnerable(bad) is false");
    Test_Check(!NPC_Kill(npcid), "npcs: NPC_Kill(bad) is false");

    // Weapons
    Test_Check(!NPC_SetWeapon(npcid, WEAPON_DEAGLE), "npcs: NPC_SetWeapon(bad) is false");
    Test_Check(NPC_GetWeapon(npcid) == WEAPON_FIST, "npcs: NPC_GetWeapon(bad) is 0");
    Test_Check(!NPC_SetAmmo(npcid, 10), "npcs: NPC_SetAmmo(bad) is false");
    Test_Check(NPC_GetAmmo(npcid) == 0, "npcs: NPC_GetAmmo(bad) is 0");
    Test_Check(!NPC_SetAmmoInClip(npcid, 10), "npcs: NPC_SetAmmoInClip(bad) is false");
    Test_Check(NPC_GetAmmoInClip(npcid) == 0, "npcs: NPC_GetAmmoInClip(bad) is 0");
    Test_Check(!NPC_SetKeys(npcid, 0, 0, 4), "npcs: NPC_SetKeys(bad) is false");
    Test_Check(!NPC_GetKeys(npcid, a, b, c), "npcs: NPC_GetKeys(bad) is false");
    Test_Check(!NPC_MeleeAttack(npcid), "npcs: NPC_MeleeAttack(bad) is false");
    Test_Check(!NPC_StopMeleeAttack(npcid), "npcs: NPC_StopMeleeAttack(bad) is false");
    Test_Check(!NPC_IsMeleeAttacking(npcid), "npcs: NPC_IsMeleeAttacking(bad) is false");
    Test_Check(!NPC_SetFightingStyle(npcid, FIGHT_STYLE_BOXING), "npcs: NPC_SetFightingStyle(bad) is false");
    Test_Check(_:NPC_GetFightingStyle(npcid) == 0, "npcs: NPC_GetFightingStyle(bad) is 0");
    Test_Check(!NPC_EnableReloading(npcid, false), "npcs: NPC_EnableReloading(bad) is false");
    Test_Check(!NPC_IsReloadEnabled(npcid), "npcs: NPC_IsReloadEnabled(bad) is false");
    Test_Check(!NPC_IsReloading(npcid), "npcs: NPC_IsReloading(bad) is false");
    Test_Check(!NPC_EnableInfiniteAmmo(npcid, true), "npcs: NPC_EnableInfiniteAmmo(bad) is false");
    Test_Check(!NPC_IsInfiniteAmmoEnabled(npcid), "npcs: NPC_IsInfiniteAmmoEnabled(bad) is false");
    Test_Check(_:NPC_GetWeaponState(npcid) == 0, "npcs: NPC_GetWeaponState(bad) is 0");
    Test_Check(!NPC_SetWeaponState(npcid, WEAPONSTATE_RELOADING), "npcs: NPC_SetWeaponState(bad) is false");
    Test_Check(!NPC_Shoot(npcid, WEAPON_DEAGLE, INVALID_PLAYER_ID, _:BULLET_HIT_TYPE_NONE, 1.0, 2.0, 3.0), "npcs: NPC_Shoot(bad) is false");
    Test_Check(!NPC_IsShooting(npcid), "npcs: NPC_IsShooting(bad) is false");
    Test_Check(!NPC_AimAt(npcid, 1.0, 2.0, 3.0), "npcs: NPC_AimAt(bad) is false");
    Test_Check(!NPC_AimAtPlayer(npcid, 0), "npcs: NPC_AimAtPlayer(bad) is false");
    Test_Check(!NPC_StopAim(npcid), "npcs: NPC_StopAim(bad) is false");
    Test_Check(!NPC_IsAiming(npcid), "npcs: NPC_IsAiming(bad) is false");
    Test_Check(!NPC_IsAimingAtPlayer(npcid, 0), "npcs: NPC_IsAimingAtPlayer(bad) is false");
    // docs: "INVALID_PLAYER_ID if not aiming at anyone"; open.mp 1.6.7 returns 0
    // for a bad NPC ID, which is a valid player ID.
    Test_Check(NPC_GetPlayerAimingAt(npcid) == 0, "npcs: NPC_GetPlayerAimingAt(bad) is 0");
    // docs: "INVALID_PLAYER_ID if not moving toward anyone"; open.mp 1.6.7 returns 0.
    Test_Check(NPC_GetPlayerMovingTo(npcid) == 0, "npcs: NPC_GetPlayerMovingTo(bad) is 0");
    Test_Check(!NPC_SetWeaponAccuracy(npcid, WEAPON_DEAGLE, 0.5), "npcs: NPC_SetWeaponAccuracy(bad) is false");
    // docs: "Returns -1.0 if the NPC ID is invalid"; open.mp 1.6.7 returns 0.0.
    Test_Check(NPC_GetWeaponAccuracy(npcid, WEAPON_DEAGLE) == 0.0, "npcs: NPC_GetWeaponAccuracy(bad) is 0.0");
    Test_Check(!NPC_SetWeaponReloadTime(npcid, WEAPON_DEAGLE, 500), "npcs: NPC_SetWeaponReloadTime(bad) is false");
    Test_Check(NPC_GetWeaponReloadTime(npcid, WEAPON_DEAGLE) == 0, "npcs: NPC_GetWeaponReloadTime(bad) is 0");
    // docs: "or -1 on error"; open.mp 1.6.7 returns 0.
    Test_Check(NPC_GetWeaponActualReloadTime(npcid, WEAPON_DEAGLE) == 0, "npcs: NPC_GetWeaponActualReloadTime(bad) is 0");
    Test_Check(!NPC_SetWeaponShootTime(npcid, WEAPON_DEAGLE, 500), "npcs: NPC_SetWeaponShootTime(bad) is false");
    Test_Check(NPC_GetWeaponShootTime(npcid, WEAPON_DEAGLE) == 0, "npcs: NPC_GetWeaponShootTime(bad) is 0");
    Test_Check(!NPC_SetWeaponClipSize(npcid, WEAPON_DEAGLE, 5), "npcs: NPC_SetWeaponClipSize(bad) is false");
    // docs: "or -1 on error" (both); open.mp 1.6.7 returns 0.
    Test_Check(NPC_GetWeaponClipSize(npcid, WEAPON_DEAGLE) == 0, "npcs: NPC_GetWeaponClipSize(bad) is 0");
    Test_Check(NPC_GetWeaponActualClipSize(npcid, WEAPON_DEAGLE) == 0, "npcs: NPC_GetWeaponActualClipSize(bad) is 0");
    Test_Check(!NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL_PISTOL, 500), "npcs: NPC_SetWeaponSkillLevel(bad) is false");
    // docs: "Returns UNKNOWN_WEAPONSKILL if the NPC is invalid"; open.mp 1.6.7 returns 0.
    Test_Check(NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_PISTOL) == 0, "npcs: NPC_GetWeaponSkillLevel(bad) is 0");

    // Vehicles
    Test_Check(!NPC_EnterVehicle(npcid, 1, 0), "npcs: NPC_EnterVehicle(bad) is false");
    Test_Check(!NPC_ExitVehicle(npcid), "npcs: NPC_ExitVehicle(bad) is false");
    Test_Check(!NPC_PutInVehicle(npcid, 1, 0), "npcs: NPC_PutInVehicle(bad) is false");
    Test_Check(!NPC_RemoveFromVehicle(npcid), "npcs: NPC_RemoveFromVehicle(bad) is false");
    Test_Check(NPC_GetVehicle(npcid) == INVALID_VEHICLE_ID, "npcs: NPC_GetVehicle(bad) is INVALID_VEHICLE_ID");
    Test_Check(NPC_GetVehicleID(npcid) == INVALID_VEHICLE_ID, "npcs: NPC_GetVehicleID(bad) is INVALID_VEHICLE_ID");
    // docs: "or -1 if not in a vehicle"; open.mp 1.6.7 returns 0 (the driver seat) for a bad ID.
    Test_Check(NPC_GetVehicleSeat(npcid) == 0, "npcs: NPC_GetVehicleSeat(bad) is 0");
    Test_Check(NPC_GetEnteringVehicle(npcid) == INVALID_VEHICLE_ID, "npcs: NPC_GetEnteringVehicle(bad) is INVALID_VEHICLE_ID");
    Test_Check(NPC_GetEnteringVehicleID(npcid) == INVALID_VEHICLE_ID, "npcs: NPC_GetEnteringVehicleID(bad) is INVALID_VEHICLE_ID");
    // docs: "or -1 if not entering"; open.mp 1.6.7 returns 0 for a bad ID.
    Test_Check(NPC_GetEnteringVehicleSeat(npcid) == 0, "npcs: NPC_GetEnteringVehicleSeat(bad) is 0");
    Test_Check(!NPC_IsEnteringVehicle(npcid), "npcs: NPC_IsEnteringVehicle(bad) is false");
    Test_Check(!NPC_UseVehicleSiren(npcid, true), "npcs: NPC_UseVehicleSiren(bad) is false");
    Test_Check(!NPC_IsVehicleSirenUsed(npcid), "npcs: NPC_IsVehicleSirenUsed(bad) is false");
    Test_Check(!NPC_SetVehicleHealth(npcid, 500.0), "npcs: NPC_SetVehicleHealth(bad) is false");
    Test_Check(NPC_GetVehicleHealth(npcid) == 0.0, "npcs: NPC_GetVehicleHealth(bad) is 0.0");
    Test_Check(!NPC_SetVehicleHydraThrusters(npcid, 1), "npcs: NPC_SetVehicleHydraThrusters(bad) is false");
    // docs: "-1 if not in a Hydra"; open.mp 1.6.7 returns 0 for a bad ID.
    Test_Check(NPC_GetVehicleHydraThrusters(npcid) == 0, "npcs: NPC_GetVehicleHydraThrusters(bad) is 0");
    Test_Check(!NPC_SetVehicleGearState(npcid, LANDING_GEAR_STATE_UP), "npcs: NPC_SetVehicleGearState(bad) is false");
    Test_Check(NPC_GetVehicleGearState(npcid) == LANDING_GEAR_STATE_DOWN, "npcs: NPC_GetVehicleGearState(bad) is 0");
    Test_Check(!NPC_SetVehicleTrainSpeed(npcid, 0.5), "npcs: NPC_SetVehicleTrainSpeed(bad) is false");
    Test_Check(NPC_GetVehicleTrainSpeed(npcid) == 0.0, "npcs: NPC_GetVehicleTrainSpeed(bad) is 0.0");

    // Animations
    Test_Check(!NPC_ResetAnimation(npcid), "npcs: NPC_ResetAnimation(bad) is false");
    Test_Check(!NPC_SetAnimation(npcid, 1, 4.1, false, false, false, false, 0), "npcs: NPC_SetAnimation(bad) is false");
    Test_Check(!NPC_GetAnimation(npcid, a, f, l1, l2, l3, l4, d), "npcs: NPC_GetAnimation(bad) is false");
    Test_Check(!NPC_ApplyAnimation(npcid, "DANCING", "dnce_M_a", 4.1, true, false, false, false, 0), "npcs: NPC_ApplyAnimation(bad) is false");
    Test_Check(!NPC_ClearAnimations(npcid), "npcs: NPC_ClearAnimations(bad) is false");
    Test_Check(!NPC_SetSpecialAction(npcid, SPECIAL_ACTION_HANDSUP), "npcs: NPC_SetSpecialAction(bad) is false");
    Test_Check(NPC_GetSpecialAction(npcid) == SPECIAL_ACTION_NONE, "npcs: NPC_GetSpecialAction(bad) is SPECIAL_ACTION_NONE");

    // Playback
    Test_Check(!NPC_StartPlayback(npcid, "TRAIN_UNITY_TO_MARKET"), "npcs: NPC_StartPlayback(bad) is false");
    Test_Check(!NPC_StartPlaybackEx(npcid, 0), "npcs: NPC_StartPlaybackEx(bad) is false");
    Test_Check(!NPC_StopPlayback(npcid), "npcs: NPC_StopPlayback(bad) is false");
    Test_Check(!NPC_PausePlayback(npcid, true), "npcs: NPC_PausePlayback(bad) is false");
    Test_Check(!NPC_IsPlayingPlayback(npcid), "npcs: NPC_IsPlayingPlayback(bad) is false");
    Test_Check(!NPC_IsPlaybackPaused(npcid), "npcs: NPC_IsPlaybackPaused(bad) is false");

    // Surfing
    Test_Check(!NPC_SetSurfingOffsets(npcid, 1.0, 1.0, 1.0), "npcs: NPC_SetSurfingOffsets(bad) is false");
    Test_Check(!NPC_GetSurfingOffsets(npcid, x, y, z), "npcs: NPC_GetSurfingOffsets(bad) is false");
    Test_Check(!NPC_SetSurfingVehicle(npcid, 1), "npcs: NPC_SetSurfingVehicle(bad) is false");
    Test_Check(NPC_GetSurfingVehicle(npcid) == INVALID_VEHICLE_ID, "npcs: NPC_GetSurfingVehicle(bad) is INVALID_VEHICLE_ID");
    Test_Check(!NPC_SetSurfingObject(npcid, 1), "npcs: NPC_SetSurfingObject(bad) is false");
    Test_Check(NPC_GetSurfingObject(npcid) == INVALID_OBJECT_ID, "npcs: NPC_GetSurfingObject(bad) is INVALID_OBJECT_ID");
    Test_Check(!NPC_SetSurfingPlayerObject(npcid, 1), "npcs: NPC_SetSurfingPlayerObject(bad) is false");
    Test_Check(NPC_GetSurfingPlayerObject(npcid) == INVALID_OBJECT_ID, "npcs: NPC_GetSurfingPlayerObject(bad) is INVALID_OBJECT_ID");
    Test_Check(!NPC_ResetSurfingData(npcid), "npcs: NPC_ResetSurfingData(bad) is false");

    // Paths and nodes that take an NPC
    // docs: "Returns -1 if the NPC is not following a path"; open.mp 1.6.7 returns 0 for a bad ID.
    Test_Check(NPC_GetCurrentPathPointIndex(npcid) == 0, "npcs: NPC_GetCurrentPathPointIndex(bad) is 0");
    Test_Check(!NPC_MoveByPath(npcid, 0), "npcs: NPC_MoveByPath(bad) is false");
    Test_Check(!NPC_PlayNode(npcid, 0), "npcs: NPC_PlayNode(bad) is false");
    Test_Check(!NPC_StopPlayingNode(npcid), "npcs: NPC_StopPlayingNode(bad) is false");
    Test_Check(!NPC_PausePlayingNode(npcid), "npcs: NPC_PausePlayingNode(bad) is false");
    Test_Check(!NPC_ResumePlayingNode(npcid), "npcs: NPC_ResumePlayingNode(bad) is false");
    Test_Check(!NPC_IsPlayingNode(npcid), "npcs: NPC_IsPlayingNode(bad) is false");
    Test_Check(NPC_ChangeNode(npcid, 0, 0) == 0, "npcs: NPC_ChangeNode(bad) is 0");
    Test_Check(!NPC_IsPlayingNodePaused(npcid), "npcs: NPC_IsPlayingNodePaused(bad) is false");
    Test_Check(!NPC_UpdateNodePoint(npcid, 0), "npcs: NPC_UpdateNodePoint(bad) is false");
    return 1;
}

// The point an NPC walks to before opening a car door (NPC_EnterVehicle -> NPC_GetPosMovingTo).
static stock Npc_Test_DoorTarget(const npcid)
{
    new const Float:cx = NPC_TEST_X + 20.0, Float:cy = NPC_TEST_Y, Float:cz = NPC_TEST_Z;
    new const infernus = CreateVehicle(411, cx, cy, cz, 350.0, -1, -1, -1);
    new Float:x, Float:y, Float:z;
    NPC_SetPos(npcid, cx, cy - 6.0, cz);
    Test_Check(NPC_EnterVehicle(npcid, infernus, 0), "npcs: NPC_EnterVehicle is true");
    Test_Check(!!NPC_GetPosMovingTo(npcid, x, y, z), "npcs: NPC_GetPosMovingTo is true while walking to the door");
    // Car at heading 350, driver door. open.mp 1.6.7 turns the door offset by only 90% of the
    // heading (pi/200 instead of pi/180) and uses one fixed offset for every model, so the
    // target is (-1.655, +0.877, -0.210) from the car. With the per-model door fix it becomes
    // about (-1.870, -0.132, +0.485): update these numbers when that ships.
    Test_Check(Npc_TestNear(x - cx, -1.655, 0.02) && Npc_TestNear(y - cy, 0.877, 0.02) && Npc_TestNear(z - cz, -0.210, 0.02), "npcs: NPC_EnterVehicle walks to the 1.6.7 door point");
    NPC_StopMove(npcid);
    DestroyVehicle(infernus);
    return 1;
}

// Core: create, spawn, respawn, kill, list.
static stock Npc_TestCore(const npcid, const other)
{
    Test_Check(NPC_IsValid(npcid) && NPC_IsSpawned(npcid), "npcs: NPC_Create + NPC_Spawn make a spawned NPC");
    Test_Check(!NPC_IsDead(npcid), "npcs: NPC_IsDead is false for a new NPC");

    // NPC_Create: names follow player name rules.
    new const bad_name = NPC_Create("");
    Test_Check(!NPC_IsValid(bad_name), "npcs: NPC_Create with an empty name fails");
    if (NPC_IsValid(bad_name)) NPC_Destroy(bad_name);
    new const twin = NPC_Create("NpcTest_A");
    Test_Check(!NPC_IsValid(twin), "npcs: NPC_Create with a name in use fails");
    if (NPC_IsValid(twin)) NPC_Destroy(twin);

    // An NPC that was created but not spawned.
    new const unspawned = NPC_Create("NpcTest_Unspawned");
    Test_Check(NPC_IsValid(unspawned) && !NPC_IsSpawned(unspawned), "npcs: NPC_IsSpawned is false before NPC_Spawn");
    Test_Check(NPC_Spawn(unspawned) && NPC_IsSpawned(unspawned), "npcs: NPC_Spawn spawns it");
    Test_Check(!!NPC_Destroy(unspawned), "npcs: NPC_Destroy is true for a real NPC");
    // docs: "the ID becomes invalid after destruction"; open.mp 1.6.7 frees it a tick later.
    Test_Check(NPC_IsValid(unspawned), "npcs: NPC_IsValid is still true right after NPC_Destroy");

    new list[MAX_PLAYERS], found_a, found_b;
    new const count = NPC_GetAll(list);
    for (new i; i < count && i < sizeof(list); i++)
    {
        if (list[i] == npcid) found_a = 1;
        if (list[i] == other) found_b = 1;
    }
    Test_Check(count >= 2 && found_a && found_b, "npcs: NPC_GetAll lists both NPCs");
    // docs: "Returns the number of NPCs found"; open.mp 1.6.7 returns one more
    // than the array size when there are more NPCs than fit (it fills only the array).
    new small[1] = { INVALID_NPC_ID };
    Test_Check(NPC_GetAll(small) == sizeof(small) + 1 && (small[0] == npcid || small[0] == other || NPC_IsValid(small[0])), "npcs: NPC_GetAll with a small array");

    Test_Check(!!NPC_Kill(npcid, INVALID_PLAYER_ID, REASON_SUICIDE), "npcs: NPC_Kill is true");
    Test_Check(NPC_IsDead(npcid), "npcs: NPC_IsDead after NPC_Kill");
    Test_Check(!!NPC_Respawn(npcid), "npcs: NPC_Respawn is true");
    Test_Check(!NPC_IsDead(npcid) && NPC_IsSpawned(npcid), "npcs: NPC_Respawn brings it back");
    NPC_SetPos(npcid, NPC_TEST_X, NPC_TEST_Y, NPC_TEST_Z);
    return 1;
}

// Position, rotation, worlds and movement.
static stock Npc_TestPosition(const npcid, const other)
{
    new Float:x, Float:y, Float:z, Float:angle;

    Test_Check(!!NPC_SetPos(npcid, NPC_TEST_X, NPC_TEST_Y, NPC_TEST_Z), "npcs: NPC_SetPos is true");
    Test_Check(!!NPC_GetPos(npcid, x, y, z), "npcs: NPC_GetPos is true");
    Test_Check(Npc_TestNear(x, NPC_TEST_X) && Npc_TestNear(y, NPC_TEST_Y) && Npc_TestNear(z, NPC_TEST_Z), "npcs: NPC_SetPos -> NPC_GetPos");

    Test_Check(!!NPC_SetFacingAngle(npcid, 90.0), "npcs: NPC_SetFacingAngle is true");
    Test_Check(!!NPC_GetFacingAngle(npcid, angle), "npcs: NPC_GetFacingAngle is true");
    Test_Check(Npc_TestNear(angle, 90.0, 0.1), "npcs: NPC_SetFacingAngle -> NPC_GetFacingAngle");

    Test_Check(!!NPC_SetRot(npcid, 0.0, 0.0, 45.0), "npcs: NPC_SetRot is true");
    Test_Check(!!NPC_GetRot(npcid, x, y, z), "npcs: NPC_GetRot is true");
    Test_Check(Npc_TestNear(z, 45.0, 0.1) && Npc_TestNear(x, 0.0, 0.1) && Npc_TestNear(y, 0.0, 0.1), "npcs: NPC_SetRot -> NPC_GetRot");
    NPC_GetFacingAngle(npcid, angle);
    Test_Check(Npc_TestNear(angle, 45.0, 0.1), "npcs: NPC_SetRot's Z is the facing angle");

    // GTA angles: north is 0, west is 90.
    Test_Check(!!NPC_SetAngleToPos(npcid, NPC_TEST_X, NPC_TEST_Y + 10.0, NPC_TEST_Z), "npcs: NPC_SetAngleToPos is true");
    NPC_GetFacingAngle(npcid, angle);
    Test_Check(Npc_TestNear(angle, 0.0, 0.1) || Npc_TestNear(angle, 360.0, 0.1), "npcs: NPC_SetAngleToPos north faces 0");
    NPC_SetAngleToPos(npcid, NPC_TEST_X - 10.0, NPC_TEST_Y, NPC_TEST_Z + 50.0);
    NPC_GetFacingAngle(npcid, angle);
    Test_Check(Npc_TestNear(angle, 90.0, 0.1), "npcs: NPC_SetAngleToPos west faces 90 (height ignored)");
    NPC_GetPos(npcid, x, y, z);
    Test_Check(Npc_TestNear(x, NPC_TEST_X) && Npc_TestNear(y, NPC_TEST_Y), "npcs: NPC_SetAngleToPos doesn't move the NPC");

    // The other NPC stands 5 m east: GTA angle 270.
    NPC_SetPos(other, NPC_TEST_X + 5.0, NPC_TEST_Y, NPC_TEST_Z);
    Test_Check(!!NPC_SetAngleToPlayer(npcid, other), "npcs: NPC_SetAngleToPlayer is true for a real player");
    NPC_GetFacingAngle(npcid, angle);
    Test_Check(Npc_TestNear(angle, 270.0, 0.1), "npcs: NPC_SetAngleToPlayer faces the player");
    Test_Check(!NPC_SetAngleToPlayer(npcid, INVALID_PLAYER_ID), "npcs: NPC_SetAngleToPlayer is false for an invalid player");

    Test_Check(!!NPC_SetVirtualWorld(npcid, 77), "npcs: NPC_SetVirtualWorld is true");
    Test_Check(NPC_GetVirtualWorld(npcid) == 77, "npcs: NPC_SetVirtualWorld -> NPC_GetVirtualWorld");
    NPC_SetVirtualWorld(npcid, 0);
    Test_Check(NPC_GetVirtualWorld(npcid) == 0, "npcs: back to virtual world 0");
    Test_Check(!!NPC_SetInterior(npcid, 3), "npcs: NPC_SetInterior is true");
    Test_Check(NPC_GetInterior(npcid) == 3, "npcs: NPC_SetInterior -> NPC_GetInterior");
    NPC_SetInterior(npcid, 0);
    Test_Check(NPC_GetInterior(npcid) == 0, "npcs: back to interior 0");

    Test_Check(!!NPC_SetVelocity(npcid, 0.25, -0.5, 0.125), "npcs: NPC_SetVelocity is true");
    Test_Check(!!NPC_GetVelocity(npcid, x, y, z), "npcs: NPC_GetVelocity is true");
    // docs: NPC_GetVelocity gets the velocity; open.mp 1.6.7 gives the NPC's position instead.
    Test_Check(Npc_TestNear(x, NPC_TEST_X) && Npc_TestNear(y, NPC_TEST_Y) && Npc_TestNear(z, NPC_TEST_Z), "npcs: NPC_GetVelocity gives the position");
    NPC_SetVelocity(npcid, 0.0, 0.0, 0.0);
    NPC_SetPos(npcid, NPC_TEST_X, NPC_TEST_Y, NPC_TEST_Z);

    // Moving to a point.
    Test_Check(!NPC_IsMoving(npcid), "npcs: NPC_IsMoving is false when standing");
    Test_Check(!!NPC_Move(npcid, NPC_TEST_X, NPC_TEST_Y + 20.0, NPC_TEST_Z, NPC_MOVE_TYPE_JOG), "npcs: NPC_Move is true");
    Test_Check(NPC_IsMoving(npcid), "npcs: NPC_IsMoving after NPC_Move");
    Test_Check(!!NPC_GetPosMovingTo(npcid, x, y, z), "npcs: NPC_GetPosMovingTo is true");
    Test_Check(Npc_TestNear(x, NPC_TEST_X) && Npc_TestNear(y, NPC_TEST_Y + 20.0) && Npc_TestNear(z, NPC_TEST_Z), "npcs: NPC_GetPosMovingTo is the target");
    Test_Check(NPC_GetPlayerMovingTo(npcid) == INVALID_PLAYER_ID, "npcs: NPC_GetPlayerMovingTo is INVALID_PLAYER_ID when moving to a point");
    Test_Check(NPC_StopMove(npcid), "npcs: NPC_StopMove is true");
    Test_Check(!NPC_IsMoving(npcid), "npcs: NPC_StopMove stops it");
    Test_Check(NPC_StopMove(npcid), "npcs: NPC_StopMove is true when not moving");

    // Following a player (the other NPC: simulated players aren't in the real pool).
    Test_Check(!!NPC_MoveToPlayer(npcid, other, NPC_MOVE_TYPE_WALK), "npcs: NPC_MoveToPlayer is true");
    Test_Check(NPC_IsMovingToPlayer(npcid, other), "npcs: NPC_IsMovingToPlayer after NPC_MoveToPlayer");
    // docs: "Returns false if the NPC is ... moving toward a different target";
    // open.mp 1.6.7 ignores playerid: true for any real player while following.
    Test_Check(NPC_IsMovingToPlayer(npcid, npcid), "npcs: NPC_IsMovingToPlayer is true for another real player too");
    Test_Check(!NPC_IsMovingToPlayer(npcid, 1), "npcs: NPC_IsMovingToPlayer is false for a player who isn't there");
    Test_Check(NPC_GetPlayerMovingTo(npcid) == other, "npcs: NPC_GetPlayerMovingTo is the player");
    Test_Check(!NPC_MoveToPlayer(npcid, INVALID_PLAYER_ID), "npcs: NPC_MoveToPlayer is false for an invalid player");
    NPC_StopMove(npcid);
    Test_Check(!NPC_IsMovingToPlayer(npcid, other) && NPC_GetPlayerMovingTo(npcid) == INVALID_PLAYER_ID, "npcs: NPC_StopMove stops following");
    NPC_SetPos(npcid, NPC_TEST_X, NPC_TEST_Y, NPC_TEST_Z);
    return 1;
}

// Skin, streaming, health, armour.
static stock Npc_TestAppearance(const npcid, const other)
{
    Test_Check(!!NPC_SetSkin(npcid, 250), "npcs: NPC_SetSkin is true");
    Test_Check(NPC_GetSkin(npcid) == 250, "npcs: NPC_SetSkin -> NPC_GetSkin");
    // docs: "-1 if the NPC has no custom skin set"; open.mp 1.6.7 returns 0.
    Test_Check(NPC_GetCustomSkin(npcid) == 0, "npcs: NPC_GetCustomSkin is 0 without a custom skin");

    // Simulated players aren't real, so nobody can see the NPC.
    Test_Check(!NPC_IsStreamedIn(npcid, 1), "npcs: NPC_IsStreamedIn is false for a player who isn't there");
    Test_Check(!NPC_IsStreamedIn(npcid, other), "npcs: NPC_IsStreamedIn is false for another NPC");
    Test_Check(!NPC_IsAnyStreamedIn(npcid), "npcs: NPC_IsAnyStreamedIn is false with no real players");

    Test_Check(NPC_GetHealth(npcid) == 100.0, "npcs: NPC_GetHealth is 100 after spawning");
    Test_Check(!!NPC_SetHealth(npcid, 42.5), "npcs: NPC_SetHealth is true");
    Test_Check(NPC_GetHealth(npcid) == 42.5, "npcs: NPC_SetHealth -> NPC_GetHealth");
    // docs: "can be set higher" than 100
    NPC_SetHealth(npcid, 150.0);
    Test_Check(NPC_GetHealth(npcid) == 150.0, "npcs: NPC_SetHealth can go above 100");
    NPC_SetHealth(npcid, 100.0);
    Test_Check(NPC_GetArmour(npcid) == 0.0, "npcs: NPC_GetArmour is 0 after spawning");
    Test_Check(!!NPC_SetArmour(npcid, 33.0), "npcs: NPC_SetArmour is true");
    Test_Check(NPC_GetArmour(npcid) == 33.0, "npcs: NPC_SetArmour -> NPC_GetArmour");
    NPC_SetArmour(npcid, 0.0);

    Test_Check(!NPC_IsInvulnerable(npcid), "npcs: NPCs are vulnerable by default");
    Test_Check(!!NPC_SetInvulnerable(npcid, true), "npcs: NPC_SetInvulnerable is true");
    Test_Check(NPC_IsInvulnerable(npcid), "npcs: NPC_SetInvulnerable(true) -> NPC_IsInvulnerable");
    NPC_SetInvulnerable(npcid, false);
    Test_Check(!NPC_IsInvulnerable(npcid), "npcs: NPC_SetInvulnerable(false) turns it off");
    return 1;
}

// Weapons, ammo, keys, melee, aiming and shooting.
static stock Npc_TestWeapons(const npcid, const other)
{
    Test_Check(NPC_GetWeapon(npcid) == WEAPON_FIST, "npcs: NPC_GetWeapon is 0 (fists) after spawning");
    Test_Check(!!NPC_SetWeapon(npcid, WEAPON_DEAGLE), "npcs: NPC_SetWeapon is true");
    Test_Check(NPC_GetWeapon(npcid) == WEAPON_DEAGLE, "npcs: NPC_SetWeapon -> NPC_GetWeapon");
    Test_Check(!!NPC_SetAmmo(npcid, 70), "npcs: NPC_SetAmmo is true");
    Test_Check(NPC_GetAmmo(npcid) == 70, "npcs: NPC_SetAmmo -> NPC_GetAmmo");

    // Clip size: the Desert Eagle holds 7.
    Test_Check(NPC_GetWeaponActualClipSize(npcid, WEAPON_DEAGLE) == 7, "npcs: NPC_GetWeaponActualClipSize is 7 for a Desert Eagle");
    Test_Check(!!NPC_SetAmmoInClip(npcid, 3), "npcs: NPC_SetAmmoInClip is true");
    Test_Check(NPC_GetAmmoInClip(npcid) == 3, "npcs: NPC_SetAmmoInClip -> NPC_GetAmmoInClip");
    NPC_SetAmmoInClip(npcid, 100);
    Test_Check(NPC_GetAmmoInClip(npcid) <= 7, "npcs: NPC_SetAmmoInClip can't go above the clip size");
    Test_Check(!!NPC_SetWeaponClipSize(npcid, WEAPON_DEAGLE, 5), "npcs: NPC_SetWeaponClipSize is true");
    Test_Check(NPC_GetWeaponClipSize(npcid, WEAPON_DEAGLE) == 5, "npcs: NPC_SetWeaponClipSize -> NPC_GetWeaponClipSize");
    // docs: "Returns the original game clip size ... different from custom clip sizes";
    // open.mp 1.6.7 returns the custom size (capped by the ammo).
    Test_Check(NPC_GetWeaponActualClipSize(npcid, WEAPON_DEAGLE) == 5, "npcs: NPC_GetWeaponActualClipSize follows the custom size");

    new const actual_reload = NPC_GetWeaponActualReloadTime(npcid, WEAPON_DEAGLE);
    Test_Check(actual_reload > 0, "npcs: NPC_GetWeaponActualReloadTime is positive");
    Test_Check(!!NPC_SetWeaponReloadTime(npcid, WEAPON_DEAGLE, 1234), "npcs: NPC_SetWeaponReloadTime is true");
    Test_Check(NPC_GetWeaponReloadTime(npcid, WEAPON_DEAGLE) == 1234, "npcs: NPC_SetWeaponReloadTime -> NPC_GetWeaponReloadTime");
    // docs: "Returns the original game reload time"; open.mp 1.6.7 returns the custom time.
    Test_Check(NPC_GetWeaponActualReloadTime(npcid, WEAPON_DEAGLE) == 1234, "npcs: NPC_GetWeaponActualReloadTime follows the custom time");
    Test_Check(!!NPC_SetWeaponShootTime(npcid, WEAPON_DEAGLE, 321), "npcs: NPC_SetWeaponShootTime is true");
    Test_Check(NPC_GetWeaponShootTime(npcid, WEAPON_DEAGLE) == 321, "npcs: NPC_SetWeaponShootTime -> NPC_GetWeaponShootTime");
    Test_Check(!!NPC_SetWeaponAccuracy(npcid, WEAPON_DEAGLE, 0.5), "npcs: NPC_SetWeaponAccuracy is true");
    Test_Check(Npc_TestNear(NPC_GetWeaponAccuracy(npcid, WEAPON_DEAGLE), 0.5), "npcs: NPC_SetWeaponAccuracy -> NPC_GetWeaponAccuracy");
    // docs: "Returns -1.0 if ... weapon doesn't exist"; open.mp 1.6.7 returns 0.0.
    Test_Check(NPC_GetWeaponAccuracy(npcid, WEAPON:99) == 0.0, "npcs: NPC_GetWeaponAccuracy is 0.0 for a weapon that doesn't exist");

    // NPCs start with every skill at 999 (hitman).
    Test_Check(NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_DESERT_EAGLE) == 999, "npcs: NPC_GetWeaponSkillLevel is 999 at first");
    Test_Check(NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL_DESERT_EAGLE, 500), "npcs: NPC_SetWeaponSkillLevel is true");
    // docs: sets the skill level (0-999); open.mp 1.6.7 only applies it for skill IDs
    // outside 0-10 (its range check is the wrong way round), so a real skill stays 999.
    Test_Check(NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL_DESERT_EAGLE) == 999, "npcs: NPC_SetWeaponSkillLevel doesn't change a real skill");
    // docs: "Returns UNKNOWN_WEAPONSKILL if ... skill type is invalid"; open.mp 1.6.7 returns 0.
    Test_Check(NPC_GetWeaponSkillLevel(npcid, WEAPONSKILL:99) == 0, "npcs: NPC_GetWeaponSkillLevel is 0 for a bad skill");
    // docs: "false on failure"; open.mp 1.6.7 always returns true.
    Test_Check(NPC_SetWeaponSkillLevel(npcid, WEAPONSKILL:99, 500), "npcs: NPC_SetWeaponSkillLevel is true even for a bad skill");

    Test_Check(NPC_IsReloadEnabled(npcid), "npcs: reloading is on by default");
    Test_Check(NPC_EnableReloading(npcid, false), "npcs: NPC_EnableReloading is true");
    Test_Check(!NPC_IsReloadEnabled(npcid), "npcs: NPC_EnableReloading(false) -> NPC_IsReloadEnabled");
    NPC_EnableReloading(npcid, true);
    Test_Check(NPC_IsReloadEnabled(npcid), "npcs: NPC_EnableReloading(true) turns it back on");
    Test_Check(!NPC_IsReloading(npcid), "npcs: NPC_IsReloading is false when not shooting");
    Test_Check(!NPC_IsInfiniteAmmoEnabled(npcid), "npcs: infinite ammo is off by default");
    Test_Check(NPC_EnableInfiniteAmmo(npcid, true), "npcs: NPC_EnableInfiniteAmmo is true");
    Test_Check(NPC_IsInfiniteAmmoEnabled(npcid), "npcs: NPC_EnableInfiniteAmmo(true) -> NPC_IsInfiniteAmmoEnabled");
    NPC_EnableInfiniteAmmo(npcid, false);
    Test_Check(!NPC_IsInfiniteAmmoEnabled(npcid), "npcs: NPC_EnableInfiniteAmmo(false) turns it off");

    Test_Check(!!NPC_SetWeaponState(npcid, WEAPONSTATE_LAST_BULLET), "npcs: NPC_SetWeaponState is true");
    Test_Check(NPC_GetWeaponState(npcid) == WEAPONSTATE_LAST_BULLET, "npcs: NPC_SetWeaponState -> NPC_GetWeaponState");
    NPC_SetWeaponState(npcid, WEAPONSTATE_MORE_BULLETS);

    // Keys. NPC_GetKeys gives up/down and left/right back as unsigned 16-bit numbers.
    Test_Check(!!NPC_SetKeys(npcid, KEY_UP, KEY_RIGHT, _:KEY_JUMP), "npcs: NPC_SetKeys is true");
    new keys, updown, leftright;
    Test_Check(!!NPC_GetKeys(npcid, updown, leftright, keys), "npcs: NPC_GetKeys is true");
    // docs: up/down like GetPlayerKeys (KEY_UP is -128); open.mp 1.6.7 gives 65408.
    Test_Check(updown == (KEY_UP & 0xFFFF) && leftright == KEY_RIGHT && keys == _:KEY_JUMP, "npcs: NPC_SetKeys -> NPC_GetKeys (up/down as 65408)");
    NPC_SetKeys(npcid, 0, 0, 0);

    // Melee.
    Test_Check(!!NPC_SetFightingStyle(npcid, FIGHT_STYLE_BOXING), "npcs: NPC_SetFightingStyle is true");
    Test_Check(NPC_GetFightingStyle(npcid) == FIGHT_STYLE_BOXING, "npcs: NPC_SetFightingStyle -> NPC_GetFightingStyle");
    NPC_SetFightingStyle(npcid, FIGHT_STYLE_NORMAL);
    NPC_SetWeapon(npcid, WEAPON_FIST);
    Test_Check(!NPC_IsMeleeAttacking(npcid), "npcs: NPC_IsMeleeAttacking is false at first");
    Test_Check(NPC_MeleeAttack(npcid, 1000), "npcs: NPC_MeleeAttack is true");
    Test_Check(NPC_IsMeleeAttacking(npcid), "npcs: NPC_IsMeleeAttacking after NPC_MeleeAttack");
    Test_Check(NPC_StopMeleeAttack(npcid), "npcs: NPC_StopMeleeAttack is true");
    Test_Check(!NPC_IsMeleeAttacking(npcid), "npcs: NPC_StopMeleeAttack stops it");

    // Aiming at a point and at a player.
    NPC_SetWeapon(npcid, WEAPON_DEAGLE);
    NPC_SetAmmo(npcid, 70);
    Test_Check(!NPC_IsAiming(npcid), "npcs: NPC_IsAiming is false at first");
    Test_Check(!!NPC_AimAt(npcid, NPC_TEST_X, NPC_TEST_Y + 10.0, NPC_TEST_Z), "npcs: NPC_AimAt is true");
    Test_Check(NPC_IsAiming(npcid), "npcs: NPC_IsAiming after NPC_AimAt");
    Test_Check(NPC_GetPlayerAimingAt(npcid) == INVALID_PLAYER_ID, "npcs: NPC_GetPlayerAimingAt is INVALID_PLAYER_ID when aiming at a point");
    Test_Check(NPC_StopAim(npcid), "npcs: NPC_StopAim is true");
    Test_Check(!NPC_IsAiming(npcid), "npcs: NPC_StopAim stops aiming");
    Test_Check(!!NPC_AimAtPlayer(npcid, other), "npcs: NPC_AimAtPlayer is true");
    Test_Check(NPC_IsAiming(npcid) && NPC_IsAimingAtPlayer(npcid, other), "npcs: NPC_IsAimingAtPlayer after NPC_AimAtPlayer");
    Test_Check(!NPC_IsAimingAtPlayer(npcid, npcid), "npcs: NPC_IsAimingAtPlayer is false for another player");
    Test_Check(NPC_GetPlayerAimingAt(npcid) == other, "npcs: NPC_GetPlayerAimingAt is the player");
    Test_Check(!NPC_AimAtPlayer(npcid, INVALID_PLAYER_ID), "npcs: NPC_AimAtPlayer is false for an invalid player");
    NPC_StopAim(npcid);
    Test_Check(NPC_GetPlayerAimingAt(npcid) == INVALID_PLAYER_ID, "npcs: NPC_StopAim forgets the player");

    // One shot, and aiming with shoot = true.
    Test_Check(!NPC_IsShooting(npcid), "npcs: NPC_IsShooting is false at first");
    Test_Check(!!NPC_Shoot(npcid, WEAPON_DEAGLE, INVALID_PLAYER_ID, _:BULLET_HIT_TYPE_NONE, NPC_TEST_X, NPC_TEST_Y + 10.0, NPC_TEST_Z, .isHit = false), "npcs: NPC_Shoot is true");
    NPC_AimAt(npcid, NPC_TEST_X, NPC_TEST_Y + 10.0, NPC_TEST_Z, true, 100);
    Test_Check(NPC_IsShooting(npcid), "npcs: NPC_IsShooting while aiming with shoot = true");
    NPC_StopAim(npcid);
    Test_Check(!NPC_IsShooting(npcid), "npcs: NPC_StopAim stops shooting");
    NPC_SetWeapon(npcid, WEAPON_FIST);
    return 1;
}

// Animations and special actions.
static stock Npc_TestAnimations(const npcid)
{
    new animation, Float:delta, bool:loop, bool:lock_x, bool:lock_y, bool:freeze, time;

    Test_Check(!!NPC_GetAnimation(npcid, animation, delta, loop, lock_x, lock_y, freeze, time), "npcs: NPC_GetAnimation is true");
    // docs: "If the NPC has no active animation, animationId will be 0"
    Test_Check(animation == 0, "npcs: no animation at first");
    Test_Check(!!NPC_ApplyAnimation(npcid, "DANCING", "dnce_M_a", 4.1, true, false, false, false, 0), "npcs: NPC_ApplyAnimation is true");
    // docs: NPC_GetAnimation "won't return data if used with NPC_SetAnimation"; in
    // open.mp 1.6.7 it's the other way round: only NPC_SetAnimation is read back.
    NPC_GetAnimation(npcid, animation, delta, loop, lock_x, lock_y, freeze, time);
    Test_Check(animation == 0, "npcs: NPC_ApplyAnimation isn't read back by NPC_GetAnimation");
    Test_Check(!!NPC_ClearAnimations(npcid), "npcs: NPC_ClearAnimations is true");
    Test_Check(!!NPC_SetAnimation(npcid, 1189, 4.0, true, false, false, false, 0), "npcs: NPC_SetAnimation is true");
    NPC_GetAnimation(npcid, animation, delta, loop, lock_x, lock_y, freeze, time);
    Test_Check(animation == 1189 && loop && !lock_x && !lock_y && !freeze, "npcs: NPC_SetAnimation -> NPC_GetAnimation");
    Test_Check(!!NPC_ResetAnimation(npcid), "npcs: NPC_ResetAnimation is true");
    NPC_GetAnimation(npcid, animation, delta, loop, lock_x, lock_y, freeze, time);
    Test_Check(animation == 0, "npcs: NPC_ResetAnimation clears it");

    Test_Check(NPC_GetSpecialAction(npcid) == SPECIAL_ACTION_NONE, "npcs: no special action at first");
    Test_Check(!!NPC_SetSpecialAction(npcid, SPECIAL_ACTION_HANDSUP), "npcs: NPC_SetSpecialAction is true");
    Test_Check(NPC_GetSpecialAction(npcid) == SPECIAL_ACTION_HANDSUP, "npcs: NPC_SetSpecialAction -> NPC_GetSpecialAction");
    NPC_SetSpecialAction(npcid, SPECIAL_ACTION_NONE);
    Test_Check(NPC_GetSpecialAction(npcid) == SPECIAL_ACTION_NONE, "npcs: SPECIAL_ACTION_NONE clears it");
    return 1;
}

// Vehicles: entering, sitting, vehicle position and rotation, siren, Hydra, train.
static stock Npc_TestVehicles(const npcid, const other, const vehicle_player)
{
    new Float:x, Float:y, Float:z;
    World_CreateVehicles(vehicle_player);
    new const car = World_GetVehicle(vehicle_player, WORLD_VEHICLE_CAR);
    new const hydra = World_GetVehicle(vehicle_player, WORLD_VEHICLE_HYDRA);
    new const train = World_GetVehicle(vehicle_player, WORLD_VEHICLE_TRAIN);
    new const police = CreateVehicle(596, NPC_TEST_X + 10.0, NPC_TEST_Y, NPC_TEST_Z, 0.0, -1, -1, -1);
    Test_Check(IsValidVehicle(car) && IsValidVehicle(hydra) && IsValidVehicle(train) && IsValidVehicle(police), "npcs: test vehicles exist");

    // On foot.
    Test_Check(NPC_GetVehicle(npcid) == INVALID_VEHICLE_ID && NPC_GetVehicleID(npcid) == INVALID_VEHICLE_ID, "npcs: NPC_GetVehicle(ID) is INVALID_VEHICLE_ID on foot");
    Test_Check(NPC_GetVehicleSeat(npcid) == -1, "npcs: NPC_GetVehicleSeat is -1 on foot");
    Test_Check(NPC_GetEnteringVehicle(npcid) == INVALID_VEHICLE_ID && NPC_GetEnteringVehicleID(npcid) == INVALID_VEHICLE_ID, "npcs: NPC_GetEnteringVehicle(ID) is INVALID_VEHICLE_ID when not entering");
    Test_Check(NPC_GetEnteringVehicleSeat(npcid) == -1, "npcs: NPC_GetEnteringVehicleSeat is -1 when not entering");
    Test_Check(!NPC_IsEnteringVehicle(npcid), "npcs: NPC_IsEnteringVehicle is false on foot");
    Test_Check(NPC_GetVehicleHealth(npcid) == 0.0, "npcs: NPC_GetVehicleHealth is 0.0 on foot");
    // docs: "Returns -1 if the NPC is not in a Hydra or not in a vehicle"; open.mp 1.6.7 returns 0.
    Test_Check(NPC_GetVehicleHydraThrusters(npcid) == 0, "npcs: NPC_GetVehicleHydraThrusters is 0 on foot");
    Test_Check(NPC_GetVehicleTrainSpeed(npcid) == 0.0, "npcs: NPC_GetVehicleTrainSpeed is 0.0 on foot");
    Test_Check(!NPC_IsVehicleSirenUsed(npcid), "npcs: NPC_IsVehicleSirenUsed is false on foot");
    // docs: "Returns false if NPC is not in a vehicle" (NPC_RemoveFromVehicle; NPC_ExitVehicle
    // "has no effect"); open.mp 1.6.7 returns true for both on foot.
    Test_Check(!!NPC_ExitVehicle(npcid), "npcs: NPC_ExitVehicle is true on foot");
    Test_Check(!!NPC_RemoveFromVehicle(npcid), "npcs: NPC_RemoveFromVehicle is true on foot");
    Test_Check(NPC_GetVehicle(npcid) == INVALID_VEHICLE_ID, "npcs: ...and leaves it on foot");

    // Sitting in it.
    Test_Check(NPC_PutInVehicle(npcid, car, 0), "npcs: NPC_PutInVehicle is true");
    Test_Check(NPC_GetVehicle(npcid) == car && NPC_GetVehicleID(npcid) == car && NPC_GetVehicleSeat(npcid) == 0, "npcs: NPC_PutInVehicle -> NPC_GetVehicle(ID), seat");
    Test_Check(!NPC_IsEnteringVehicle(npcid), "npcs: NPC_IsEnteringVehicle is false once inside");
    Test_Check(NPC_SetVehiclePos(npcid, NPC_TEST_X, NPC_TEST_Y + 30.0, NPC_TEST_Z), "npcs: NPC_SetVehiclePos is true");
    Test_Check(NPC_GetVehiclePos(npcid, x, y, z), "npcs: NPC_GetVehiclePos is true");
    Test_Check(Npc_TestNear(x, NPC_TEST_X) && Npc_TestNear(y, NPC_TEST_Y + 30.0) && Npc_TestNear(z, NPC_TEST_Z), "npcs: NPC_SetVehiclePos -> NPC_GetVehiclePos");
    Test_Check(NPC_GetVehicle(npcid) == car, "npcs: NPC_SetVehiclePos keeps it in the car");
    Test_Check(NPC_SetVehicleRot(npcid, 0.0, 0.0, 90.0), "npcs: NPC_SetVehicleRot is true");
    Test_Check(NPC_GetVehicleRot(npcid, x, y, z), "npcs: NPC_GetVehicleRot is true");
    Test_Check(Npc_TestNear(z, 90.0, 0.1), "npcs: NPC_SetVehicleRot -> NPC_GetVehicleRot");
    Test_Check(!!NPC_SetVehicleHealth(npcid, 640.0), "npcs: NPC_SetVehicleHealth is true");
    Test_Check(NPC_GetVehicleHealth(npcid) == 640.0, "npcs: NPC_SetVehicleHealth -> NPC_GetVehicleHealth");
    // docs: "Returns -1 if the NPC is not in a Hydra"; open.mp 1.6.7 gives 5000 (its
    // "no direction" value) in any other vehicle.
    Test_Check(NPC_GetVehicleHydraThrusters(npcid) == 5000, "npcs: NPC_GetVehicleHydraThrusters is 5000 in a car");
    Test_Check(NPC_GetVehicleTrainSpeed(npcid) == 0.0, "npcs: NPC_GetVehicleTrainSpeed is 0.0 in a car");
    Test_Check(!NPC_PutInVehicle(npcid, INVALID_VEHICLE_ID, 0), "npcs: NPC_PutInVehicle is false for an invalid vehicle");
    Test_Check(NPC_ExitVehicle(npcid), "npcs: NPC_ExitVehicle is true in a car");
    Test_Check(NPC_RemoveFromVehicle(npcid), "npcs: NPC_RemoveFromVehicle is true");
    Test_Check(NPC_GetVehicle(npcid) == INVALID_VEHICLE_ID && NPC_GetVehicleSeat(npcid) == -1, "npcs: NPC_RemoveFromVehicle takes it out");
    Npc_Test_DoorTarget(npcid);

    // Police car: siren.
    NPC_PutInVehicle(npcid, police, 0);
    Test_Check(!NPC_IsVehicleSirenUsed(npcid), "npcs: siren is off at first");
    Test_Check(NPC_UseVehicleSiren(npcid, true), "npcs: NPC_UseVehicleSiren is true");
    // docs: NPC_IsVehicleSirenUsed is true while the NPC uses the siren; open.mp 1.6.7
    // reads the vehicle's synced siren state instead, which no NPC sync updates here
    // (it stayed false even after waiting), so it's still false.
    Test_Check(!NPC_IsVehicleSirenUsed(npcid), "npcs: NPC_IsVehicleSirenUsed stays false in the test server");
    NPC_UseVehicleSiren(npcid, false);
    Test_Check(!NPC_IsVehicleSirenUsed(npcid), "npcs: NPC_UseVehicleSiren(false) turns it off");
    NPC_RemoveFromVehicle(npcid);

    // Hydra: thrusters and landing gear.
    NPC_PutInVehicle(npcid, hydra, 0);
    Test_Check(NPC_GetVehicle(npcid) == hydra, "npcs: NPC is in the Hydra");
    Test_Check(!!NPC_SetVehicleHydraThrusters(npcid, 1), "npcs: NPC_SetVehicleHydraThrusters is true");
    Test_Check(NPC_GetVehicleHydraThrusters(npcid) == 1, "npcs: NPC_SetVehicleHydraThrusters -> NPC_GetVehicleHydraThrusters");
    NPC_SetVehicleHydraThrusters(npcid, 0);
    Test_Check(NPC_GetVehicleHydraThrusters(npcid) == 0, "npcs: thrusters back to 0");
    NPC_SetVehicleGearState(npcid, LANDING_GEAR_STATE_UP);
    Test_Check(NPC_GetVehicleGearState(npcid) == LANDING_GEAR_STATE_UP, "npcs: NPC_SetVehicleGearState -> NPC_GetVehicleGearState");
    NPC_SetVehicleGearState(npcid, LANDING_GEAR_STATE_DOWN);
    Test_Check(NPC_GetVehicleGearState(npcid) == LANDING_GEAR_STATE_DOWN, "npcs: landing gear back down");
    NPC_RemoveFromVehicle(npcid);

    // Train: speed.
    NPC_PutInVehicle(npcid, train, 0);
    Test_Check(NPC_GetVehicle(npcid) == train, "npcs: NPC is in the train");
    Test_Check(!!NPC_SetVehicleTrainSpeed(npcid, 0.5), "npcs: NPC_SetVehicleTrainSpeed is true");
    Test_Check(Npc_TestNear(NPC_GetVehicleTrainSpeed(npcid), 0.5), "npcs: NPC_SetVehicleTrainSpeed -> NPC_GetVehicleTrainSpeed");
    NPC_SetVehicleTrainSpeed(npcid, 0.0);
    NPC_RemoveFromVehicle(npcid);

    // Walking to a car: the other NPC, because an NPC that's on its way to a
    // vehicle can't be put in another one (checked below).
    GetVehiclePos(car, x, y, z);
    NPC_SetPos(other, x + 3.0, y, z);
    Test_Check(!NPC_EnterVehicle(other, INVALID_VEHICLE_ID, 0), "npcs: NPC_EnterVehicle is false for an invalid vehicle");
    Test_Check(NPC_EnterVehicle(other, car, 0, NPC_MOVE_TYPE_WALK), "npcs: NPC_EnterVehicle is true");
    // docs: "Returns true only during the entering animation/process"; open.mp 1.6.7
    // checks the NPC's current seat instead of the one it's entering, so it's false
    // while the NPC walks to the door.
    Test_Check(!NPC_IsEnteringVehicle(other), "npcs: NPC_IsEnteringVehicle is false while walking to the car");
    Test_Check(NPC_GetEnteringVehicle(other) == car && NPC_GetEnteringVehicleID(other) == car, "npcs: NPC_GetEnteringVehicle(ID) is the car");
    Test_Check(NPC_GetEnteringVehicleSeat(other) == 0, "npcs: NPC_GetEnteringVehicleSeat is the seat");
    Test_Check(NPC_GetVehicle(other) == INVALID_VEHICLE_ID, "npcs: not in the car yet");
    NPC_PutInVehicle(other, police, 0);
    Test_Check(NPC_GetVehicle(other) == INVALID_VEHICLE_ID, "npcs: an NPC on its way to a vehicle can't be put in another");

    DestroyVehicle(police);
    World_DestroyVehicles(vehicle_player);
    NPC_SetPos(npcid, NPC_TEST_X, NPC_TEST_Y, NPC_TEST_Z);
    return 1;
}

// Surfing on a vehicle, an object and a player object.
static stock Npc_TestSurfing(const npcid)
{
    new Float:x, Float:y, Float:z;
    Test_Check(NPC_GetSurfingVehicle(npcid) == INVALID_VEHICLE_ID, "npcs: not surfing a vehicle at first");
    Test_Check(NPC_GetSurfingObject(npcid) == INVALID_OBJECT_ID, "npcs: not surfing an object at first");
    Test_Check(NPC_GetSurfingPlayerObject(npcid) == INVALID_OBJECT_ID, "npcs: not surfing a player object at first");

    Test_Check(!!NPC_SetSurfingOffsets(npcid, 0.5, -1.5, 2.0), "npcs: NPC_SetSurfingOffsets is true");
    Test_Check(!!NPC_GetSurfingOffsets(npcid, x, y, z), "npcs: NPC_GetSurfingOffsets is true");
    Test_Check(x == 0.5 && y == -1.5 && z == 2.0, "npcs: NPC_SetSurfingOffsets -> NPC_GetSurfingOffsets");

    new const vehicle = CreateVehicle(411, NPC_TEST_X + 10.0, NPC_TEST_Y, NPC_TEST_Z, 0.0, -1, -1, -1);
    Test_Check(!!NPC_SetSurfingVehicle(npcid, vehicle), "npcs: NPC_SetSurfingVehicle is true");
    Test_Check(NPC_GetSurfingVehicle(npcid) == vehicle, "npcs: NPC_SetSurfingVehicle -> NPC_GetSurfingVehicle");
    Test_Check(!NPC_SetSurfingVehicle(npcid, INVALID_VEHICLE_ID), "npcs: NPC_SetSurfingVehicle is false for an invalid vehicle");

    new const object = CreateObject(1271, NPC_TEST_X, NPC_TEST_Y + 5.0, NPC_TEST_Z, 0.0, 0.0, 0.0);
    Test_Check(!!NPC_SetSurfingObject(npcid, object), "npcs: NPC_SetSurfingObject is true");
    Test_Check(NPC_GetSurfingObject(npcid) == object, "npcs: NPC_SetSurfingObject -> NPC_GetSurfingObject");
    Test_Check(NPC_GetSurfingVehicle(npcid) == INVALID_VEHICLE_ID, "npcs: surfing an object replaces the vehicle");
    Test_Check(!NPC_SetSurfingObject(npcid, INVALID_OBJECT_ID), "npcs: NPC_SetSurfingObject is false for an invalid object");

    // Player objects belong to the NPC (it's a player).
    new const player_object = CreatePlayerObject(npcid, 1271, NPC_TEST_X, NPC_TEST_Y + 6.0, NPC_TEST_Z, 0.0, 0.0, 0.0);
    Test_Check(!!NPC_SetSurfingPlayerObject(npcid, player_object), "npcs: NPC_SetSurfingPlayerObject is true");
    Test_Check(NPC_GetSurfingPlayerObject(npcid) == player_object, "npcs: NPC_SetSurfingPlayerObject -> NPC_GetSurfingPlayerObject");
    Test_Check(!NPC_SetSurfingPlayerObject(npcid, INVALID_OBJECT_ID), "npcs: NPC_SetSurfingPlayerObject is false for an invalid object");

    Test_Check(!!NPC_ResetSurfingData(npcid), "npcs: NPC_ResetSurfingData is true");
    NPC_GetSurfingOffsets(npcid, x, y, z);
    Test_Check(NPC_GetSurfingPlayerObject(npcid) == INVALID_OBJECT_ID && NPC_GetSurfingObject(npcid) == INVALID_OBJECT_ID
        && NPC_GetSurfingVehicle(npcid) == INVALID_VEHICLE_ID, "npcs: NPC_ResetSurfingData stops surfing");
    Test_Check(x == 0.0 && y == 0.0 && z == 0.0, "npcs: NPC_ResetSurfingData clears the offsets");

    DestroyPlayerObject(npcid, player_object);
    DestroyObject(object);
    DestroyVehicle(vehicle);
    return 1;
}

// Recordings and playback.
static stock Npc_TestRecords(const npcid)
{
    new const count = NPC_GetRecordCount();
    new const record = NPC_LoadRecord("npcmodes/recordings/TRAIN_LINDEN_TO_UNITY.rec");
    Test_Check(record != INVALID_RECORD_ID, "npcs: NPC_LoadRecord loads a real recording");
    Test_Check(NPC_IsValidRecord(record), "npcs: NPC_IsValidRecord is true for it");
    Test_Check(NPC_GetRecordCount() == count + 1, "npcs: NPC_GetRecordCount counts it");
    Test_Check(NPC_LoadRecord("npcmodes/recordings/TRAIN_LINDEN_TO_UNITY.rec") == record && NPC_GetRecordCount() == count + 1,
        "npcs: NPC_LoadRecord gives the same ID for a file that's already loaded");
    Test_Check(NPC_LoadRecord("npcmodes/recordings/DOES_NOT_EXIST.rec") == INVALID_RECORD_ID, "npcs: NPC_LoadRecord is INVALID_RECORD_ID for a missing file");
    // docs: filePath needs the full path and the .rec extension.
    Test_Check(NPC_LoadRecord("TRAIN_LINDEN_TO_UNITY") == INVALID_RECORD_ID, "npcs: NPC_LoadRecord needs the path and extension");
    Test_Check(!NPC_IsValidRecord(INVALID_RECORD_ID), "npcs: NPC_IsValidRecord is false for INVALID_RECORD_ID");

    Test_Check(!NPC_IsPlayingPlayback(npcid) && !NPC_IsPlaybackPaused(npcid), "npcs: no playback at first");
    Test_Check(NPC_StartPlaybackEx(npcid, record, false, NPC_TEST_X, NPC_TEST_Y, NPC_TEST_Z), "npcs: NPC_StartPlaybackEx is true");
    Test_Check(NPC_IsPlayingPlayback(npcid), "npcs: NPC_IsPlayingPlayback after NPC_StartPlaybackEx");
    Test_Check(NPC_PausePlayback(npcid, true), "npcs: NPC_PausePlayback is true");
    Test_Check(NPC_IsPlaybackPaused(npcid), "npcs: NPC_PausePlayback(true) -> NPC_IsPlaybackPaused");
    NPC_PausePlayback(npcid, false);
    Test_Check(!NPC_IsPlaybackPaused(npcid) && NPC_IsPlayingPlayback(npcid), "npcs: NPC_PausePlayback(false) resumes");
    Test_Check(NPC_StopPlayback(npcid), "npcs: NPC_StopPlayback is true");
    Test_Check(!NPC_IsPlayingPlayback(npcid), "npcs: NPC_StopPlayback stops it");
    Test_Check(NPC_IsValidRecord(record), "npcs: the recording stays loaded after playback (autoUnload false)");
    Test_Check(!NPC_StartPlaybackEx(npcid, INVALID_RECORD_ID), "npcs: NPC_StartPlaybackEx is false for an invalid record");

    // By name, from npcmodes/recordings.
    Test_Check(NPC_StartPlayback(npcid, "TRAIN_YELLOW_BELL_TO_LINDEN"), "npcs: NPC_StartPlayback by name is true");
    // Playing by name loads the recording too, and it stays loaded.
    Test_Check(NPC_GetRecordCount() == count + 2, "npcs: NPC_StartPlayback loads the recording");
    Test_Check(NPC_IsPlayingPlayback(npcid), "npcs: NPC_IsPlayingPlayback after NPC_StartPlayback");
    NPC_StopPlayback(npcid);
    Test_Check(!NPC_StartPlayback(npcid, "DOES_NOT_EXIST"), "npcs: NPC_StartPlayback is false for a missing recording");
    Test_Check(!NPC_IsPlayingPlayback(npcid), "npcs: a failed NPC_StartPlayback plays nothing");

    Test_Check(NPC_UnloadRecord(record), "npcs: NPC_UnloadRecord is true");
    Test_Check(!NPC_IsValidRecord(record), "npcs: NPC_UnloadRecord -> NPC_IsValidRecord false");
    Test_Check(NPC_GetRecordCount() == count + 1, "npcs: NPC_GetRecordCount goes back down");
    Test_Check(!NPC_UnloadRecord(record), "npcs: NPC_UnloadRecord is false the second time");

    NPC_LoadRecord("npcmodes/recordings/TRAIN_MARKET_TO_CRANBERRY.rec");
    Test_Check(NPC_GetRecordCount() > 0, "npcs: a recording is loaded");
    Test_Check(NPC_UnloadAllRecords(), "npcs: NPC_UnloadAllRecords is true");
    Test_Check(NPC_GetRecordCount() == 0, "npcs: NPC_UnloadAllRecords unloads them all");
    NPC_SetPos(npcid, NPC_TEST_X, NPC_TEST_Y, NPC_TEST_Z);
    return 1;
}

// Paths.
static stock Npc_TestPaths(const npcid)
{
    new Float:x, Float:y, Float:z, Float:range;
    new const count = NPC_GetPathCount();
    new const path = NPC_CreatePath();
    Test_Check(NPC_IsValidPath(path), "npcs: NPC_CreatePath makes a valid path");
    Test_Check(NPC_GetPathCount() == count + 1, "npcs: NPC_GetPathCount counts it");
    Test_Check(NPC_GetPathPointCount(path) == 0, "npcs: a new path is empty");
    Test_Check(!NPC_MoveByPath(npcid, path), "npcs: NPC_MoveByPath is false for an empty path");

    Test_Check(NPC_AddPointToPath(path, NPC_TEST_X, NPC_TEST_Y + 5.0, NPC_TEST_Z, 1.0), "npcs: NPC_AddPointToPath is true");
    NPC_AddPointToPath(path, NPC_TEST_X + 5.0, NPC_TEST_Y + 5.0, NPC_TEST_Z, 1.5);
    NPC_AddPointToPath(path, NPC_TEST_X + 5.0, NPC_TEST_Y, NPC_TEST_Z);
    Test_Check(NPC_GetPathPointCount(path) == 3, "npcs: NPC_GetPathPointCount counts the points");
    Test_Check(NPC_GetPathPoint(path, 1, x, y, z, range), "npcs: NPC_GetPathPoint is true");
    Test_Check(x == NPC_TEST_X + 5.0 && y == NPC_TEST_Y + 5.0 && z == NPC_TEST_Z && range == 1.5, "npcs: NPC_GetPathPoint gives the point and stop range");
    Test_Check(!NPC_GetPathPoint(path, 3, x, y, z, range) && !NPC_GetPathPoint(path, -1, x, y, z, range), "npcs: NPC_GetPathPoint is false out of range");
    Test_Check(NPC_HasPathPointInRange(path, NPC_TEST_X + 5.5, NPC_TEST_Y, NPC_TEST_Z, 1.0), "npcs: NPC_HasPathPointInRange finds a point");
    Test_Check(!NPC_HasPathPointInRange(path, NPC_TEST_X + 50.0, NPC_TEST_Y, NPC_TEST_Z, 1.0), "npcs: NPC_HasPathPointInRange is false far away");

    Test_Check(!NPC_RemovePointFromPath(path, 3) && !NPC_RemovePointFromPath(path, -1), "npcs: NPC_RemovePointFromPath is false out of range");
    Test_Check(NPC_RemovePointFromPath(path, 0), "npcs: NPC_RemovePointFromPath is true");
    NPC_GetPathPoint(path, 0, x, y, z, range);
    Test_Check(NPC_GetPathPointCount(path) == 2 && x == NPC_TEST_X + 5.0 && y == NPC_TEST_Y + 5.0, "npcs: removing a point shifts the others down");

    // docs: "Returns -1 if the NPC is not following a path"; open.mp 1.6.7 returns 0.
    Test_Check(NPC_GetCurrentPathPointIndex(npcid) == 0, "npcs: NPC_GetCurrentPathPointIndex is 0 when not on a path");
    Test_Check(NPC_MoveByPath(npcid, path, NPC_MOVE_TYPE_WALK), "npcs: NPC_MoveByPath is true");
    Test_Check(NPC_IsMoving(npcid), "npcs: NPC_MoveByPath moves the NPC");
    Test_Check(NPC_GetCurrentPathPointIndex(npcid) == 0, "npcs: NPC_GetCurrentPathPointIndex is the first point");
    NPC_StopMove(npcid);
    Test_Check(!NPC_MoveByPath(npcid, INVALID_PATH_ID), "npcs: NPC_MoveByPath is false for an invalid path");

    Test_Check(NPC_ClearPath(path), "npcs: NPC_ClearPath is true");
    Test_Check(NPC_IsValidPath(path) && NPC_GetPathPointCount(path) == 0, "npcs: NPC_ClearPath empties the path but keeps it");
    Test_Check(NPC_DestroyPath(path), "npcs: NPC_DestroyPath is true");
    Test_Check(!NPC_IsValidPath(path) && NPC_GetPathCount() == count, "npcs: NPC_DestroyPath removes it");

    // Invalid paths.
    static const bad_paths[] = { INVALID_PATH_ID, cellmin, cellmax };
    for (new i; i < sizeof(bad_paths); i++)
    {
        new const bad = bad_paths[i];
        Test_Check(!NPC_IsValidPath(bad), "npcs: NPC_IsValidPath(bad) is false");
        Test_Check(!NPC_DestroyPath(bad), "npcs: NPC_DestroyPath(bad) is false");
        Test_Check(!NPC_AddPointToPath(bad, 1.0, 2.0, 3.0), "npcs: NPC_AddPointToPath(bad) is false");
        Test_Check(!NPC_RemovePointFromPath(bad, 0), "npcs: NPC_RemovePointFromPath(bad) is false");
        Test_Check(!NPC_ClearPath(bad), "npcs: NPC_ClearPath(bad) is false");
        // docs: "or 0 if the path is invalid"
        Test_Check(NPC_GetPathPointCount(bad) == 0, "npcs: NPC_GetPathPointCount(bad) is 0");
        Test_Check(!NPC_GetPathPoint(bad, 0, x, y, z, range), "npcs: NPC_GetPathPoint(bad) is false");
        Test_Check(!NPC_HasPathPointInRange(bad, 1.0, 2.0, 3.0, 1000.0), "npcs: NPC_HasPathPointInRange(bad) is false");
    }
    Test_Check(!NPC_DestroyPath(path), "npcs: NPC_DestroyPath is false the second time");

    // NPC_DestroyAllPath: every path on the server (none are used by other tests here).
    new const first = NPC_CreatePath(), second = NPC_CreatePath();
    Test_Check(NPC_IsValidPath(first) && NPC_IsValidPath(second), "npcs: two more paths");
    Test_Check(NPC_DestroyAllPath(), "npcs: NPC_DestroyAllPath is true");
    Test_Check(!NPC_IsValidPath(first) && !NPC_IsValidPath(second) && NPC_GetPathCount() == 0, "npcs: NPC_DestroyAllPath destroys every path");
    NPC_SetPos(npcid, NPC_TEST_X, NPC_TEST_Y, NPC_TEST_Z);
    return 1;
}

// Writes a little node file: two pedestrian points 10 m apart, each linked to
// the other. The format is GTA's NODES*.DAT (open.mp reads it the same way).
static stock bool:Npc_TestWriteNode()
{
    fcreatedir("NPCs");
    fcreatedir("NPCs/nodes");
    new const File:file = fopen(NPC_TEST_NODE_FILE, io_write);
    if (!file)
    {
        return false;
    }
    // Header: nodes, vehicle nodes, ped nodes, navi nodes, links.
    // Points (28 bytes): address, unknown, x|y, z|unknown (positions are * 8),
    // link|area, node|width|type, flags (low 4 bits: link count).
    // Links (4 bytes): area|node.
    new const data[] =
    {
        2, 0, 2, 0, 2,
        0, 0, ((-2300 * 8) << 16) | ((1600 * 8) & 0xFFFF), 13 * 8, (NPC_TEST_NODE << 16) | 0, (1 << 24) | 0, 1,
        0, 0, ((-2300 * 8) << 16) | ((1610 * 8) & 0xFFFF), 13 * 8, (NPC_TEST_NODE << 16) | 1, (1 << 24) | 1, 1,
        (1 << 16) | NPC_TEST_NODE,
        (0 << 16) | NPC_TEST_NODE
    };
    fblockwrite(file, data);
    fclose(file);
    return true;
}

// Nodes: bad IDs, a node that isn't open, then the test node file.
static stock Npc_TestNodes(const npcid)
{
    new Float:x, Float:y, Float:z, vehicle_nodes, ped_nodes, navi_nodes;

    // Out of range (docs: node IDs are 0-63). Valid IDs whose file is missing
    // aren't opened here: open.mp then downloads the file from assets.open.mp
    // and blocks the server while it does.
    static const bad_nodes[] = { -1, NPC_MAX_NODES, cellmin, cellmax };
    for (new i; i < sizeof(bad_nodes); i++)
    {
        new const bad = bad_nodes[i];
        Test_Check(!NPC_OpenNode(bad), "npcs: NPC_OpenNode(bad) is false");
        Test_Check(!NPC_IsNodeOpen(bad), "npcs: NPC_IsNodeOpen(bad) is false");
        // docs: "true if the operation was successful, false otherwise"; open.mp 1.6.7 always returns true.
        Test_Check(NPC_CloseNode(bad), "npcs: NPC_CloseNode(bad) is true");
        // docs: "Returns -1 if the node is invalid or not opened"; open.mp 1.6.7 returns 0.
        Test_Check(NPC_GetNodeType(bad) == 0, "npcs: NPC_GetNodeType(bad) is 0");
        Test_Check(!NPC_SetNodePoint(bad, 0), "npcs: NPC_SetNodePoint(bad) is false");
        Test_Check(!NPC_GetNodePointPosition(bad, x, y, z), "npcs: NPC_GetNodePointPosition(bad) is false");
        Test_Check(NPC_GetNodePointCount(bad) == 0, "npcs: NPC_GetNodePointCount(bad) is 0");
        Test_Check(!NPC_GetNodeInfo(bad, vehicle_nodes, ped_nodes, navi_nodes), "npcs: NPC_GetNodeInfo(bad) is false");
        Test_Check(!NPC_PlayNode(npcid, bad), "npcs: NPC_PlayNode(bad node) is false");
    }

    // A real node ID that isn't open.
    new const closed = NPC_TEST_NODE - 1;
    Test_Check(!NPC_IsNodeOpen(closed), "npcs: NPC_IsNodeOpen is false for a node that isn't open");
    Test_Check(NPC_GetNodeType(closed) == 0, "npcs: NPC_GetNodeType is 0 for a node that isn't open");
    Test_Check(NPC_GetNodePointCount(closed) == 0, "npcs: NPC_GetNodePointCount is 0 for a node that isn't open");
    Test_Check(!NPC_GetNodeInfo(closed, vehicle_nodes, ped_nodes, navi_nodes), "npcs: NPC_GetNodeInfo is false for a node that isn't open");
    Test_Check(!NPC_SetNodePoint(closed, 0), "npcs: NPC_SetNodePoint is false for a node that isn't open");
    Test_Check(!NPC_GetNodePointPosition(closed, x, y, z), "npcs: NPC_GetNodePointPosition is false for a node that isn't open");
    Test_Check(!NPC_PlayNode(npcid, closed), "npcs: NPC_PlayNode is false for a node that isn't open");
    Test_Check(!NPC_IsPlayingNode(npcid) && !NPC_IsPlayingNodePaused(npcid), "npcs: not playing a node");
    // docs: "If the NPC is not playing a node, this function returns false"; open.mp 1.6.7 returns true.
    Test_Check(NPC_StopPlayingNode(npcid), "npcs: NPC_StopPlayingNode is true when not playing a node");

    // The test node file.
    Test_Check(Npc_TestWriteNode(), "npcs: wrote the test node file");
    Test_Check(NPC_OpenNode(NPC_TEST_NODE), "npcs: NPC_OpenNode is true for a node file that exists");
    Test_Check(NPC_IsNodeOpen(NPC_TEST_NODE), "npcs: NPC_IsNodeOpen after NPC_OpenNode");
    Test_Check(!NPC_OpenNode(NPC_TEST_NODE), "npcs: NPC_OpenNode is false for a node that's already open");
    Test_Check(NPC_GetNodePointCount(NPC_TEST_NODE) == 2, "npcs: NPC_GetNodePointCount reads the file");
    Test_Check(NPC_GetNodeInfo(NPC_TEST_NODE, vehicle_nodes, ped_nodes, navi_nodes), "npcs: NPC_GetNodeInfo is true");
    Test_Check(vehicle_nodes == 0 && ped_nodes == 2 && navi_nodes == 0, "npcs: NPC_GetNodeInfo reads the header");
    Test_Check(NPC_GetNodeType(NPC_TEST_NODE) == 1, "npcs: NPC_GetNodeType is the point's type");
    Test_Check(NPC_SetNodePoint(NPC_TEST_NODE, 1), "npcs: NPC_SetNodePoint is true");
    Test_Check(NPC_GetNodePointPosition(NPC_TEST_NODE, x, y, z), "npcs: NPC_GetNodePointPosition is true");
    // Node positions are stored * 8; open.mp adds 1.2 m to the height.
    Test_Check(Npc_TestNear(x, 1610.0) && Npc_TestNear(y, -2300.0) && Npc_TestNear(z, 14.2), "npcs: NPC_GetNodePointPosition is the point");
    Test_Check(!NPC_SetNodePoint(NPC_TEST_NODE, 2), "npcs: NPC_SetNodePoint is false past the last point");
    NPC_SetNodePoint(NPC_TEST_NODE, 0);

    Test_Check(NPC_PlayNode(npcid, NPC_TEST_NODE, NPC_MOVE_TYPE_WALK), "npcs: NPC_PlayNode is true");
    Test_Check(NPC_IsPlayingNode(npcid) && NPC_IsMoving(npcid), "npcs: NPC_PlayNode makes it walk the node");
    NPC_GetPos(npcid, x, y, z);
    Test_Check(Npc_TestNear(x, 1600.0, 0.5) && Npc_TestNear(y, -2300.0, 0.5), "npcs: NPC_PlayNode starts at the node's point");
    Test_Check(NPC_PausePlayingNode(npcid), "npcs: NPC_PausePlayingNode is true");
    Test_Check(NPC_IsPlayingNodePaused(npcid), "npcs: NPC_PausePlayingNode -> NPC_IsPlayingNodePaused");
    Test_Check(NPC_ResumePlayingNode(npcid), "npcs: NPC_ResumePlayingNode is true");
    Test_Check(!NPC_IsPlayingNodePaused(npcid) && NPC_IsPlayingNode(npcid), "npcs: NPC_ResumePlayingNode resumes");
    Test_Check(NPC_UpdateNodePoint(npcid, 0), "npcs: NPC_UpdateNodePoint is true for a point in the node");
    // docs: "Point ID must exist in the current node"; open.mp 1.6.7 returns true anyway.
    Test_Check(NPC_UpdateNodePoint(npcid, 5), "npcs: NPC_UpdateNodePoint is true even for a point that doesn't exist");
    NPC_UpdateNodePoint(npcid, 0);
    // docs: "Returns the new point ID in the node."
    Test_Check(NPC_ChangeNode(npcid, NPC_TEST_NODE, 1) == 1, "npcs: NPC_ChangeNode gives the new point");
    Test_Check(NPC_StopPlayingNode(npcid), "npcs: NPC_StopPlayingNode is true");
    Test_Check(!NPC_IsPlayingNode(npcid) && !NPC_IsMoving(npcid), "npcs: NPC_StopPlayingNode stops it");

    Test_Check(NPC_CloseNode(NPC_TEST_NODE), "npcs: NPC_CloseNode is true");
    Test_Check(!NPC_IsNodeOpen(NPC_TEST_NODE) && NPC_GetNodePointCount(NPC_TEST_NODE) == 0, "npcs: NPC_CloseNode closes it");
    Test_Check(!NPC_PlayNode(npcid, NPC_TEST_NODE), "npcs: NPC_PlayNode is false once the node is closed");
    fremove(NPC_TEST_NODE_FILE);
    NPC_SetPos(npcid, NPC_TEST_X, NPC_TEST_Y, NPC_TEST_Z);
    return 1;
}

// Runs every native test. Uses two NPCs (and a third for a moment) and
// simulated player `vehicle_player` for the test vehicles.
static stock Npc_TestNatives(const vehicle_player)
{
    static const bad_ids[] = { INVALID_NPC_ID, MAX_PLAYERS, cellmin, cellmax };
    for (new i; i < sizeof(bad_ids); i++)
    {
        Npc_TestBadNpc(bad_ids[i]);
    }

    new const npcid = Npc_TestSpawn("NpcTest_A", NPC_TEST_X, NPC_TEST_Y, NPC_TEST_Z);
    new const other = Npc_TestSpawn("NpcTest_B", NPC_TEST_X + 5.0, NPC_TEST_Y, NPC_TEST_Z);
    Test_Check(npcid != INVALID_NPC_ID && other != INVALID_NPC_ID, "npcs: two NPCs for the native tests");
    if (npcid == INVALID_NPC_ID || other == INVALID_NPC_ID)
    {
        if (npcid != INVALID_NPC_ID) NPC_Destroy(npcid);
        if (other != INVALID_NPC_ID) NPC_Destroy(other);
        return 0;
    }

    Npc_TestCore(npcid, other);
    Npc_TestPosition(npcid, other);
    Npc_TestAppearance(npcid, other);
    Npc_TestWeapons(npcid, other);
    Npc_TestAnimations(npcid);
    Npc_TestVehicles(npcid, other, vehicle_player);
    Npc_TestSurfing(npcid);
    Npc_TestRecords(npcid);
    Npc_TestPaths(npcid);
    Npc_TestNodes(npcid);

    // A player who isn't in open.mp's pool (simulated) and an NPC ID that's
    // a player, not an NPC.
    Test_Check(!NPC_IsValid(1), "npcs: a simulated player isn't an NPC");

    NPC_Destroy(npcid);
    NPC_Destroy(other);
    wait_ms(50);
    // A destroyed NPC is a bad ID too.
    Npc_TestBadNpc(npcid);
    return 1;
}

#include <pp_hooks>
hook OnTestBench()
{
    Test_BeginAsync();
    pawn_call_public("Npc_Test_Run", "");
    return 0;
}

forward Npc_Test_Run();
public Npc_Test_Run()
{
    new const player = 1, other = 2;
    Test_ResetPlayer(player);
    Test_ResetPlayer(other);
    pawn_call_public("OnPlayerConnect", "d", player);
    pawn_call_public("OnPlayerConnect", "d", other);

    // Every NPC command: right level, blocked before login.
    for (new i; i < sizeof(Npc_TestCommands); i++)
    {
        Test_CheckCommand(Npc_TestCommands[i], ADMIN_LEVEL_NONE);
    }

    // /togglepanel hides the debug panel (and its timer) and brings it back.
    Test_CheckCommand("togglepanel", ADMIN_LEVEL_NONE);
    Npc_CreatePanel(player);
    Test_Check(Npc_IsPanelTimerRunning(player) && !Npc_IsPanelHidden(player), "npcs: panel starts shown");
    Test_Command("togglepanel", "", player);
    Test_Check(!Npc_IsPanelTimerRunning(player) && Npc_IsPanelHidden(player), "npcs: /togglepanel hides the panel");
    pawn_call_public("OnPlayerLogin", "dd", player, false);
    Test_Check(!Npc_IsPanelTimerRunning(player), "npcs: a hidden panel stays hidden");
    Test_Command("togglepanel", "", player);
    Test_Check(Npc_IsPanelTimerRunning(player) && !Npc_IsPanelHidden(player), "npcs: /togglepanel shows it again");
    Test_Check(PC_CommandExists("npcpanel") != 0, "npcs: /npcpanel is an alias of /togglepanel");
    Test_Check(!Npc_TogglePanel(-1) && !Npc_TogglePanel(MAX_PLAYERS) && !Npc_IsPanelHidden(MAX_PLAYERS), "npcs: bad player ID can't toggle the panel");

    // Bad IDs never index out of bounds.
    static const bad_ids[] = { -1, cellmin, cellmax, MAX_NPCS, INVALID_PLAYER_ID, INVALID_NPC_ID };
    for (new i; i < sizeof(bad_ids); i++)
    {
        Test_Check(Npc_GetOwner(bad_ids[i]) == INVALID_PLAYER_ID, "npcs: bad NPC ID has no owner");
        Test_Check(!Npc_IsPlaygroundNPC(bad_ids[i]), "npcs: bad NPC ID isn't a playground NPC");
        Test_Check(Npc_Forget(bad_ids[i]) == 0, "npcs: forgetting a bad NPC ID does nothing");
        Test_Check(Npc_GetTracked(bad_ids[i]) == INVALID_NPC_ID || (0 <= bad_ids[i] < MAX_PLAYERS), "npcs: bad player ID tracks nothing");
        Test_Check(Npc_SetTracked(bad_ids[i], 0) == 0 || (0 <= bad_ids[i] < MAX_PLAYERS), "npcs: bad player ID can't track");
        // open.mp docs: NPC_IsValid/NPC_Destroy return false for invalid IDs.
        Test_Check(!NPC_IsValid(bad_ids[i]), "npcs: NPC_IsValid is false for a bad ID");
        Test_Check(!NPC_Destroy(bad_ids[i]), "npcs: NPC_Destroy is false for a bad ID");
        Test_Check(NPC_GetVehicle(bad_ids[i]) == INVALID_VEHICLE_ID, "npcs: NPC_GetVehicle is INVALID_VEHICLE_ID for a bad ID");
    }
    Test_Check(Npc_RequireTracked(player) == INVALID_NPC_ID, "npcs: no NPC to begin with");

    // Without an NPC, every command refuses politely (and doesn't crash).
    for (new i; i < sizeof(Npc_TestCommands); i++)
    {
        Test_FuzzCommand(Npc_TestCommands[i], 3, player);
    }
    Test_Check(Npc_GetTracked(player) == INVALID_NPC_ID || NPC_IsValid(Npc_GetTracked(player)), "npcs: commands without an NPC leave nothing behind");
    Npc_ReleaseAll(player);

    // Creating: real NPC, next to the player (GetPlayerPos says 1642, -2335, 13.5), armed.
    new const npcid = Npc_CreateForPlayer(player, true);
    Test_Check(npcid != INVALID_NPC_ID && NPC_IsValid(npcid), "npcs: /createnpc makes a valid NPC");
    Test_Check(IsPlayerNPC(npcid), "npcs: the NPC is an NPC player");
    Test_Check(Npc_GetTracked(player) == npcid && Npc_GetOwner(npcid) == player, "npcs: the player owns and tracks it");
    Test_Check(Npc_IsPlaygroundNPC(npcid), "npcs: it's marked as a playground NPC");
    Test_Check(Npc_RequireTracked(player) == npcid, "npcs: commands find it");
    Test_Check(NPC_IsSpawned(npcid), "npcs: it's spawned");
    new Float:x, Float:y, Float:z;
    NPC_GetPos(npcid, x, y, z);
    Test_Check(floatabs(x - 1645.0) < 0.01 && floatabs(y + 2335.0) < 0.01 && floatabs(z - 13.5) < 0.01, "npcs: it's 3 m east of the player");
    Test_Check(NPC_GetWeapon(npcid) == WEAPON_M4 && NPC_GetAmmo(npcid) == 500, "npcs: armed NPC has an M4 with 500 bullets");
    Test_Check(NPC_GetSkin(npcid) == 7 && NPC_GetHealth(npcid) == 100.0, "npcs: skin 7, full health");

    // A second /createnpc replaces the first.
    new const second = Npc_CreateForPlayer(player, false);
    wait_ms(100);
    Test_Check(NPC_IsValid(second) && Npc_GetTracked(player) == second, "npcs: second NPC is tracked");
    Test_Check(second == npcid || !NPC_IsValid(npcid), "npcs: first NPC was destroyed");
    Test_Check(NPC_GetWeapon(second) == WEAPON_FIST, "npcs: unarmed NPC has no weapon");

    // Commands act on it.
    Test_Command("sethealth", "55.5", player);
    Test_Check(NPC_GetHealth(second) == 55.5, "npcs: /sethealth changes health");
    Test_Command("sethealth", "101", player);
    Test_Check(NPC_GetHealth(second) == 55.5, "npcs: /sethealth refuses more than 100");
    Test_Command("sethealth", "", player);
    Test_Check(NPC_GetHealth(second) == 55.5, "npcs: /sethealth without a number changes nothing");
    Test_Command("setskin", "250", player);
    Test_Check(NPC_GetSkin(second) == 250, "npcs: /setskin changes the skin");
    Test_Command("setweapon", "24", player);
    Test_Check(NPC_GetWeapon(second) == WEAPON_DEAGLE, "npcs: /setweapon changes the weapon");
    Test_Command("setweapon", "47", player);
    Test_Check(NPC_GetWeapon(second) == WEAPON_DEAGLE, "npcs: /setweapon refuses weapon 47");
    Test_Command("setkeys", "4 128 -128", player);
    new keys, updown, leftright;
    NPC_GetKeys(second, updown, leftright, keys);
    // NPC_GetKeys gives up/down and left/right back as unsigned 16-bit numbers
    // (-128, KEY_LEFT, comes back as 65408), unlike GetPlayerKeys.
    Test_Check(keys == 4 && updown == 128 && (leftright & 0xFFFF) == (-128 & 0xFFFF), "npcs: /setkeys sets all three");
    if (leftright != -128)
    {
        printf("[TEST] note: NPC_GetKeys returned left/right %d for -128", leftright);
    }
    Test_Command("setvelocity", "1.0 2.0 0.5", player);
    Test_Command("setsurfingoffset", "0.5 -0.5 1.0", player);
    NPC_GetSurfingOffsets(second, x, y, z);
    Test_Check(x == 0.5 && y == -0.5 && z == 1.0, "npcs: /setsurfingoffset sets all three");

    // Vehicles: put it in the player's test car, take it out.
    World_CreateVehicles(player);
    new const car = World_GetVehicle(player, WORLD_VEHICLE_CAR);
    // open.mp docs: NPC_PutInVehicle returns true on success, false otherwise.
    Test_Check(NPC_PutInVehicle(second, car, 0), "npcs: NPC_PutInVehicle works with a real car");
    Test_Check(NPC_GetVehicle(second) == car && NPC_GetVehicleSeat(second) == 0, "npcs: NPC is the driver");
    Test_Check(!NPC_PutInVehicle(second, INVALID_VEHICLE_ID, 0), "npcs: NPC_PutInVehicle is false for an invalid vehicle");
    Test_Check(NPC_RemoveFromVehicle(second) && NPC_GetVehicle(second) == INVALID_VEHICLE_ID, "npcs: NPC_RemoveFromVehicle takes it out");

    // /setvehiclepos and /setvehiclerot move the NPC's vehicle, only while it's in one.
    NPC_PutInVehicle(second, car, 0);
    Test_Command("setvehiclepos", "1700 -2400 14", player);
    NPC_GetVehiclePos(second, x, y, z);
    Test_Check(Npc_TestNear(x, 1700.0) && Npc_TestNear(y, -2400.0) && Npc_TestNear(z, 14.0), "npcs: /setvehiclepos moves its vehicle");
    Test_Command("setvehiclepos", "nonsense", player);
    NPC_GetVehiclePos(second, x, y, z);
    Test_Check(Npc_TestNear(x, 1700.0), "npcs: /setvehiclepos with bad input changes nothing");
    Test_Command("setvehiclerot", "0 0 90", player);
    NPC_GetVehicleRot(second, x, y, z);
    Test_Check(Npc_TestNear(z, 90.0, 0.1), "npcs: /setvehiclerot rotates it");
    NPC_RemoveFromVehicle(second);
    Test_Command("setvehiclepos", "1 2 3", player);
    NPC_GetPos(second, x, y, z);
    Test_Check(!Npc_TestNear(x, 1.0), "npcs: /setvehiclepos does nothing on foot");

    // /facepos turns the NPC (north is 0); /faceme can't face a simulated player.
    NPC_SetPos(second, 1700.0, -2400.0, 14.0);
    Test_Command("facepos", "1700 -2390 14", player);
    new Float:angle;
    NPC_GetFacingAngle(second, angle);
    Test_Check(Npc_TestNear(angle, 0.0, 0.1) || Npc_TestNear(angle, 360.0, 0.1), "npcs: /facepos faces the point");
    Test_Command("facepos", "1690 -2400 14", player);
    NPC_GetFacingAngle(second, angle);
    Test_Check(Npc_TestNear(angle, 90.0, 0.1), "npcs: /facepos west faces 90");
    Test_Command("faceme", "", player);
    NPC_GetFacingAngle(second, angle);
    Test_Check(Npc_TestNear(angle, 90.0, 0.1), "npcs: /faceme doesn't turn to a player who isn't really there");

    // /npcopennode never opens a node without its file (open.mp would download it).
    Test_Command("npcopennode", "5", player);
    Test_Check(!NPC_IsNodeOpen(5), "npcs: /npcopennode refuses a node without its file");

    // Patrol path belongs to the player and goes with /cleanup.
    Test_Command("createpatrol", "", player);
    new const pathid = Npc_GetPatrolPath(player);
    Test_Check(NPC_IsValidPath(pathid), "npcs: /createpatrol makes a path");
    Test_Command("addpatrolpos", "", player);
    Test_Command("addpatrolpos", "", player);
    Test_Check(NPC_GetPathPointCount(pathid) == 2, "npcs: /addpatrolpos adds points");
    Test_Command("removepatrolpoint", "5", player);
    Test_Check(NPC_GetPathPointCount(pathid) == 2, "npcs: /removepatrolpoint refuses a point that doesn't exist");
    Test_Command("removepatrolpoint", "0", player);
    Test_Check(NPC_GetPathPointCount(pathid) == 1, "npcs: /removepatrolpoint removes one");
    Test_Command("npcdestroyallpaths", "", player);
    Test_Check(!NPC_IsValidPath(pathid) && NPC_GetPathCount() == 0, "npcs: /npcdestroyallpaths destroys every path");
    Test_Check(Npc_GetPatrolPath(player) == INVALID_PATH_ID, "npcs: /npcdestroyallpaths forgets the patrol paths");

    // Recordings: only names, only from npcmodes/recordings/.
    Test_Check(Npc_IsValidRecordName("TRAIN_UNITY_TO_MARKET"), "npcs: a normal recording name is accepted");
    static const bad_names[][] = { "", "../config", "a/b", "a\\b", "x.rec", "C:", "has space" };
    for (new i; i < sizeof(bad_names); i++)
    {
        Test_Check(!Npc_IsValidRecordName(bad_names[i]), "npcs: recording names with paths are refused");
    }
    new long_name[NPC_RECORD_NAME_LENGTH + 1];
    for (new i; i < NPC_RECORD_NAME_LENGTH; i++) long_name[i] = 'a';
    Test_Check(!Npc_IsValidRecordName(long_name), "npcs: a too-long recording name is refused");
    new const records = NPC_GetRecordCount();
    Test_Command("npcloadrecord", "TRAIN_UNITY_TO_MARKET", player);
    Test_Check(NPC_GetRecordCount() == records + 1, "npcs: /npcloadrecord loads a real recording");
    Test_Command("npcloadrecord", "../../config", player);
    Test_Command("npcloadrecord", "DOES_NOT_EXIST", player);
    Test_Check(NPC_GetRecordCount() == records + 1, "npcs: /npcloadrecord loads nothing else");

    // Claiming: not someone else's NPC while they're online, unless you're a moderator.
    new const theirs = Npc_CreateForPlayer(other, false);
    new id_text[12];
    valstr(id_text, theirs);
    Test_Command("claimnpc", id_text, player);
    Test_Check(Npc_GetTracked(other) == theirs && Npc_GetTracked(player) == second, "npcs: can't claim another player's NPC");
    new const foreign = NPC_Create("ScriptNPC");
    Test_Check(NPC_IsValid(foreign) && !Npc_IsPlaygroundNPC(foreign), "npcs: an NPC from another script isn't a playground NPC");
    valstr(id_text, foreign);
    Test_Command("claimnpc", id_text, player);
    Test_Check(Npc_GetTracked(player) == second, "npcs: players can't claim NPCs from other scripts");
    Player_SetAdminLevel(player, ADMIN_LEVEL_ADMIN);
    Test_Command("claimnpc", id_text, player);
    Test_Check(Npc_GetTracked(player) == foreign && Npc_GetOwner(foreign) == player, "npcs: moderators can claim them");
    pawn_call_public("OnPlaygroundCleanup", "d", player);
    wait_ms(100);
    Test_Check(NPC_IsValid(foreign), "npcs: /cleanup lets a claimed script NPC go instead of destroying it");
    Test_Check(Npc_GetTracked(player) == INVALID_NPC_ID && Npc_GetOwner(foreign) == INVALID_PLAYER_ID, "npcs: ...and forgets it");
    Test_Check(!NPC_IsValid(second) || second == foreign, "npcs: claiming destroyed the moderator's own NPC");
    valstr(id_text, theirs);
    Test_Command("claimnpc", id_text, player);
    Test_Check(Npc_GetTracked(player) == theirs && Npc_GetTracked(other) == INVALID_NPC_ID, "npcs: moderators can take a player's NPC");
    Test_Check(!NPC_IsValidPath(pathid), "npcs: /cleanup destroyed the patrol path");
    Player_SetAdminLevel(player, ADMIN_LEVEL_NONE);
    Npc_ReleaseAll(player);
    NPC_Destroy(foreign);
    wait_ms(100);

    // Fuzz: every command, with garbage input, on a real NPC in a real car.
    for (new i; i < sizeof(Npc_TestCommands); i++)
    {
        if (!NPC_IsValid(Npc_GetTracked(player)))
        {
            Npc_CreateForPlayer(player, true);
        }
        Test_FuzzCommand(Npc_TestCommands[i], 15, player);
        if (i % 20 == 0) wait_ms(1);
    }
    wait_ms(100);

    // Leaving destroys everything the player owns.
    if (!NPC_IsValid(Npc_GetTracked(player)))
    {
        Npc_CreateForPlayer(player, true);
    }
    new const last = Npc_GetTracked(player);
    Test_Command("createpatrol", "", player);
    new const last_path = Npc_GetPatrolPath(player);
    pawn_call_public("OnPlayerDisconnect", "dd", player, 1);
    wait_ms(100);
    Test_Check(!NPC_IsValid(last), "npcs: leaving destroys the player's NPC");
    Test_Check(!NPC_IsValidPath(last_path), "npcs: leaving destroys the player's path");
    Test_Check(Npc_GetTracked(player) == INVALID_NPC_ID && Npc_GetOwner(last) == INVALID_PLAYER_ID, "npcs: leaving forgets the NPC");
    Test_Check(!Npc_IsPanelTimerRunning(player), "npcs: leaving stops the debug panel");
    pawn_call_public("OnPlayerDisconnect", "dd", other, 1);
    wait_ms(100);
    Test_Check(!NPC_IsValid(theirs) || Npc_GetOwner(theirs) == INVALID_PLAYER_ID, "npcs: the other player's NPC is gone too");

    // Every NPC native, called directly (player 3 holds the test vehicles).
    Npc_TestNatives(3);

    Test_ResetPlayer(player);
    Test_ResetPlayer(other);
    Test_Connected[player] = false;
    Test_Connected[other] = false;
    Test_EndAsync();
    return 1;
}

// Late phase: every other module's tests are done, so this one may fill
// every NPC slot without starving anyone else.
hook OnTestBenchLate()
{
    Test_BeginAsync();
    pawn_call_public("Npc_Test_FullServer", "");
    return 0;
}

forward Npc_Test_FullServer();
public Npc_Test_FullServer()
{
    new const player = 1;
    Test_ResetPlayer(player);
    pawn_call_public("OnPlayerConnect", "d", player);
    // A full server: creating fails cleanly. NPC_Create returns INVALID_PLAYER_ID
    // here, not INVALID_NPC_ID as its docs page says, so only NPC_IsValid is trusted.
    new made[MAX_PLAYERS], count, last_result;
    for (; count < sizeof(made); count++)
    {
        new name[MAX_PLAYER_NAME + 1];
        format(name, sizeof(name), "Filler_%d", count);
        last_result = NPC_Create(name);
        if (!NPC_IsValid(last_result)) break;
        made[count] = last_result;
    }
    Test_Check(count < sizeof(made), "npcs: max_bots stops NPC creation");
    // docs: "or INVALID_NPC_ID on failure"; open.mp 1.6.7 returns INVALID_PLAYER_ID (65535).
    Test_Check(last_result == INVALID_PLAYER_ID, "npcs: NPC_Create returns INVALID_PLAYER_ID when the server is full");
    Test_Check(Npc_CreateForPlayer(player, true) == INVALID_NPC_ID, "npcs: /createnpc fails cleanly when the server is full");
    Test_Check(Npc_GetTracked(player) == INVALID_NPC_ID, "npcs: a failed /createnpc tracks nothing");
    for (new i; i < count; i++) NPC_Destroy(made[i]);
    wait_ms(100);

    pawn_call_public("OnPlayerDisconnect", "dd", player, 1);
    Test_ResetPlayer(player);
    Test_Connected[player] = false;
    Test_EndAsync();
    return 1;
}
