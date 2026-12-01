/*
    !        neufox's OMP Test Bench: World Playground Module
    *        Created by itsneufox

    ?        Description:
             Per-player test vehicles, object and actor, and the commands
             that make and destroy them. Also owns /cleanup, which tells every
             playground module to release what the player owns.
*/
// ==============================================================================================================================================================
#include "source/server/world/api"

#include <pp_hooks>

// Every playground module hooks this to destroy what the player owns.
// Called by /cleanup and when the player leaves.
forward OnPlaygroundCleanup(playerid);
public OnPlaygroundCleanup(playerid)
{
    return 1;
}

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnPlayerConnect(playerid)
{
    World_ResetPlayer(playerid);
    return 0;
}

hook OnPlayerLogin(playerid, bool:is_new_account)
{
    #pragma unused is_new_account
    World_CreateVehicles(playerid);
    return 0;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    World_CleanupPlayer(playerid);
    return 0;
}

hook OnPlaygroundCleanup(playerid)
{
    World_ReleaseAll(playerid);
    return 0;
}

// ==============================================================================================================================================================
// Commands
// ==============================================================================================================================================================
CMD:worldhelp(playerid, params[])
{
    ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, "World Playground Commands",
        "/spawnvehicles\tRespawn your motorcycle, car, train and Hydra\n\
        /destroyvehicles\tDestroy your four test vehicles\n\
        /createobject\tCreate (or replace) a box next to you\n\
        /destroyobject\tDestroy your box\n\
        /createactor\tCreate (or replace) an actor next to you\n\
        /destroyactor\tDestroy your actor\n\
        /playgroundstatus\tShow the IDs of everything you own\n\
        /cleanup\tDestroy everything you own (NPC, path, vehicles, object, actor)\n\
        /npchelp\tNPC commands\n\
        /runautotest\tNPC/vehicle/object/actor self-test (admins)",
        "Close"
    );
    return 1;
}

CMD:spawnvehicles(playerid, params[])
{
    new const created = World_CreateVehicles(playerid);
    if (created < WORLD_VEHICLE_COUNT)
    {
        return SendErrorMessage(playerid, "Only %d of your %d test vehicles could be created (the vehicle pool is full).", created, WORLD_VEHICLE_COUNT);
    }
    SendSuccessMessage(playerid, "Your motorcycle, car, train and Hydra were respawned.");
    return 1;
}

CMD:destroyvehicles(playerid, params[])
{
    World_DestroyVehicles(playerid);
    SendSuccessMessage(playerid, "Your test vehicles were destroyed.");
    return 1;
}

CMD:createobject(playerid, params[])
{
    if (!World_CreateObject(playerid))
    {
        return SendErrorMessage(playerid, "Failed to create an object.");
    }
    SendSuccessMessage(playerid, "Object %d (model %d) created next to you.", World_GetObject(playerid), WORLD_OBJECT_MODEL);
    return 1;
}

CMD:destroyobject(playerid, params[])
{
    World_DestroyObject(playerid);
    SendSuccessMessage(playerid, "Your test object was destroyed.");
    return 1;
}

CMD:createactor(playerid, params[])
{
    if (!World_CreateActor(playerid))
    {
        return SendErrorMessage(playerid, "Failed to create an actor.");
    }
    SendSuccessMessage(playerid, "Actor %d (skin %d) created next to you.", World_GetActor(playerid), WORLD_ACTOR_SKIN);
    return 1;
}

CMD:destroyactor(playerid, params[])
{
    World_DestroyActor(playerid);
    SendSuccessMessage(playerid, "Your test actor was destroyed.");
    return 1;
}

CMD:cleanup(playerid, params[])
{
    World_CleanupPlayer(playerid);
    SendSuccessMessage(playerid, "Everything you owned in the playground was destroyed. /spawnvehicles brings the vehicles back.");
    return 1;
}
