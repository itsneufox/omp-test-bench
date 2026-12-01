/*
    !        neufox's OMP Test Bench: NPC Playground Module
    *        Created by itsneufox

    ?        Description:
             Every open.mp NPC native as a command, so players can try them
             on an NPC of their own. The debug panel on the right shows
             everything about their NPC, and the NPC callbacks below tell its
             owner what it's doing.

             /npchelp lists the commands. They live in the commands_ files.
*/
// ==============================================================================================================================================================
#include "source/server/npcs/api"

#include <pp_hooks>

#include "source/server/npcs/commands_manage"
#include "source/server/npcs/commands_combat"
#include "source/server/npcs/commands_settings"
#include "source/server/npcs/commands_movement"
#include "source/server/npcs/commands_vehicles"
#include "source/server/npcs/commands_info"
#include "source/server/npcs/help"

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerConnect(playerid)
{
    // NPCs are players too, and connect like one: give them nothing.
    if (IsPlayerNPC(playerid))
    {
        return 0;
    }
    Npc_SetTracked(playerid, INVALID_NPC_ID);
    Npc_SetPatrolPath(playerid, INVALID_PATH_ID);
    return 0;
}

hook OnPlayerLogin(playerid, bool:is_new_account)
{
    #pragma unused is_new_account
    if (!Npc_IsPanelHidden(playerid))
    {
        Npc_CreatePanel(playerid);
    }
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    if (!IsPlayerNPC(playerid))
    {
        Npc_DestroyPanel(playerid);
        Npc_ResetPanelPreference(playerid);
    }
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    Npc_ReleaseAll(playerid);
    return 0;
}

hook OnGameModeExit()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        if (Npc_GetTracked(playerid) != INVALID_NPC_ID || Npc_GetPatrolPath(playerid) != INVALID_PATH_ID)
        {
            Npc_ReleaseAll(playerid);
        }
    }
    return 0;
}

// ==============================================================================================================================================================
// Timers
// ==============================================================================================================================================================
forward Npc_ClearAnimations(playerid, npcid);
public Npc_ClearAnimations(playerid, npcid)
{
    // Only if it's still their NPC (the ID may belong to a new NPC by now).
    if (Npc_GetTracked(playerid) == npcid && NPC_IsValid(npcid))
    {
        NPC_ClearAnimations(npcid);
        SendSuccessMessage(playerid, "NPC %d animations were cleared.", npcid);
    }
    return 1;
}

forward Npc_CheckPatrol(playerid);
public Npc_CheckPatrol(playerid)
{
    new const npcid = Npc_GetTracked(playerid);
    new const pathid = Npc_GetPatrolPath(playerid);
    if (!IsPlayerConnected(playerid) || npcid == INVALID_NPC_ID || !NPC_IsValid(npcid) || !NPC_IsValidPath(pathid))
    {
        Npc_StopPatrolTimer(playerid);
        return 0;
    }

    new const point = NPC_GetCurrentPathPointIndex(npcid);
    if (point != INVALID_NODE_ID)
    {
        SendInfoMessage(playerid, "NPC %d progress: point %d of %d", npcid, point + 1, NPC_GetPathPointCount(pathid));
    }
    return 1;
}

forward Npc_CheckEntry(playerid);
public Npc_CheckEntry(playerid)
{
    new const npcid = Npc_GetTracked(playerid);
    if (!IsPlayerConnected(playerid) || npcid == INVALID_NPC_ID || !NPC_IsValid(npcid))
    {
        Npc_StopEntryWatch(playerid);
        return 0;
    }

    if (NPC_IsEnteringVehicle(npcid))
    {
        new const vehicleid = NPC_GetEnteringVehicle(npcid);
        if (vehicleid != INVALID_VEHICLE_ID && vehicleid != 0)
        {
            SendInfoMessage(playerid, "NPC %d entering vehicle %d (seat %d)", npcid, vehicleid, NPC_GetEnteringVehicleSeat(npcid));
        }
    }
    return 1;
}

forward Npc_UpdatePanel(playerid);
public Npc_UpdatePanel(playerid)
{
    if (!IsPlayerConnected(playerid) || !Npc_HasPanel(playerid))
    {
        Npc_DestroyPanel(playerid);
        return 0;
    }

    new const npcid = Npc_GetTracked(playerid);
    if (npcid == INVALID_NPC_ID || !NPC_IsValid(npcid))
    {
        Npc_SetPanelText(playerid, "~y~NPC PLAYGROUND~n~~w~No NPC yet.~n~/createnpc, then /npchelp.");
        return 1;
    }

    new Float:x, Float:y, Float:z, Float:angle, Float:vx, Float:vy, Float:vz, Float:rx, Float:ry, Float:rz;
    NPC_GetPos(npcid, x, y, z);
    NPC_GetFacingAngle(npcid, angle);
    NPC_GetVelocity(npcid, vx, vy, vz);
    NPC_GetRot(npcid, rx, ry, rz);

    new const bool:spawned = NPC_IsSpawned(npcid);
    new bool:moving, bool:moving_to_player, bool:dead, bool:streamed_in, bool:entering;
    if (spawned)
    {
        moving = NPC_IsMoving(npcid);
        moving_to_player = NPC_IsMovingToPlayer(npcid, playerid);
        dead = NPC_IsDead(npcid);
        streamed_in = NPC_IsStreamedIn(npcid, playerid);
        entering = NPC_IsEnteringVehicle(npcid);
    }

    new const vehicleid = NPC_GetVehicle(npcid);
    new Float:vehicle_health, bool:siren;
    if (vehicleid != INVALID_VEHICLE_ID)
    {
        vehicle_health = NPC_GetVehicleHealth(npcid);
        siren = NPC_IsVehicleSirenUsed(npcid);
    }

    new updown, leftright, keys;
    NPC_GetKeys(npcid, updown, leftright, keys);

    new text[1536];
    format(text, sizeof(text),
        "~y~NPC DEBUG [ID: %d]~n~\
        ~g~STATS~n~~w~HP: %.0f ARM: %.0f Skin: %d Dead: %s Spawn: %s Stream: %s~n~\
        ~g~POS~n~~w~X: %.1f Y: %.1f Z: %.1f~n~\
        ~g~ROT~n~~w~Angle: %.1f RX: %.1f RY: %.1f RZ: %.1f~n~\
        ~g~VEL~n~~w~X: %.2f Y: %.2f Z: %.2f~n~\
        ~g~MOVEMENT~n~~w~Moving: %s ToPlayer: %s VW: %d Int: %d~n~",
        npcid,
        NPC_GetHealth(npcid), NPC_GetArmour(npcid), NPC_GetSkin(npcid), dead ? ("Y") : ("N"), spawned ? ("Y") : ("N"), streamed_in ? ("Y") : ("N"),
        x, y, z,
        angle, rx, ry, rz,
        vx, vy, vz,
        moving ? ("Y") : ("N"), moving_to_player ? ("Y") : ("N"), NPC_GetVirtualWorld(npcid), NPC_GetInterior(npcid)
    );

    new part[768];
    format(part, sizeof(part),
        "~y~WEAPON~n~~w~ID: %d Ammo: %d Clip: %d~n~\
        ~y~RELOAD~n~~w~Enabled: %s Infinite: %s Reloading: %s~n~\
        ~y~COMBAT~n~~w~Shoot: %s Aim: %s AimAt: %s Melee: %s Invul: %s~n~",
        _:NPC_GetWeapon(npcid), NPC_GetAmmo(npcid), NPC_GetAmmoInClip(npcid),
        NPC_IsReloadEnabled(npcid) ? ("ON") : ("OFF"), NPC_IsInfiniteAmmoEnabled(npcid) ? ("ON") : ("OFF"), NPC_IsReloading(npcid) ? ("Y") : ("N"),
        NPC_IsShooting(npcid) ? ("Y") : ("N"), NPC_IsAiming(npcid) ? ("Y") : ("N"), NPC_IsAimingAtPlayer(npcid, playerid) ? ("Y") : ("N"),
        NPC_IsMeleeAttacking(npcid) ? ("Y") : ("N"), NPC_IsInvulnerable(npcid) ? ("Y") : ("N")
    );
    strcat(text, part);

    format(part, sizeof(part),
        "~b~VEHICLE~n~~w~InVeh: %s Seat: %d HP: %.0f Enter: %s Siren: %s~n~\
        ~b~ENTERING VEH~n~~w~VehID: %d Seat: %d~n~\
        ~p~PLAYBACK~n~~w~Playing: %s Paused: %s~n~\
        ~p~NODE~n~~w~Playing: %s Paused: %s~n~\
        ~p~KEYS~n~~w~UD: %d LR: %d K: %d~n~\
        ~p~SURFING~n~~w~Veh: %d Obj: %d PObj: %d~n~\
        ~p~OTHER~n~~w~Style: %d Action: %d",
        vehicleid != INVALID_VEHICLE_ID ? ("Y") : ("N"), NPC_GetVehicleSeat(npcid), vehicle_health, entering ? ("Y") : ("N"), siren ? ("Y") : ("N"),
        NPC_GetEnteringVehicle(npcid), NPC_GetEnteringVehicleSeat(npcid),
        NPC_IsPlayingPlayback(npcid) ? ("Y") : ("N"), NPC_IsPlaybackPaused(npcid) ? ("Y") : ("N"),
        NPC_IsPlayingNode(npcid) ? ("Y") : ("N"), NPC_IsPlayingNodePaused(npcid) ? ("Y") : ("N"),
        updown, leftright, keys,
        NPC_GetSurfingVehicle(npcid), NPC_GetSurfingObject(npcid), NPC_GetSurfingPlayerObject(npcid),
        _:NPC_GetFightingStyle(npcid), _:NPC_GetSpecialAction(npcid)
    );
    strcat(text, part);

    Npc_SetPanelText(playerid, text);
    return 1;
}

// ==============================================================================================================================================================
// NPC callbacks: tell the NPC's owner what happened
// ==============================================================================================================================================================

// The player who tracks this NPC, or INVALID_PLAYER_ID.
static stock Npc_GetWatcher(const npcid)
{
    new const owner = Npc_GetOwner(npcid);
    if (owner != INVALID_PLAYER_ID && Npc_GetTracked(owner) == npcid && IsPlayerConnected(owner))
    {
        return owner;
    }
    return INVALID_PLAYER_ID;
}

hook OnNPCCreate(npcid)
{
    printf("[NPC] NPC %d has been created", npcid);
    return 0;
}

hook OnNPCDestroy(npcid)
{
    printf("[NPC] NPC %d has been destroyed", npcid);
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        SendErrorMessage(watcher, "Your NPC %d has been destroyed.", npcid);
    }
    Npc_Forget(npcid);
    return 0;
}

hook OnNPCSpawn(npcid)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        new Float:x, Float:y, Float:z;
        NPC_GetPos(npcid, x, y, z);
        SendSuccessMessage(watcher, "Your NPC %d spawned at (%.2f, %.2f, %.2f)", npcid, x, y, z);
    }
    return 0;
}

hook OnNPCRespawn(npcid)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        SendSuccessMessage(watcher, "Your NPC %d has respawned.", npcid);
    }
    return 0;
}

hook OnNPCDeath(npcid, killerid, WEAPON:reason)
{
    printf("[NPC] NPC %d died (killer: %d, weapon: %d)", npcid, killerid, _:reason);
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher == INVALID_PLAYER_ID)
    {
        return 0;
    }
    if (killerid == INVALID_PLAYER_ID)
    {
        SendErrorMessage(watcher, "Your NPC %d died (weapon: %d).", npcid, _:reason);
    }
    else
    {
        SendErrorMessage(watcher, "Your NPC %d was killed by %s (weapon: %d).", npcid, ReturnPlayerName(killerid), _:reason);
    }
    return 0;
}

hook OnNPCFinishMove(npcid)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        new Float:x, Float:y, Float:z;
        NPC_GetPos(npcid, x, y, z);
        SendSuccessMessage(watcher, "NPC %d finished moving to (%.2f, %.2f, %.2f)", npcid, x, y, z);
    }
    return 0;
}

hook OnNPCFinishMovePath(npcid, pathid)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        SendSuccessMessage(watcher, "NPC %d finished path %d", npcid, pathid);
    }
    return 0;
}

hook OnNPCFinishMovePathPoint(npcid, pathid, pointid)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        SendInfoMessage(watcher, "NPC %d reached point %d of path %d", npcid, pointid, pathid);
    }
    return 0;
}

hook OnNPCWeaponShot(npcid, WEAPON:weaponid, BULLET_HIT_TYPE:hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        new hit_name[16];
        Npc_GetHitTypeName(hittype, hit_name);
        SendInfoMessage(watcher, "NPC %d fired weapon %d at %s %d (%.2f, %.2f, %.2f)", npcid, _:weaponid, hit_name, hitid, fX, fY, fZ);
    }
    return 0;
}

hook OnNPCTakeDamage(npcid, issuerid, Float:amount, WEAPON:weaponid, bodypart)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher == INVALID_PLAYER_ID)
    {
        return 0;
    }
    if (issuerid == INVALID_PLAYER_ID)
    {
        SendInfoMessage(watcher, "NPC %d took %.1f damage (weapon: %d, bodypart: %d)", npcid, amount, _:weaponid, bodypart);
    }
    else
    {
        SendInfoMessage(watcher, "NPC %d took %.1f damage from %s (weapon: %d, bodypart: %d)", npcid, amount, ReturnPlayerName(issuerid), _:weaponid, bodypart);
    }
    return 0;
}

hook OnNPCGiveDamage(npcid, damagedid, Float:amount, WEAPON:weaponid, bodypart)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        SendInfoMessage(watcher, "NPC %d dealt %.1f damage to player %d (weapon: %d, bodypart: %d)", npcid, amount, damagedid, _:weaponid, bodypart);
    }
    return 0;
}

hook OnNPCWeaponStateChange(npcid, newState, oldState)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        new old_name[32], new_name[32];
        Npc_GetWeaponStateName(oldState, old_name);
        Npc_GetWeaponStateName(newState, new_name);
        SendInfoMessage(watcher, "NPC %d weapon state: %s -> %s", npcid, old_name, new_name);
    }
    return 0;
}

hook OnNPCPlaybackStart(npcid, recordid)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        SendSuccessMessage(watcher, "NPC %d started playback (record ID %d)", npcid, recordid);
    }
    return 0;
}

hook OnNPCPlaybackEnd(npcid, recordid)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        SendSuccessMessage(watcher, "NPC %d finished playback (record ID %d)", npcid, recordid);
    }
    return 0;
}

hook OnNPCFinishNodePoint(npcid, nodeid, pointid)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        SendInfoMessage(watcher, "NPC %d reached point %d of node %d", npcid, pointid, nodeid);
    }
    return 0;
}

hook OnNPCFinishNode(npcid, nodeid)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        SendSuccessMessage(watcher, "NPC %d finished node %d", npcid, nodeid);
    }
    return 0;
}

hook OnNPCChangeNode(npcid, newnodeid, oldnodeid)
{
    new const watcher = Npc_GetWatcher(npcid);
    if (watcher != INVALID_PLAYER_ID)
    {
        SendInfoMessage(watcher, "NPC %d changed node %d -> %d", npcid, oldnodeid, newnodeid);
    }
    return 0;
}

// ==============================================================================================================================================================
// Commands that cover the whole playground
// ==============================================================================================================================================================
CMD:playgroundstatus(playerid, params[])
{
    SendInfoMessage(playerid, "Playground | NPC: %d | Path: %d | Object: %d | Actor: %d | Vehicles: %d, %d, %d, %d", Npc_GetTracked(playerid), Npc_GetPatrolPath(playerid), World_GetObject(playerid), World_GetActor(playerid), World_GetVehicle(playerid, WORLD_VEHICLE_BIKE), World_GetVehicle(playerid, WORLD_VEHICLE_CAR), World_GetVehicle(playerid, WORLD_VEHICLE_TRAIN), World_GetVehicle(playerid, WORLD_VEHICLE_HYDRA));
    return 1;
}
