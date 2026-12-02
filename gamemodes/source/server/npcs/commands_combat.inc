/*
    !        neufox's OMP Test Bench: NPC Commands (combat)
    *        Created by itsneufox

    ?        Description:
             Combat and animations.

             Most commands act on your tracked NPC (see api.inc).
*/

CMD:aim(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    NPC_AimAt(npcid, x, y, z, false, 0, true, 0.0, 0.0, 0.6, NPC_ENTITY_CHECK_NONE);
    SendSuccessMessage(playerid, "NPC %d is now aiming at your position.", npcid);
    return 1;
}

CMD:aimfire(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    NPC_AimAt(npcid, x, y, z, true, 800, true, 0.0, 0.0, 0.6, NPC_ENTITY_CHECK_NONE);
    SendSuccessMessage(playerid, "NPC %d is now firing at your position.", npcid);
    return 1;
}

CMD:hostile(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    NPC_AimAtPlayer(npcid, playerid, true, 800, true, 0.0, 0.0, 0.8, 0.0, 0.0, 0.6, NPC_ENTITY_CHECK_PLAYER);
    SendErrorMessage(playerid, "NPC %d is now hostile towards you!", npcid);
    return 1;
}

CMD:guard(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    NPC_AimAtPlayer(npcid, playerid, false, 0, true, 0.0, 0.0, 0.0, 0.0, 0.0, 0.6, NPC_ENTITY_CHECK_PLAYER);
    SendSuccessMessage(playerid, "NPC %d is now guarding you.", npcid);
    return 1;
}

CMD:friendly(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    NPC_StopAim(npcid);
    SendSuccessMessage(playerid, "NPC %d stopped aiming.", npcid);
    return 1;
}

CMD:applydance(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    NPC_ApplyAnimation(npcid, "DANCING", "dance_loop", 4.1, true, false, false, false, 0);
    SendSuccessMessage(playerid, "NPC %d has been applied animation.", npcid);

    SetTimerEx("Npc_ClearAnimations", 25000, false, "ii", playerid, npcid);

    return 1;
}

CMD:setdance(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    NPC_SetAnimation(npcid, 405, 4.1, true, false, false, false, 0);
    SendSuccessMessage(playerid, "NPC %d has been set to animate.", npcid);

    SetTimerEx("Npc_ClearAnimations", 25000, false, "ii", playerid, npcid);

    return 1;
}

CMD:getanim(playerid, params[])
{
    new npcid = Npc_GetTracked(playerid);
    if (npcid == INVALID_NPC_ID)
        return SendErrorMessage(playerid, "You have no NPC.");

    new animid, time;
    new Float:delta;
    new bool:loop, bool:lockX, bool:lockY, bool:freeze;

    if (!NPC_GetAnimation(npcid, animid, delta, loop, lockX, lockY, freeze, time))
        return SendErrorMessage(playerid, "Failed to get animation data (maybe no active animation).");

    SendClientMessage(playerid, COLOUR_WHITE, "NPC %d animID: %d | delta: %.2f | loop: %d | lockX: %d | lockY: %d | freeze: %d | time: %d",
        npcid, animid, delta, _:loop, _:lockX, _:lockY, _:freeze, time);

    return 1;
}

CMD:resetanim(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    NPC_ResetAnimation(npcid);
    SendSuccessMessage(playerid, "NPC %d animation has been reset.", npcid);

    return 1;
}

CMD:npcshoot(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    new weapon = NPC_GetWeapon(npcid);
    NPC_Shoot(npcid, WEAPON:weapon, playerid, 1, x, y, z, 0.0, 0.0, 0.0, true, NPC_ENTITY_CHECK_ALL);

    SendSuccessMessage(playerid, "NPC %d fired a shot at you.", npcid);
    return 1;
}

CMD:npcmeleeattack(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    // The time is optional: 1000 ms if left out.
    new time;
    if (sscanf(params, "I(1000)", time))
        return SendUsageMessage(playerid, "/npcmeleeattack [ms]");

    new bool:success = NPC_MeleeAttack(npcid, time, false);
    SendSuccessMessage(playerid, "NPC %d melee attack for %dms: %s", npcid, time, success ? "Success" : "Failed");
    return 1;
}

CMD:npcstopmelee(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:success = NPC_StopMeleeAttack(npcid);

    SendSuccessMessage(playerid, "NPC %d stop melee attack: %s", npcid, success ? "Success" : "Failed");
    return 1;
}

CMD:clearanim(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    NPC_ClearAnimations(npcid);
    SendSuccessMessage(playerid, "NPC %d animations cleared.", npcid);
    return 1;
}
