/*
    !        neufox's OMP Test Bench: NPC Commands (manage)
    *        Created by itsneufox

    ?        Description:
             Creating, claiming and removing NPCs.

             Most commands act on your tracked NPC (see api.inc).
*/

CMD:createnpc(playerid, params[])
{
    new const npcid = Npc_CreateForPlayer(playerid, true);
    if (npcid == INVALID_NPC_ID)
    {
        return SendErrorMessage(playerid, "Failed to create an armed NPC (is max_bots in config.json high enough?).");
    }
    SendSuccessMessage(playerid, "Armed NPC (ID %d) spawned next to you. /npchelp lists what you can do with it.", npcid);
    return 1;
}

CMD:createunarmednpc(playerid, params[])
{
    new const npcid = Npc_CreateForPlayer(playerid, false);
    if (npcid == INVALID_NPC_ID)
    {
        return SendErrorMessage(playerid, "Failed to create an unarmed NPC (is max_bots in config.json high enough?).");
    }
    SendSuccessMessage(playerid, "Unarmed NPC (ID %d) spawned next to you. /npchelp lists what you can do with it.", npcid);
    return 1;
}

CMD:destroynpc(playerid, params[])
{
    new npcid = Npc_GetTracked(playerid);

    if (!NPC_IsValid(npcid))
    {
        SendErrorMessage(playerid, "You don't have a valid NPC to destroy.");
        return 1;
    }

    if (NPC_Destroy(npcid))
    {
        SendSuccessMessage(playerid, "Your NPC (ID %d) was destroyed.", npcid);
        Npc_Forget(npcid);
    }
    else
    {
        SendErrorMessage(playerid, "Failed to destroy your NPC (ID %d).", npcid);
    }

    return 1;
}

CMD:respawnnpc(playerid, params[])
{
    new npcid = Npc_GetTracked(playerid);

    if (!NPC_IsValid(npcid))
    {
        SendErrorMessage(playerid, "You don't have a valid NPC to respawn.");
        return 1;
    }

    if (NPC_Respawn(npcid))
    {
        SendSuccessMessage(playerid, "Your NPC (ID %d) has been respawned.", npcid);
    }
    else
    {
        SendErrorMessage(playerid, "Failed to respawn your NPC (ID %d).", npcid);
    }

    return 1;
}

CMD:claimnpc(playerid, params[])
{
    new npcid;
    if (sscanf(params, "i", npcid))
        return SendUsageMessage(playerid, "/claimnpc [npcid]");

    if (!NPC_IsValid(npcid))
        return SendErrorMessage(playerid, "Invalid NPC ID!");

    if (Npc_GetTracked(playerid) == npcid)
        return SendInfoMessage(playerid, "You're already debugging NPC %d.", npcid);

    // NPCs made by other scripts (the trains, the autotest) are for moderators.
    if (!Npc_IsPlaygroundNPC(npcid) && !Player_IsAdmin(playerid, ADMIN_LEVEL_MODERATOR))
        return SendErrorMessage(playerid, "That NPC isn't from the playground. Only moderators can claim it.");

    // Someone else's NPC can't be taken while they're online.
    new const owner = Npc_GetOwner(npcid);
    if (owner != INVALID_PLAYER_ID && owner != playerid && IsPlayerConnected(owner) && !Player_IsAdmin(playerid, ADMIN_LEVEL_MODERATOR))
        return SendErrorMessage(playerid, "NPC %d belongs to %s.", npcid, ReturnPlayerName(owner));

    Npc_DestroyTracked(playerid);
    if (owner != INVALID_PLAYER_ID && owner != playerid && IsPlayerConnected(owner))
    {
        Npc_SetTracked(owner, INVALID_NPC_ID);
        SendInfoMessage(owner, "NPC %d was claimed by %s.", npcid, ReturnPlayerName(playerid));
    }
    Npc_SetTracked(playerid, npcid);
    SendSuccessMessage(playerid, "Now debugging NPC ID %d", npcid);
    return 1;
}

CMD:countnpcs(playerid, params[])
{
    new npcs[MAX_NPCS];
    new count = NPC_GetAll(npcs);

    SendSuccessMessage(playerid, "There are %d NPCs on the server.", count);

    return 1;
}

CMD:npckill(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    NPC_Kill(npcid);

    SendSuccessMessage(playerid, "NPC %d has been killed.", npcid);
    return 1;
}
