/*
    !        neufox's OMP Test Bench: World Playground Tests
    *        Created by itsneufox

    ?        Description:
             Player 0 is simulated (GetPlayerPos says the LS airport). The
             vehicle, object and actor pools are real.
*/
#include <pp_hooks>
hook OnTestBench()
{
    new const vehicles_before = World_Test_CountVehicles();
    static const commands[][] = { "worldhelp", "spawnvehicles", "destroyvehicles", "createobject", "destroyobject", "createactor", "destroyactor", "cleanup" };
    for (new i; i < sizeof(commands); i++)
    {
        Test_CheckCommand(commands[i], ADMIN_LEVEL_NONE);
    }

    // Vehicles: four of them, real, and owned by the player.
    Test_Check(World_CreateVehicles(0) == WORLD_VEHICLE_COUNT, "world: all four test vehicles are created");
    new vehicles[WORLD_VEHICLE_COUNT];
    for (new slot; slot < WORLD_VEHICLE_COUNT; slot++)
    {
        vehicles[slot] = World_GetVehicle(0, slot);
        Test_Check(IsValidVehicle(vehicles[slot]), "world: test vehicle exists");
        Test_Check(GetVehicleModel(vehicles[slot]) == World_GetVehicleModel(slot), "world: test vehicle has the right model");
        Test_Check(World_GetVehicleOwner(vehicles[slot]) == 0, "world: test vehicle belongs to the player");
    }
    Test_Check(World_GetVehicle(0, -1) == INVALID_VEHICLE_ID && World_GetVehicle(0, WORLD_VEHICLE_COUNT) == INVALID_VEHICLE_ID, "world: invalid vehicle slots give INVALID_VEHICLE_ID");
    Test_Check(World_GetVehicle(-1, 0) == INVALID_VEHICLE_ID && World_GetVehicle(MAX_PLAYERS, 0) == INVALID_VEHICLE_ID, "world: invalid player IDs give INVALID_VEHICLE_ID");
    Test_Check(World_GetVehicleOwner(INVALID_VEHICLE_ID) == INVALID_PLAYER_ID, "world: INVALID_VEHICLE_ID has no owner");

    // Respawning replaces them: the old ones are destroyed, not leaked.
    World_CreateVehicles(0);
    for (new slot; slot < WORLD_VEHICLE_COUNT; slot++)
    {
        new const vehicleid = World_GetVehicle(0, slot);
        Test_Check(IsValidVehicle(vehicleid), "world: respawned vehicle exists");
        if (vehicleid != vehicles[slot])
        {
            Test_Check(!IsValidVehicle(vehicles[slot]), "world: old vehicle was destroyed on respawn");
        }
    }

    // One object and one actor at a time.
    Test_Check(World_CreateObject(0) && IsValidObject(World_GetObject(0)), "world: object is created");
    new const first_object = World_GetObject(0);
    Test_Check(World_CreateObject(0) && IsValidObject(World_GetObject(0)), "world: object is replaced");
    Test_Check(first_object == World_GetObject(0) || !IsValidObject(first_object), "world: old object was destroyed");
    new Float:x, Float:y, Float:z;
    GetObjectPos(World_GetObject(0), x, y, z);
    Test_Check(x == 1642.0 + 5.0 && y == -2335.0 && z == 13.5, "world: object is 5 m east of the player");

    Test_Check(World_CreateActor(0) && IsValidActor(World_GetActor(0)), "world: actor is created");
    new const first_actor = World_GetActor(0);
    Test_Check(World_CreateActor(0) && IsValidActor(World_GetActor(0)), "world: actor is replaced");
    Test_Check(first_actor == World_GetActor(0) || !IsValidActor(first_actor), "world: old actor was destroyed");
    Test_Check(GetActorSkin(World_GetActor(0)) == WORLD_ACTOR_SKIN, "world: actor has the configured skin");

    // The commands do the same.
    Test_Command("destroyobject");
    Test_Command("destroyactor");
    Test_Check(World_GetObject(0) == INVALID_OBJECT_ID && World_GetActor(0) == INVALID_ACTOR_ID, "world: destroy commands forget the object and actor");
    Test_Command("createobject");
    Test_Command("createactor");
    Test_Check(IsValidObject(World_GetObject(0)) && IsValidActor(World_GetActor(0)), "world: create commands work");

    // /cleanup (and leaving) destroys everything.
    new const object = World_GetObject(0), actor = World_GetActor(0);
    for (new slot; slot < WORLD_VEHICLE_COUNT; slot++) vehicles[slot] = World_GetVehicle(0, slot);
    Test_Command("cleanup");
    Test_Check(!IsValidObject(object) && !IsValidActor(actor), "world: /cleanup destroys the object and actor");
    for (new slot; slot < WORLD_VEHICLE_COUNT; slot++)
    {
        Test_Check(World_GetVehicle(0, slot) == INVALID_VEHICLE_ID && !IsValidVehicle(vehicles[slot]), "world: /cleanup destroys the vehicles");
    }

    World_CreateVehicles(0);
    World_CreateObject(0);
    for (new slot; slot < WORLD_VEHICLE_COUNT; slot++) vehicles[slot] = World_GetVehicle(0, slot);
    pawn_call_public("OnPlayerDisconnect", "dd", 0, 1);
    for (new slot; slot < WORLD_VEHICLE_COUNT; slot++)
    {
        Test_Check(!IsValidVehicle(vehicles[slot]), "world: leaving destroys the vehicles");
    }
    Test_Check(World_GetObject(0) == INVALID_OBJECT_ID, "world: leaving destroys the object");

    // Logging in gives the player their vehicles.
    Test_ResetPlayer(0);
    pawn_call_public("OnPlayerLogin", "dd", 0, false);
    Test_Check(IsValidVehicle(World_GetVehicle(0, WORLD_VEHICLE_HYDRA)), "world: login creates the test vehicles");

    World_ReleaseAll(0);
    // A train is several vehicles (the carriages): none may be left behind.
    Test_Check(World_Test_CountVehicles() == vehicles_before, "world: no vehicles (or train carriages) are left behind");
    Test_ResetPlayer(0);
    return 0;
}

stock World_Test_CountVehicles()
{
    new count;
    for (new vehicleid = 1; vehicleid <= MAX_VEHICLES; vehicleid++)
    {
        if (IsValidVehicle(vehicleid))
        {
            count++;
        }
    }
    return count;
}
