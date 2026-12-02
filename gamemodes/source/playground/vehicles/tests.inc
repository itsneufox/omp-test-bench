/*
    !        neufox's OMP Test Bench: Vehicles Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every vehicle native against its open.mp docs page, on
             real vehicles. Where open.mp 1.6.7 does something else, the
             test checks what it really does and says so in a comment.

             The natives that need a driver run on PgVehicle_TestDriver, on
             their own "thread": one NPC sits in a Hydra for 50 ms.

             Commands run as simulated player 5 (player 6 for the driver
             part); only vehicles made here are destroyed.
*/
#define PGVEH_TEST_PLAYER           (5)
#define PGVEH_TEST_DRIVER_PLAYER    (6)

static const PgVehicle_TestCommands[][] =
{
    "vehcreate", "vehstatic", "vehstaticex", "vehselect", "vehlist", "vehpool", "vehrespawn",
    "vehmanualengine", "vehfriendlyfire", "vehpos", "vehangle", "vehrot", "vehdist", "vehvel", "vehangvel",
    "vehhealth", "vehrepair", "vehdamage", "vehvw", "vehint", "vehparams", "vehdoors", "vehwindows",
    "vehsiren", "vehsirenfit", "vehobjective", "vehtrailer", "vehcolour", "vehpaintjob", "vehcomp",
    "vehcancomp", "vehplate", "vehrandcolour", "vehcolourhex", "vehinfo", "vehmodelinfo", "vehspawninfo",
    "vehrespawndelay", "vehoccupants", "vehaircraft", "vehplayerstate", "vehhelp",
    // These two destroy vehicles, so they're fuzzed last.
    "vehdestroy", "vehcleanup"
};

static stock bool:PgVehicle_TestNear(const Float:value, const Float:expected, const Float:tolerance = 0.01)
{
    return floatabs(value - expected) <= tolerance;
}

// A vehicle ID inside the pool range that no vehicle has right now.
static stock PgVehicle_TestFreeId()
{
    for (new vehicleid = MAX_VEHICLES - 1; vehicleid > 0; vehicleid--)
    {
        if (!IsValidVehicle(vehicleid))
        {
            return vehicleid;
        }
    }
    return INVALID_VEHICLE_ID;
}

static stock PgVehicle_TestCount()
{
    new vehicles[MAX_VEHICLES];
    return GetVehicles(vehicles);
}

// Gives the player a playground car to point commands at, if they have none.
static stock PgVehicle_TestEnsureTarget(const playerid)
{
    if (PgVehicle_GetTarget(playerid) == INVALID_VEHICLE_ID)
    {
        if (PgVehicle_GetCount(playerid) >= PGVEH_MAX_PER_PLAYER)
        {
            PgVehicle_DestroyAll(playerid);
        }
        PgVehicle_Create(playerid, 411, 1700.0, -2300.0, 13.5, 0.0, 1, 1);
    }
    return PgVehicle_GetTarget(playerid);
}

// Creating, destroying and the pool.
static stock PgVehicle_TestPool()
{
    new const before = PgVehicle_TestCount();

    // docs: CreateVehicle returns the ID (1 to MAX_VEHICLES).
    new const car = CreateVehicle(411, 100.0, 200.0, 10.0, 90.0, 3, 5, 60, false);
    Test_Check(1 <= car < MAX_VEHICLES && IsValidVehicle(car), "vehicles: CreateVehicle returns a valid ID");
    Test_Check(PgVehicle_TestCount() == before + 1, "vehicles: GetVehicles counts the new vehicle");
    // docs: INVALID_VEHICLE_ID for an invalid model.
    Test_Check(CreateVehicle(399, 0.0, 0.0, 3.0, 0.0, 1, 1, -1) == INVALID_VEHICLE_ID, "vehicles: CreateVehicle refuses model 399");
    Test_Check(CreateVehicle(612, 0.0, 0.0, 3.0, 0.0, 1, 1, -1) == INVALID_VEHICLE_ID, "vehicles: CreateVehicle refuses model 612");
    // docs: 0 for trains (537, 538); open.mp 1.6.7 returns INVALID_VEHICLE_ID.
    Test_Check(CreateVehicle(538, 0.0, 0.0, 3.0, 0.0, 1, 1, -1) == INVALID_VEHICLE_ID, "vehicles: CreateVehicle can't make a train (INVALID_VEHICLE_ID)");
    Test_Check(CreateVehicle(537, 0.0, 0.0, 3.0, 0.0, 1, 1, -1) == INVALID_VEHICLE_ID, "vehicles: CreateVehicle can't make a freight train");
    Test_Check(PgVehicle_TestCount() == before + 1, "vehicles: refused models create nothing");

    // docs: AddStaticVehicle(Ex) return the ID, or INVALID_VEHICLE_ID for a bad model.
    new const static_car = AddStaticVehicle(400, 110.0, 200.0, 10.0, 0.0, 1, 1);
    Test_Check(IsValidVehicle(static_car) && GetVehicleModel(static_car) == 400, "vehicles: AddStaticVehicle makes the model");
    Test_Check(AddStaticVehicle(399, 0.0, 0.0, 3.0, 0.0, 1, 1) == INVALID_VEHICLE_ID, "vehicles: AddStaticVehicle refuses model 399");
    Test_Check(AddStaticVehicleEx(399, 0.0, 0.0, 3.0, 0.0, 1, 1, -1) == INVALID_VEHICLE_ID, "vehicles: AddStaticVehicleEx refuses model 399");
    new const siren_car = AddStaticVehicleEx(596, 120.0, 200.0, 10.0, 0.0, 1, 1, 30, true);
    Test_Check(IsValidVehicle(siren_car) && GetVehicleModel(siren_car) == 596, "vehicles: AddStaticVehicleEx makes the model");
    Test_Check(GetVehicleRespawnDelay(siren_car) == 30, "vehicles: AddStaticVehicleEx keeps the respawn delay");
    Test_Check(IsVehicleSirenEnabled(siren_car), "vehicles: AddStaticVehicleEx addSiren fits a siren");
    Test_Check(!IsVehicleSirenEnabled(car), "vehicles: no siren without addSiren");

    // docs: trains need AddStaticVehicleEx. The Brown Streak brings three carriages.
    new const count_before_train = PgVehicle_TestCount();
    new const train = AddStaticVehicleEx(538, 2216.49, -1645.40, 17.03, 180.0, 1, 1, -1);
    Test_Check(IsValidVehicle(train) && GetVehicleModel(train) == 538, "vehicles: AddStaticVehicleEx makes a train");
    Test_Check(PgVehicle_TestCount() == count_before_train + 4, "vehicles: the train comes with three carriages");
    Test_Check(GetVehicleTrainSpeed(train) == 0.0, "vehicles: a parked train has speed 0");
    Test_Check(DestroyVehicle(train), "vehicles: DestroyVehicle destroys the train");
    Test_Check(PgVehicle_TestCount() == count_before_train, "vehicles: destroying the train removes its carriages");

    // GetVehicleModelCount / GetVehicleModelsUsed (docs: counts of models on the server).
    new const models_used = GetVehicleModelsUsed();
    new const vortex_count = GetVehicleModelCount(539);
    new const vortex1 = CreateVehicle(539, 130.0, 200.0, 10.0, 0.0, 1, 1, -1);
    new const vortex2 = CreateVehicle(539, 140.0, 200.0, 10.0, 0.0, 1, 1, -1);
    Test_Check(GetVehicleModelCount(539) == vortex_count + 2, "vehicles: GetVehicleModelCount counts both new vehicles");
    Test_Check(GetVehicleModelsUsed() == models_used + (vortex_count == 0 ? 1 : 0), "vehicles: GetVehicleModelsUsed counts a new model once");
    Test_Check(GetVehicleModelCount(9999) == 0 && GetVehicleModelCount(-1) == 0, "vehicles: GetVehicleModelCount is 0 for invalid models");
    DestroyVehicle(vortex1);
    DestroyVehicle(vortex2);
    Test_Check(GetVehicleModelCount(539) == vortex_count && GetVehicleModelsUsed() == models_used, "vehicles: model counts drop after destroying");

    // docs: GetVehicles returns the number of vehicles stored in the array.
    new vehicles[MAX_VEHICLES];
    new const count = GetVehicles(vehicles);
    new bool:found;
    for (new i; i < count; i++)
    {
        if (vehicles[i] == car) found = true;
    }
    Test_Check(count == PgVehicle_TestCount() && found, "vehicles: GetVehicles lists the new vehicle");
    new small[4] = { -7, -7, -7, -7 };
    new const small_count = GetVehicles(small, 2);
    Test_Check(IsValidVehicle(small[0]) && IsValidVehicle(small[1]) && small[0] != small[1], "vehicles: GetVehicles fills a small array");
    Test_Check(small[2] == -7 && small[3] == -7, "vehicles: GetVehicles writes no more than size");
    // docs: the number stored; open.mp 1.6.7 returns size + 1 when there are more vehicles than fit.
    Test_Check(count < 3 || small_count == 3, "vehicles: GetVehicles returns size + 1 when the array is too small");
    if (small_count != 2)
    {
        printf("[TEST] note: GetVehicles(array, 2) returned %d with %d vehicles (docs: the number stored)", small_count, count);
    }

    // docs: DestroyVehicle is true once, then false (the vehicle doesn't exist).
    Test_Check(DestroyVehicle(static_car) && DestroyVehicle(siren_car), "vehicles: DestroyVehicle is true for real vehicles");
    Test_Check(DestroyVehicle(car), "vehicles: DestroyVehicle is true");
    Test_Check(!IsValidVehicle(car), "vehicles: IsValidVehicle is false after DestroyVehicle");
    Test_Check(!DestroyVehicle(car), "vehicles: DestroyVehicle is false the second time");
    Test_Check(!DestroyVehicle(INVALID_VEHICLE_ID) && !DestroyVehicle(0) && !DestroyVehicle(-1), "vehicles: DestroyVehicle is false for invalid IDs");
    Test_Check(!IsValidVehicle(INVALID_VEHICLE_ID) && !IsValidVehicle(0) && !IsValidVehicle(-1), "vehicles: IsValidVehicle is false for invalid IDs");
    Test_Check(PgVehicle_TestCount() == before, "vehicles: the pool is back to where it was");
    return 1;
}

// Position, rotation, velocity and the other per-vehicle getters and setters.
static stock PgVehicle_TestState(const bad)
{
    new const car = CreateVehicle(411, 100.0, 200.0, 10.0, 90.0, 3, 5, 60, false);
    new Float:x, Float:y, Float:z, Float:w, Float:angle;

    // Position (docs: true, or false when the vehicle doesn't exist).
    Test_Check(GetVehiclePos(car, x, y, z) && x == 100.0 && y == 200.0 && z == 10.0, "vehicles: GetVehiclePos gives the spawn position");
    Test_Check(SetVehiclePos(car, 1.0, 2.0, 3.0), "vehicles: SetVehiclePos is true");
    GetVehiclePos(car, x, y, z);
    Test_Check(x == 1.0 && y == 2.0 && z == 3.0, "vehicles: SetVehiclePos -> GetVehiclePos");
    Test_Check(!SetVehiclePos(bad, 1.0, 2.0, 3.0) && !GetVehiclePos(bad, x, y, z), "vehicles: Get/SetVehiclePos are false for an invalid vehicle");
    SetVehiclePos(car, 100.0, 200.0, 10.0);
    // docs: the distance from the point (a 3-4-5 triangle here).
    Test_Check(PgVehicle_TestNear(GetVehicleDistanceFromPoint(car, 100.0, 203.0, 14.0), 5.0), "vehicles: GetVehicleDistanceFromPoint");
    Test_Check(GetVehicleDistanceFromPoint(bad, 1.0, 1.0, 1.0) == 0.0, "vehicles: GetVehicleDistanceFromPoint is 0.0 for an invalid vehicle");

    // Rotation of a vehicle created at 90 degrees.
    Test_Check(GetVehicleZAngle(car, angle) && PgVehicle_TestNear(angle, 90.0), "vehicles: GetVehicleZAngle gives the spawn angle");
    Test_Check(GetVehicleRotationQuat(car, w, x, y, z), "vehicles: GetVehicleRotationQuat is true");
    Test_Check(PgVehicle_TestNear(w * w + x * x + y * y + z * z, 1.0) && PgVehicle_TestNear(floatabs(w), 0.7071) && PgVehicle_TestNear(floatabs(z), 0.7071), "vehicles: GetVehicleRotationQuat is a 90 degree turn around Z");
    Test_Check(GetVehicleRotation(car, x, y, z) && PgVehicle_TestNear(x, 0.0) && PgVehicle_TestNear(y, 0.0) && PgVehicle_TestNear(z, 90.0), "vehicles: GetVehicleRotation gives 0, 0, 90");
    new Float:rx, Float:ry, Float:rz, Float:ux, Float:uy, Float:uz, Float:ax, Float:ay, Float:az;
    Test_Check(GetVehicleMatrix(car, rx, ry, rz, ux, uy, uz, ax, ay, az), "vehicles: GetVehicleMatrix is true");
    Test_Check(PgVehicle_TestNear(rx * rx + ry * ry + rz * rz, 1.0) && PgVehicle_TestNear(ux * ux + uy * uy + uz * uz, 1.0) && PgVehicle_TestNear(az, 1.0), "vehicles: GetVehicleMatrix rows are unit vectors, standing upright");
    Test_Check(PgVehicle_TestNear(rx * ux + ry * uy + rz * uz, 0.0), "vehicles: GetVehicleMatrix right and up are perpendicular");
    Test_Check(!GetVehicleRotationQuat(bad, w, x, y, z) && !GetVehicleRotation(bad, x, y, z) && !GetVehicleMatrix(bad, rx, ry, rz, ux, uy, uz, ax, ay, az), "vehicles: rotation getters are false for an invalid vehicle");
    Test_Check(SetVehicleZAngle(car, 45.0) && GetVehicleZAngle(car, angle) && PgVehicle_TestNear(angle, 45.0), "vehicles: SetVehicleZAngle -> GetVehicleZAngle");
    Test_Check(!SetVehicleZAngle(bad, 45.0) && !GetVehicleZAngle(bad, angle), "vehicles: Get/SetVehicleZAngle are false for an invalid vehicle");

    // docs: velocity has no effect on unoccupied vehicles; the call still succeeds.
    Test_Check(SetVehicleVelocity(car, 1.0, 2.0, 0.5), "vehicles: SetVehicleVelocity is true");
    Test_Check(GetVehicleVelocity(car, x, y, z) && x == 0.0 && y == 0.0 && z == 0.0, "vehicles: SetVehicleVelocity doesn't move an unoccupied vehicle");
    Test_Check(SetVehicleAngularVelocity(car, 0.1, 0.2, 0.3), "vehicles: SetVehicleAngularVelocity is true");
    Test_Check(!SetVehicleVelocity(bad, 1.0, 1.0, 1.0) && !GetVehicleVelocity(bad, x, y, z) && !SetVehicleAngularVelocity(bad, 1.0, 1.0, 1.0), "vehicles: velocity natives are false for an invalid vehicle");

    // Health (docs: full is 1000, higher is possible).
    new Float:health;
    Test_Check(GetVehicleHealth(car, health) && health == 1000.0, "vehicles: a new vehicle has 1000 health");
    Test_Check(SetVehicleHealth(car, 500.5) && GetVehicleHealth(car, health) && health == 500.5, "vehicles: SetVehicleHealth -> GetVehicleHealth");
    Test_Check(SetVehicleHealth(car, 5000.0) && GetVehicleHealth(car, health) && health == 5000.0, "vehicles: health above 1000 is kept");
    health = 3.0;
    Test_Check(!SetVehicleHealth(bad, 1.0) && !GetVehicleHealth(bad, health) && health == 3.0, "vehicles: Get/SetVehicleHealth are false for an invalid vehicle");
    // Dead means it blew up; low health alone isn't death.
    SetVehicleHealth(car, 0.0);
    Test_Check(!IsVehicleDead(car), "vehicles: IsVehicleDead is false until the vehicle blows up");
    Test_Check(!IsVehicleDead(bad), "vehicles: IsVehicleDead is false for an invalid vehicle");

    // Damage (docs: GetVehicleDamageStatus 1/0).
    new VEHICLE_PANEL_STATUS:panels, VEHICLE_DOOR_STATUS:doors, VEHICLE_LIGHT_STATUS:lights, VEHICLE_TYRE_STATUS:tyres;
    Test_Check(GetVehicleDamageStatus(car, panels, doors, lights, tyres) && _:panels == 0 && _:doors == 0 && _:lights == 0 && _:tyres == 0, "vehicles: a new vehicle has no damage");
    UpdateVehicleDamageStatus(car, VEHICLE_PANEL_STATUS:0x1234, VEHICLE_DOOR_STATUS:0x0102, VEHICLE_LIGHT_STATUS:5, VEHICLE_TYRE_STATUS:15);
    GetVehicleDamageStatus(car, panels, doors, lights, tyres);
    Test_Check(_:panels == 0x1234 && _:doors == 0x0102 && _:lights == 5 && _:tyres == 15, "vehicles: UpdateVehicleDamageStatus -> GetVehicleDamageStatus");
    Test_Check(!GetVehicleDamageStatus(bad, panels, doors, lights, tyres), "vehicles: GetVehicleDamageStatus is false for an invalid vehicle");
    Test_Check(!UpdateVehicleDamageStatus(bad, VEHICLE_PANEL_STATUS:1, VEHICLE_DOOR_STATUS:1, VEHICLE_LIGHT_STATUS:1, VEHICLE_TYRE_STATUS:1), "vehicles: UpdateVehicleDamageStatus is false for an invalid vehicle");
    // docs: RepairVehicle fixes health and visual damage.
    Test_Check(RepairVehicle(car), "vehicles: RepairVehicle is true");
    GetVehicleDamageStatus(car, panels, doors, lights, tyres);
    GetVehicleHealth(car, health);
    Test_Check(health == 1000.0 && _:panels == 0 && _:doors == 0 && _:lights == 0 && _:tyres == 0, "vehicles: RepairVehicle resets health and damage");
    Test_Check(!RepairVehicle(bad), "vehicles: RepairVehicle is false for an invalid vehicle");

    // World and interior.
    Test_Check(GetVehicleVirtualWorld(car) == 0 && GetVehicleInterior(car) == 0, "vehicles: a new vehicle is in world 0, interior 0");
    Test_Check(SetVehicleVirtualWorld(car, 7) && GetVehicleVirtualWorld(car) == 7, "vehicles: SetVehicleVirtualWorld -> GetVehicleVirtualWorld");
    Test_Check(LinkVehicleToInterior(car, 5) && GetVehicleInterior(car) == 5, "vehicles: LinkVehicleToInterior -> GetVehicleInterior");
    Test_Check(!SetVehicleVirtualWorld(bad, 7) && GetVehicleVirtualWorld(bad) == 0, "vehicles: virtual world natives fail for an invalid vehicle");
    Test_Check(!LinkVehicleToInterior(bad, 5) && GetVehicleInterior(bad) == 0, "vehicles: interior natives fail for an invalid vehicle");

    // Params (docs: -1 until set). RepairVehicle above closed the bonnet and
    // boot, so this uses a new vehicle.
    new const fresh = CreateVehicle(411, 0.0, 0.0, 3.0, 0.0, 1, 1, -1);
    new engine, light, alarm, lock, bonnet, boot, objective;
    Test_Check(GetVehicleParamsEx(fresh, engine, light, alarm, lock, bonnet, boot, objective), "vehicles: GetVehicleParamsEx is true");
    Test_Check(engine == -1 && light == -1 && alarm == -1 && lock == -1 && bonnet == -1 && boot == -1 && objective == -1, "vehicles: params are -1 until set");
    DestroyVehicle(fresh);
    GetVehicleParamsEx(car, engine, light, alarm, lock, bonnet, boot, objective);
    // Not on the docs pages: RepairVehicle also sets the bonnet and boot params to 0 (closed).
    Test_Check(engine == -1 && bonnet == 0 && boot == 0, "vehicles: RepairVehicle closes the bonnet and boot");
    Test_Check(SetVehicleParamsEx(car, 1, 0, 1, 1, 0, 1, 0), "vehicles: SetVehicleParamsEx is true");
    GetVehicleParamsEx(car, engine, light, alarm, lock, bonnet, boot, objective);
    Test_Check(engine == 1 && light == 0 && alarm == 1 && lock == 1 && bonnet == 0 && boot == 1 && objective == 0, "vehicles: SetVehicleParamsEx -> GetVehicleParamsEx");
    SetVehicleParamsEx(car, 0, -1, -1, -1, -1, -1, -1);
    GetVehicleParamsEx(car, engine, light, alarm, lock, bonnet, boot, objective);
    Test_Check(engine == 0 && light == -1 && boot == -1, "vehicles: SetVehicleParamsEx stores -1 as unset (it doesn't mean unchanged)");
    engine = 5;
    Test_Check(!SetVehicleParamsEx(bad, 1, 1, 1, 1, 1, 1, 1) && !GetVehicleParamsEx(bad, engine, light, alarm, lock, bonnet, boot, objective) && engine == 5, "vehicles: Get/SetVehicleParamsEx are false for an invalid vehicle");

    new fl, fr, rl, rr;
    Test_Check(GetVehicleParamsCarDoors(car, fl, fr, rl, rr) && fl == -1 && fr == -1 && rl == -1 && rr == -1, "vehicles: doors are -1 until set");
    Test_Check(SetVehicleParamsCarDoors(car, 1, 0, 1, 0), "vehicles: SetVehicleParamsCarDoors is true");
    GetVehicleParamsCarDoors(car, fl, fr, rl, rr);
    Test_Check(fl == 1 && fr == 0 && rl == 1 && rr == 0, "vehicles: SetVehicleParamsCarDoors -> GetVehicleParamsCarDoors");
    Test_Check(!SetVehicleParamsCarDoors(bad, 1, 1, 1, 1) && !GetVehicleParamsCarDoors(bad, fl, fr, rl, rr), "vehicles: car door natives are false for an invalid vehicle");
    Test_Check(GetVehicleParamsCarWindows(car, fl, fr, rl, rr) && fl == -1 && fr == -1 && rl == -1 && rr == -1, "vehicles: windows are -1 until set");
    Test_Check(SetVehicleParamsCarWindows(car, 0, 1, 0, 1), "vehicles: SetVehicleParamsCarWindows is true");
    GetVehicleParamsCarWindows(car, fl, fr, rl, rr);
    Test_Check(fl == 0 && fr == 1 && rl == 0 && rr == 1, "vehicles: SetVehicleParamsCarWindows -> GetVehicleParamsCarWindows");
    Test_Check(!SetVehicleParamsCarWindows(bad, 1, 1, 1, 1) && !GetVehicleParamsCarWindows(bad, fl, fr, rl, rr), "vehicles: car window natives are false for an invalid vehicle");

    // Sirens. docs: GetVehicleParamsSirenState is -1 until set, then 0 or 1.
    Test_Check(GetVehicleParamsSirenState(car) == -1, "vehicles: siren param is -1 until set");
    Test_Check(SetVehicleParamsSirenState(car, true) && GetVehicleParamsSirenState(car) == 1, "vehicles: SetVehicleParamsSirenState(true) -> 1");
    Test_Check(SetVehicleParamsSirenState(car, false) && GetVehicleParamsSirenState(car) == 0, "vehicles: SetVehicleParamsSirenState(false) -> 0");
    Test_Check(!SetVehicleParamsSirenState(bad, true) && GetVehicleParamsSirenState(bad) == 0, "vehicles: siren param natives fail for an invalid vehicle");
    // GetVehicleSirenState follows the driver's sync, not the param: no driver, no siren.
    SetVehicleParamsSirenState(car, true);
    Test_Check(!GetVehicleSirenState(car) && !GetVehicleSirenState(bad), "vehicles: GetVehicleSirenState is false without a driver");
    Test_Check(ToggleVehicleSirenEnabled(car, true) && IsVehicleSirenEnabled(car), "vehicles: ToggleVehicleSirenEnabled(true) -> IsVehicleSirenEnabled");
    Test_Check(ToggleVehicleSirenEnabled(car, false) && !IsVehicleSirenEnabled(car), "vehicles: ToggleVehicleSirenEnabled(false) -> not enabled");
    Test_Check(!ToggleVehicleSirenEnabled(bad, true) && !IsVehicleSirenEnabled(bad), "vehicles: siren natives fail for an invalid vehicle");

    // Aircraft and trains, without a driver.
    // docs: the landing gear state from the latest driver; open.mp 1.6.7 gives
    // LANDING_GEAR_STATE_UP (1) for a vehicle that never had one.
    Test_Check(GetVehicleLandingGearState(car) == LANDING_GEAR_STATE_UP, "vehicles: GetVehicleLandingGearState without a driver is UP");
    Test_Check(GetVehicleLandingGearState(bad) == LANDING_GEAR_STATE_DOWN, "vehicles: GetVehicleLandingGearState is 0 for an invalid vehicle");
    Test_Check(GetVehicleHydraReactorAngle(bad) == 0 && GetVehicleTrainSpeed(bad) == 0.0 && GetVehicleTrainSpeed(car) == 0.0, "vehicles: Hydra/train getters are 0 for invalid or other vehicles");

    // Spawn info (docs: Get gives the spawn and colours; Set changes them for the next respawn).
    new Float:sx, Float:sy, Float:sz, Float:sa, colour1, colour2;
    Test_Check(GetVehicleSpawnInfo(car, sx, sy, sz, sa, colour1, colour2), "vehicles: GetVehicleSpawnInfo is true");
    Test_Check(sx == 100.0 && sy == 200.0 && sz == 10.0 && sa == 90.0 && colour1 == 3 && colour2 == 5, "vehicles: GetVehicleSpawnInfo gives the CreateVehicle values");
    Test_Check(GetVehicleRespawnDelay(car) == 60, "vehicles: GetVehicleRespawnDelay gives the CreateVehicle value");
    Test_Check(SetVehicleSpawnInfo(car, 411, 50.0, 60.0, 5.0, 10.0, 7, 8, 120, 3), "vehicles: SetVehicleSpawnInfo is true");
    GetVehicleSpawnInfo(car, sx, sy, sz, sa, colour1, colour2);
    Test_Check(sx == 50.0 && sy == 60.0 && sz == 5.0 && sa == 10.0 && colour1 == 7 && colour2 == 8 && GetVehicleRespawnDelay(car) == 120, "vehicles: SetVehicleSpawnInfo -> GetVehicleSpawnInfo");
    Test_Check(!SetVehicleSpawnInfo(bad, 411, 1.0, 1.0, 1.0, 1.0, 1, 1) && !GetVehicleSpawnInfo(bad, sx, sy, sz, sa, colour1, colour2), "vehicles: spawn info natives are false for an invalid vehicle");
    Test_Check(SetVehicleRespawnDelay(car, 33) && GetVehicleRespawnDelay(car) == 33, "vehicles: SetVehicleRespawnDelay -> GetVehicleRespawnDelay");
    Test_Check(!SetVehicleRespawnDelay(bad, 3) && GetVehicleRespawnDelay(bad) == 0, "vehicles: respawn delay natives fail for an invalid vehicle");

    // docs: SetVehicleToRespawn puts it back at its spawn, repaired.
    SetVehiclePos(car, 1.0, 2.0, 3.0);
    SetVehicleHealth(car, 300.0);
    Test_Check(SetVehicleToRespawn(car), "vehicles: SetVehicleToRespawn is true");
    GetVehiclePos(car, x, y, z);
    GetVehicleHealth(car, health);
    Test_Check(x == 50.0 && y == 60.0 && z == 5.0 && health == 1000.0, "vehicles: respawned at the new spawn with full health");
    Test_Check(GetVehicleInterior(car) == 3, "vehicles: SetVehicleSpawnInfo's interior is used on respawn");
    Test_Check(!SetVehicleToRespawn(bad), "vehicles: SetVehicleToRespawn is false for an invalid vehicle");

    // Occupants of an empty vehicle (docs: INVALID_PLAYER_ID when nobody).
    Test_Check(GetVehicleDriver(car) == INVALID_PLAYER_ID && GetVehicleLastDriver(car) == INVALID_PLAYER_ID, "vehicles: no driver and no last driver yet");
    Test_Check(GetVehicleDriver(bad) == INVALID_PLAYER_ID && GetVehicleLastDriver(bad) == INVALID_PLAYER_ID, "vehicles: driver getters give INVALID_PLAYER_ID for an invalid vehicle");
    Test_Check(!IsVehicleOccupied(car) && !HasVehicleBeenOccupied(car), "vehicles: a new vehicle isn't occupied and never was");
    Test_Check(!IsVehicleOccupied(bad) && !HasVehicleBeenOccupied(bad), "vehicles: occupied natives are false for an invalid vehicle");
    Test_Check(GetVehicleOccupant(car, 0) == INVALID_PLAYER_ID && GetVehicleOccupant(car, 99) == INVALID_PLAYER_ID && GetVehicleOccupant(car, -1) == INVALID_PLAYER_ID, "vehicles: empty or bad seats have no occupant");
    Test_Check(GetVehicleOccupant(bad, 0) == INVALID_PLAYER_ID && CountVehicleOccupants(car) == 0 && CountVehicleOccupants(bad) == 0, "vehicles: no occupants");
    Test_Check(GetVehicleOccupiedTick(bad) == 0 && GetVehicleRespawnTick(bad) == 0, "vehicles: tick getters are 0 for an invalid vehicle");

    // Streaming and per-player params need a real player: simulated player 0 isn't one.
    Test_Check(!IsVehicleStreamedIn(car, 0) && !IsVehicleStreamedIn(bad, 0), "vehicles: IsVehicleStreamedIn is false without a real player");
    Test_Check(!SetVehicleParamsForPlayer(car, 0, 1, 1) && !SetVehicleParamsForPlayer(bad, 0, 1, 1), "vehicles: SetVehicleParamsForPlayer is false without a real player");

    DestroyVehicle(car);
    return 1;
}

// Colours, paintjobs, components, plates, trailers and model info.
static stock PgVehicle_TestLook(const bad)
{
    new const car = CreateVehicle(411, 100.0, 200.0, 10.0, 90.0, 3, 5, -1, false);
    new colour1, colour2, colour3, colour4;

    Test_Check(GetVehicleColours(car, colour1, colour2) && colour1 == 3 && colour2 == 5, "vehicles: GetVehicleColours gives the CreateVehicle colours");
    Test_Check(ChangeVehicleColours(car, 126, 1), "vehicles: ChangeVehicleColours is true");
    GetVehicleColours(car, colour1, colour2);
    Test_Check(colour1 == 126 && colour2 == 1, "vehicles: ChangeVehicleColours -> GetVehicleColours");
    colour1 = 77;
    Test_Check(!ChangeVehicleColours(bad, 1, 1) && !GetVehicleColours(bad, colour1, colour2) && colour1 == 77, "vehicles: colour natives are false for an invalid vehicle");

    // docs: ChangeVehiclePaintjob always returns true; open.mp 1.6.7 returns false for an invalid vehicle.
    Test_Check(GetVehiclePaintjob(car) == -1, "vehicles: a new vehicle has paintjob -1 (none)");
    Test_Check(ChangeVehiclePaintjob(car, 1) && GetVehiclePaintjob(car) == 1, "vehicles: ChangeVehiclePaintjob -> GetVehiclePaintjob");
    Test_Check(ChangeVehiclePaintjob(car, 3) && GetVehiclePaintjob(car) == 3, "vehicles: paintjob 3 (remove) is stored as 3");
    Test_Check(!ChangeVehiclePaintjob(bad, 1), "vehicles: ChangeVehiclePaintjob is false for an invalid vehicle");
    Test_Check(GetVehiclePaintjob(bad) == 0, "vehicles: GetVehiclePaintjob is 0 for an invalid vehicle");

    // Components: 1010 is nitro (x10), legal on the Infernus.
    Test_Check(VehicleCanHaveComponent(411, 1010), "vehicles: VehicleCanHaveComponent(411, 1010) is true");
    Test_Check(!VehicleCanHaveComponent(411, 1000), "vehicles: VehicleCanHaveComponent(411, 1000) is false (no spoiler)");
    Test_Check(!VehicleCanHaveComponent(411, 9999) && !VehicleCanHaveComponent(9999, 1010) && !VehicleCanHaveComponent(-1, 1010), "vehicles: VehicleCanHaveComponent is false for bad IDs");
    Test_Check(GetVehicleComponentType(1010) == CARMODTYPE_NITRO && GetVehicleComponentType(1000) == CARMODTYPE_SPOILER, "vehicles: GetVehicleComponentType gives the slot");
    Test_Check(_:GetVehicleComponentType(999) == -1 && _:GetVehicleComponentType(9999) == -1, "vehicles: GetVehicleComponentType is -1 for an invalid component");
    Test_Check(GetVehicleComponentInSlot(car, CARMODTYPE_NITRO) == 0, "vehicles: an empty slot gives 0");
    Test_Check(AddVehicleComponent(car, 1010) && GetVehicleComponentInSlot(car, CARMODTYPE_NITRO) == 1010, "vehicles: AddVehicleComponent -> GetVehicleComponentInSlot");
    Test_Check(RemoveVehicleComponent(car, 1010) && GetVehicleComponentInSlot(car, CARMODTYPE_NITRO) == 0, "vehicles: RemoveVehicleComponent empties the slot");
    // docs: false only when the vehicle doesn't exist, so an illegal component is still "true".
    Test_Check(AddVehicleComponent(car, 1000), "vehicles: AddVehicleComponent is true for a component the model can't have");
    Test_Check(GetVehicleComponentInSlot(car, CARMODTYPE_SPOILER) == 0, "vehicles: ...but doesn't install it");
    Test_Check(!AddVehicleComponent(bad, 1010) && !RemoveVehicleComponent(bad, 1010), "vehicles: component natives are false for an invalid vehicle");
    Test_Check(GetVehicleComponentInSlot(bad, CARMODTYPE_NITRO) == 0 && GetVehicleComponentInSlot(car, CARMODTYPE:99) == 0, "vehicles: GetVehicleComponentInSlot is 0 for a bad vehicle or slot");

    // Number plates.
    new plate[33];
    Test_Check(SetVehicleNumberPlate(car, "TESTBENCH"), "vehicles: SetVehicleNumberPlate is true");
    Test_Check(GetVehicleNumberPlate(car, plate) && !strcmp(plate, "TESTBENCH"), "vehicles: SetVehicleNumberPlate -> GetVehicleNumberPlate");
    new short[4];
    GetVehicleNumberPlate(car, short);
    Test_Check(!strcmp(short, "TES"), "vehicles: GetVehicleNumberPlate cuts the plate to the array size");
    Test_Check(SetVehicleNumberPlate(car, "") && GetVehicleNumberPlate(car, plate) && plate[0] == EOS, "vehicles: an empty plate is kept");
    plate = "zz";
    Test_Check(!SetVehicleNumberPlate(bad, "X") && !GetVehicleNumberPlate(bad, plate) && !strcmp(plate, "zz"), "vehicles: number plate natives are false for an invalid vehicle");

    // Model data. docs: GetVehicleSeats gives the number of seats, 255 for a bad
    // model; open.mp 1.6.7 gives the passenger seats (without the driver).
    Test_Check(GetVehicleSeats(411) == 1 && GetVehicleSeats(400) == 3 && GetVehicleSeats(522) == 1, "vehicles: GetVehicleSeats counts passenger seats");
    Test_Check(GetVehicleMaxPassengers(400) == GetVehicleSeats(400), "vehicles: GetVehicleMaxPassengers is GetVehicleSeats");
    Test_Check(GetVehicleSeats(9999) == 255 && GetVehicleSeats(0) == 255, "vehicles: GetVehicleSeats is 255 for an invalid model");
    Test_Check(GetVehicleModel(car) == 411 && GetVehicleModel(bad) == 0, "vehicles: GetVehicleModel (0 for an invalid vehicle)");
    new Float:x, Float:y, Float:z;
    Test_Check(GetVehicleModelInfo(411, VEHICLE_MODEL_INFO_SIZE, x, y, z), "vehicles: GetVehicleModelInfo is true");
    Test_Check(PgVehicle_TestNear(x, 2.39) && PgVehicle_TestNear(y, 5.78) && PgVehicle_TestNear(z, 1.37), "vehicles: the Infernus is 2.39 x 5.78 x 1.37");
    Test_Check(!GetVehicleModelInfo(9999, VEHICLE_MODEL_INFO_SIZE, x, y, z) && !GetVehicleModelInfo(411, VEHICLE_MODEL_INFO:99, x, y, z), "vehicles: GetVehicleModelInfo is false for a bad model or type");

    // Random colours (docs: valid colour indexes for the model).
    Test_Check(GetRandomVehicleColourPair(411, colour1, colour2, colour3, colour4), "vehicles: GetRandomVehicleColourPair is true");
    Test_Check(0 <= colour1 <= 255 && 0 <= colour2 <= 255, "vehicles: random colours are colour indexes");
    Test_Check(GetRandomCarColPair(524, colour1, colour2, colour3, colour4) && 0 <= colour1 <= 255, "vehicles: GetRandomCarColPair is the same native");
    // The docs page doesn't say what a bad model gives; open.mp 1.6.7 still returns true.
    Test_Check(GetRandomVehicleColourPair(9999, colour1, colour2), "vehicles: GetRandomVehicleColourPair is true for a bad model");

    // docs: VehicleColourIndexToColour gives RGBA with the alpha given (default 0xFF);
    // open.mp 1.6.7 always gives alpha 0.
    Test_Check(VehicleColourIndexToColour(1) == 0xF5F5F500 && VehicleColourIndexToColour(1, 0x7F) == 0xF5F5F500, "vehicles: VehicleColourIndexToColour(1) is white with alpha 0");
    Test_Check(VehicleColourIndexToColour(3, 0xFF) == 0x84041000, "vehicles: VehicleColourIndexToColour(3) is red with alpha 0");
    Test_Check(VehicleColourIndexToColour(-1) == 0 && VehicleColourIndexToColour(256) == 0, "vehicles: VehicleColourIndexToColour is 0 for bad indexes");

    // Trailers (docs: AttachTrailerToVehicle always true; GetVehicleCab 0 without a cab).
    new const cab = CreateVehicle(403, 120.0, 200.0, 10.0, 90.0, 1, 1, -1);
    new const trailer = CreateVehicle(435, 110.0, 200.0, 10.0, 90.0, 1, 1, -1);
    Test_Check(!IsTrailerAttachedToVehicle(cab) && GetVehicleTrailer(cab) == 0, "vehicles: no trailer yet (GetVehicleTrailer 0)");
    // open.mp 1.6.7 gives INVALID_VEHICLE_ID for no cab, not 0.
    Test_Check(GetVehicleCab(trailer) == INVALID_VEHICLE_ID, "vehicles: GetVehicleCab without a cab is INVALID_VEHICLE_ID");
    Test_Check(AttachTrailerToVehicle(trailer, cab), "vehicles: AttachTrailerToVehicle is true");
    Test_Check(IsTrailerAttachedToVehicle(cab) && GetVehicleTrailer(cab) == trailer && GetVehicleCab(trailer) == cab, "vehicles: the trailer and cab know each other");
    Test_Check(DetachTrailerFromVehicle(cab), "vehicles: DetachTrailerFromVehicle is true");
    Test_Check(!IsTrailerAttachedToVehicle(cab) && GetVehicleTrailer(cab) == 0 && GetVehicleCab(trailer) == INVALID_VEHICLE_ID, "vehicles: detached");
    // open.mp 1.6.7 returns false for invalid vehicles.
    Test_Check(!AttachTrailerToVehicle(bad, cab) && !AttachTrailerToVehicle(trailer, bad), "vehicles: AttachTrailerToVehicle is false for an invalid vehicle");
    Test_Check(!DetachTrailerFromVehicle(bad) && !IsTrailerAttachedToVehicle(bad) && GetVehicleTrailer(bad) == 0 && GetVehicleCab(bad) == INVALID_VEHICLE_ID, "vehicles: trailer natives fail for an invalid vehicle");

    DestroyVehicle(trailer);
    DestroyVehicle(cab);
    DestroyVehicle(car);
    return 1;
}

// The playground API and the commands, as simulated player `player`.
static stock PgVehicle_TestCommandsRun(const player)
{
    // Creating: capped, tracked, picked, refused models.
    Test_Check(PgVehicle_GetCount(player) == 0 && PgVehicle_GetTarget(player) == INVALID_VEHICLE_ID, "vehicles: the player starts with no vehicles");
    Test_Command("vehcreate", "411 3 5", player);
    new const first = PgVehicle_GetSelected(player);
    Test_Check(IsValidVehicle(first) && GetVehicleModel(first) == 411 && PgVehicle_GetOwner(first) == player, "vehicles: /vehcreate makes and selects a vehicle");
    new Float:x, Float:y, Float:z;
    GetVehiclePos(first, x, y, z);
    Test_Check(x == 1642.0 + 3.0 && y == -2335.0 && z == 13.5, "vehicles: /vehcreate puts it 3 m east of the player");
    new colour1, colour2;
    GetVehicleColours(first, colour1, colour2);
    Test_Check(colour1 == 3 && colour2 == 5, "vehicles: /vehcreate uses the colours");
    Test_Command("vehcreate", "569", player);
    Test_Command("vehcreate", "399", player);
    Test_Command("vehcreate", "", player);
    Test_Check(PgVehicle_GetCount(player) == 1, "vehicles: /vehcreate refuses carriages, bad models and no model");
    Test_Command("vehstatic", "400", player);
    Test_Check(GetVehicleModel(PgVehicle_GetSelected(player)) == 400, "vehicles: /vehstatic makes a vehicle");
    Test_Command("vehstaticex", "538", player);
    new const train = PgVehicle_GetSelected(player);
    Test_Check(GetVehicleModel(train) == 538 && PgVehicle_GetCount(player) == 3, "vehicles: /vehstaticex makes a train");
    new const pool = PgVehicle_TestCount();
    Test_Command("vehcreate", "411", player);
    Test_Check(PgVehicle_GetCount(player) == PGVEH_MAX_PER_PLAYER && PgVehicle_TestCount() == pool, "vehicles: at most three vehicles each");
    Test_Check(PgVehicle_Create(player, 411, 0.0, 0.0, 3.0, 0.0) == INVALID_VEHICLE_ID, "vehicles: PgVehicle_Create refuses a fourth");
    Test_Check(PgVehicle_Create(-1, 411, 0.0, 0.0, 3.0, 0.0) == INVALID_VEHICLE_ID && PgVehicle_Create(MAX_PLAYERS, 411, 0.0, 0.0, 3.0, 0.0) == INVALID_VEHICLE_ID, "vehicles: PgVehicle_Create refuses bad players");
    Test_Check(PgVehicle_Get(player, -1) == INVALID_VEHICLE_ID && PgVehicle_Get(player, PGVEH_MAX_PER_PLAYER) == INVALID_VEHICLE_ID && PgVehicle_Get(-1, 0) == INVALID_VEHICLE_ID, "vehicles: bad slots and players give INVALID_VEHICLE_ID");
    Test_Check(PgVehicle_GetOwner(INVALID_VEHICLE_ID) == INVALID_PLAYER_ID && PgVehicle_GetOwner(0) == INVALID_PLAYER_ID, "vehicles: invalid vehicles have no owner");

    // Destroying the selected one (the train, with its carriages).
    Test_Command("vehdestroy", "", player);
    Test_Check(!IsValidVehicle(train) && PgVehicle_GetCount(player) == 2, "vehicles: /vehdestroy destroys the selected vehicle (the train)");
    Test_Check(PgVehicle_TestCount() == pool - 4, "vehicles: ...and its carriages");
    Test_Check(PgVehicle_GetTarget(player) == INVALID_VEHICLE_ID, "vehicles: nothing is selected after that");

    // Selecting: only vehicles the player may use.
    Test_Command("vehselect", "", player);
    Test_Command("vehselect", "abc", player);
    Test_Check(PgVehicle_GetSelected(player) == INVALID_VEHICLE_ID, "vehicles: /vehselect needs an ID");
    new const foreign = CreateVehicle(411, 0.0, 0.0, 3.0, 0.0, 1, 1, -1);
    new id[12];
    valstr(id, foreign);
    Test_Command("vehselect", id, player);
    Test_Check(PgVehicle_GetSelected(player) == INVALID_VEHICLE_ID && !PgVehicle_CanUse(player, foreign), "vehicles: /vehselect refuses someone else's vehicle");
    Test_Command("vehdestroy", id, player);
    Test_Check(IsValidVehicle(foreign), "vehicles: /vehdestroy refuses someone else's vehicle");
    DestroyVehicle(foreign);
    valstr(id, first);
    Test_Command("vehselect", id, player);
    Test_Check(PgVehicle_GetSelected(player) == first && PgVehicle_GetTarget(player) == first, "vehicles: /vehselect picks your vehicle");
    Test_Check(PgVehicle_CanUse(player, first) && !PgVehicle_CanUse(player + 1, first) && !PgVehicle_CanUse(-1, first), "vehicles: only the owner can use it");

    // State commands act on the target.
    Test_Command("vehhealth", "750", player);
    new Float:health;
    GetVehicleHealth(first, health);
    Test_Check(health == 750.0, "vehicles: /vehhealth sets the health");
    Test_Command("vehhealth", "abc", player);
    GetVehicleHealth(first, health);
    Test_Check(health == 750.0, "vehicles: /vehhealth ignores a non-number");
    Test_Command("vehpos", "10 20 30", player);
    GetVehiclePos(first, x, y, z);
    Test_Check(x == 10.0 && y == 20.0 && z == 30.0, "vehicles: /vehpos x y z");
    Test_Command("vehpos", "here", player);
    GetVehiclePos(first, x, y, z);
    Test_Check(x == 1645.0 && y == -2335.0, "vehicles: /vehpos here");
    Test_Command("vehangle", "180", player);
    new Float:angle;
    GetVehicleZAngle(first, angle);
    Test_Check(PgVehicle_TestNear(angle, 180.0), "vehicles: /vehangle");
    Test_Command("vehvw", "4", player);
    Test_Command("vehint", "2", player);
    Test_Check(GetVehicleVirtualWorld(first) == 4 && GetVehicleInterior(first) == 2, "vehicles: /vehvw and /vehint");
    Test_Command("vehvw", "0", player);
    Test_Command("vehint", "0", player);
    Test_Command("vehparams", "1", player);
    new engine, lights, alarm, doors, bonnet, boot, objective;
    GetVehicleParamsEx(first, engine, lights, alarm, doors, bonnet, boot, objective);
    Test_Check(engine == 1 && lights == -1, "vehicles: /vehparams 1 starts the engine only");
    Test_Command("vehparams", "-1 1 0 1", player);
    GetVehicleParamsEx(first, engine, lights, alarm, doors, bonnet, boot, objective);
    Test_Check(engine == 1 && lights == 1 && alarm == 0 && doors == 1 && bonnet == -1, "vehicles: /vehparams -1 keeps a value");
    Test_Command("vehdoors", "1 -1 1", player);
    new fl, fr, rl, rr;
    GetVehicleParamsCarDoors(first, fl, fr, rl, rr);
    Test_Check(fl == 1 && fr == -1 && rl == 1 && rr == -1, "vehicles: /vehdoors");
    Test_Command("vehwindows", "0 0", player);
    GetVehicleParamsCarWindows(first, fl, fr, rl, rr);
    Test_Check(fl == 0 && fr == 0 && rl == -1, "vehicles: /vehwindows");
    Test_Command("vehsiren", "1", player);
    Test_Check(GetVehicleParamsSirenState(first) == 1, "vehicles: /vehsiren 1");
    Test_Command("vehsiren", "2", player);
    Test_Check(GetVehicleParamsSirenState(first) == 1, "vehicles: /vehsiren refuses 2");
    Test_Command("vehsirenfit", "1", player);
    Test_Check(IsVehicleSirenEnabled(first), "vehicles: /vehsirenfit 1");
    Test_Command("vehdamage", "1 2 3 4", player);
    new VEHICLE_PANEL_STATUS:panels, VEHICLE_DOOR_STATUS:door_damage, VEHICLE_LIGHT_STATUS:light_damage, VEHICLE_TYRE_STATUS:tyres;
    GetVehicleDamageStatus(first, panels, door_damage, light_damage, tyres);
    Test_Check(_:panels == 1 && _:door_damage == 2 && _:light_damage == 3 && _:tyres == 4, "vehicles: /vehdamage");
    Test_Command("vehrepair", "", player);
    GetVehicleDamageStatus(first, panels, door_damage, light_damage, tyres);
    GetVehicleHealth(first, health);
    Test_Check(_:panels == 0 && _:tyres == 0 && health == 1000.0, "vehicles: /vehrepair");

    // Look commands.
    Test_Command("vehcolour", "6 7", player);
    GetVehicleColours(first, colour1, colour2);
    Test_Check(colour1 == 6 && colour2 == 7, "vehicles: /vehcolour");
    Test_Command("vehpaintjob", "2", player);
    Test_Check(GetVehiclePaintjob(first) == 2, "vehicles: /vehpaintjob");
    Test_Command("vehpaintjob", "4", player);
    Test_Check(GetVehiclePaintjob(first) == 2, "vehicles: /vehpaintjob refuses 4");
    Test_Command("vehcomp", "add 1010", player);
    Test_Check(GetVehicleComponentInSlot(first, CARMODTYPE_NITRO) == 1010, "vehicles: /vehcomp add");
    Test_Command("vehcomp", "add 1000", player);
    Test_Check(GetVehicleComponentInSlot(first, CARMODTYPE_SPOILER) == 0, "vehicles: /vehcomp refuses an illegal component");
    Test_Command("vehcomp", "remove 1010", player);
    Test_Check(GetVehicleComponentInSlot(first, CARMODTYPE_NITRO) == 0, "vehicles: /vehcomp remove");
    Test_Command("vehplate", "BENCH 1", player);
    new plate[33];
    GetVehicleNumberPlate(first, plate);
    Test_Check(!strcmp(plate, "BENCH 1"), "vehicles: /vehplate");
    Test_Command("vehplate", "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789", player);
    GetVehicleNumberPlate(first, plate);
    Test_Check(!strcmp(plate, "BENCH 1"), "vehicles: /vehplate refuses more than 32 characters");

    // Info commands.
    Test_Command("vehrespawndelay", "45", player);
    Test_Check(GetVehicleRespawnDelay(first) == 45, "vehicles: /vehrespawndelay");
    Test_Command("vehspawninfo", "415 1 2", player);
    new Float:sa;
    GetVehicleSpawnInfo(first, x, y, z, sa, colour1, colour2);
    Test_Check(x == 1645.0 && y == -2335.0 && colour1 == 1 && colour2 == 2, "vehicles: /vehspawninfo sets the spawn where the player is");
    Test_Command("vehrespawn", "", player);
    Test_Check(GetVehicleModel(first) == 415, "vehicles: /vehspawninfo's model is used on /vehrespawn");
    Test_Command("vehspawninfo", "9999", player);
    Test_Command("vehspawninfo", "538", player);
    Test_Command("vehrespawn", "", player);
    Test_Check(GetVehicleModel(first) == 415, "vehicles: /vehspawninfo refuses bad models and trains");

    // Trailer between two of the player's vehicles.
    new const second = PgVehicle_Get(player, 1) != first ? PgVehicle_Get(player, 1) : PgVehicle_Get(player, 0);
    new text[24];
    format(text, sizeof(text), "attach %d", second);
    Test_Command("vehtrailer", text, player);
    Test_Check(GetVehicleTrailer(first) == second, "vehicles: /vehtrailer attach");
    Test_Command("vehtrailer", "detach", player);
    Test_Check(GetVehicleTrailer(first) == 0, "vehicles: /vehtrailer detach");
    format(text, sizeof(text), "attach %d", first);
    Test_Command("vehtrailer", text, player);
    Test_Check(GetVehicleTrailer(first) == 0, "vehicles: /vehtrailer refuses the vehicle itself");

    // The two global switches need "confirm" (they can't be undone), so the
    // tests never turn them on.
    Test_Command("vehmanualengine", "", player);
    Test_Command("vehfriendlyfire", "yes", player);

    // /vehcleanup and OnPlaygroundCleanup destroy only playground vehicles.
    Test_Command("vehcleanup", "", player);
    Test_Check(PgVehicle_GetCount(player) == 0 && !IsValidVehicle(first) && !IsValidVehicle(second), "vehicles: /vehcleanup destroys them all");
    PgVehicle_Create(player, 411, 0.0, 0.0, 3.0, 0.0);
    new const third = PgVehicle_GetSelected(player);
    pawn_call_public("OnPlaygroundCleanup", "d", player);
    Test_Check(PgVehicle_GetCount(player) == 0 && !IsValidVehicle(third), "vehicles: /cleanup destroys them");
    PgVehicle_Create(player, 411, 0.0, 0.0, 3.0, 0.0);
    new const fourth = PgVehicle_GetSelected(player);
    pawn_call_public("OnPlayerDisconnect", "dd", player, 1);
    Test_Check(PgVehicle_GetCount(player) == 0 && !IsValidVehicle(fourth), "vehicles: leaving destroys them");

    // /spawnvehicles vehicles can be picked, and survive /vehcleanup.
    World_CreateVehicles(player);
    new const world_car = World_GetVehicle(player, WORLD_VEHICLE_CAR);
    valstr(id, world_car);
    Test_Command("vehselect", id, player);
    Test_Check(PgVehicle_GetTarget(player) == world_car, "vehicles: a /spawnvehicles vehicle can be picked");
    Test_Command("vehdestroy", "", player);
    Test_Command("vehcleanup", "", player);
    Test_Check(IsValidVehicle(world_car), "vehicles: /vehdestroy and /vehcleanup leave /spawnvehicles vehicles alone");
    World_DestroyVehicles(player);
    Test_Check(PgVehicle_GetTarget(player) == INVALID_VEHICLE_ID, "vehicles: a destroyed vehicle is no longer the target");
    return 1;
}

#include <pp_hooks>
hook OnTestBench()
{
    new const bad = PgVehicle_TestFreeId();
    PgVehicle_TestPool();
    PgVehicle_TestState(bad);
    PgVehicle_TestLook(bad);
    PgVehicle_TestState(INVALID_VEHICLE_ID);
    PgVehicle_TestLook(INVALID_VEHICLE_ID);

    new const player = PGVEH_TEST_PLAYER;
    Test_ResetPlayer(player);
    PgVehicle_TestCommandsRun(player);

    // Every command: open to everyone, survives random input (with a vehicle to act on).
    for (new i; i < sizeof(PgVehicle_TestCommands); i++)
    {
        Test_CheckCommand(PgVehicle_TestCommands[i], ADMIN_LEVEL_NONE);
        PgVehicle_TestEnsureTarget(player);
        Test_FuzzCommand(PgVehicle_TestCommands[i], 50, player);
    }
    Test_CheckCommand("vehcolor", ADMIN_LEVEL_NONE);
    Test_CheckCommand("vehrandcolor", ADMIN_LEVEL_NONE);
    Test_CheckCommand("vehcolorhex", ADMIN_LEVEL_NONE);
    // Without a vehicle, too.
    PgVehicle_DestroyAll(player);
    for (new i; i < sizeof(PgVehicle_TestCommands); i++)
    {
        Test_FuzzCommand(PgVehicle_TestCommands[i], 10, player);
    }
    PgVehicle_DestroyAll(player);
    Test_Check(PgVehicle_GetCount(player) == 0, "vehicles: fuzzing left no vehicles behind");
    Test_ResetPlayer(player);
    Test_Connected[player] = false;

    Test_BeginAsync();
    pawn_call_public("PgVehicle_TestDriver", "");
    return 0;
}

// The natives that need someone in the vehicle: an NPC in a Hydra.
forward PgVehicle_TestDriver();
public PgVehicle_TestDriver()
{
    new const player = PGVEH_TEST_DRIVER_PLAYER;
    Test_ResetPlayer(player);

    new const hydra = CreateVehicle(520, 1700.0, -2400.0, 13.5, 0.0, 1, 1, -1);
    new const npcid = NPC_Create("PgVehDriver");
    Test_Check(IsValidVehicle(hydra) && NPC_IsValid(npcid), "vehicles: driver test has a Hydra and an NPC");
    if (!IsValidVehicle(hydra) || !NPC_IsValid(npcid))
    {
        DestroyVehicle(hydra);
        if (NPC_IsValid(npcid)) NPC_Destroy(npcid);
        Test_Connected[player] = false;
        Test_EndAsync();
        return 0;
    }
    NPC_Spawn(npcid);
    NPC_PutInVehicle(npcid, hydra, 0);
    wait_ms(50);

    // docs: the driver's player ID; occupied now and ever.
    Test_Check(GetVehicleDriver(hydra) == npcid && GetVehicleLastDriver(hydra) == npcid, "vehicles: GetVehicleDriver/LastDriver give the NPC");
    Test_Check(GetVehicleOccupant(hydra, 0) == npcid && GetVehicleOccupant(hydra, 1) == INVALID_PLAYER_ID && CountVehicleOccupants(hydra) == 1, "vehicles: GetVehicleOccupant and CountVehicleOccupants see the driver");
    Test_Check(IsVehicleOccupied(hydra) && HasVehicleBeenOccupied(hydra), "vehicles: IsVehicleOccupied and HasVehicleBeenOccupied are true");
    // docs: occupied tick in milliseconds (here: about 50 ms since the NPC got in).
    new const occupied = GetVehicleOccupiedTick(hydra);
    Test_Check(0 < occupied < 2000, "vehicles: GetVehicleOccupiedTick counts the ms since it was occupied");
    Test_Check(GetVehicleRespawnTick(hydra) >= occupied, "vehicles: GetVehicleRespawnTick counts the ms since it spawned");
    Test_Check(IsVehicleStreamedIn(hydra, npcid), "vehicles: IsVehicleStreamedIn is true for the NPC in it");
    // docs: SetVehicleParamsForPlayer is true for a real player and vehicle.
    Test_Check(SetVehicleParamsForPlayer(hydra, npcid, 0, 0), "vehicles: SetVehicleParamsForPlayer is true for a real player");
    // docs: the Hydra reactor angle is 5000 until it changes.
    Test_Check(GetVehicleHydraReactorAngle(hydra) == 5000 && GetPlayerHydraReactorAngle(npcid) == 5000, "vehicles: Hydra reactor angle starts at 5000");
    Test_Check(GetVehicleLandingGearState(hydra) == LANDING_GEAR_STATE_DOWN && GetPlayerLandingGearState(npcid) == LANDING_GEAR_STATE_DOWN, "vehicles: the landing gear is down");
    Test_Check(!GetPlayerSirenState(npcid) && !GetVehicleSirenState(hydra), "vehicles: no siren in a Hydra");
    // docs: the speed of the player's train. In a Hydra, open.mp 1.6.7 gives the
    // reactor angle's bits instead (the driver sync keeps both in one field):
    // 5000 comes back as the float whose bits are 0x1388.
    Test_Check(_:GetPlayerTrainSpeed(npcid) == 5000 && _:GetVehicleTrainSpeed(hydra) == 5000, "vehicles: train speed in a Hydra is the reactor angle's bits");
    Test_Check(!IsPlayerInModShop(npcid), "vehicles: IsPlayerInModShop is false for the NPC");
    // Simulated players aren't real players: the player natives fail for them.
    Test_Check(!IsPlayerInModShop(player) && !GetPlayerSirenState(player) && GetPlayerLandingGearState(player) == LANDING_GEAR_STATE_DOWN, "vehicles: player vehicle natives fail for a simulated player");
    Test_Check(GetPlayerHydraReactorAngle(INVALID_PLAYER_ID) == 0 && GetPlayerTrainSpeed(INVALID_PLAYER_ID) == 0.0 && !GetPlayerSirenState(-1), "vehicles: player vehicle natives fail for invalid players");

    // Someone else's vehicle can't be picked; the info commands still run.
    PgVehicle_Select(player, hydra);
    Test_Check(PgVehicle_GetTarget(player) == INVALID_VEHICLE_ID, "vehicles: someone else's Hydra can't be picked");
    Test_Command("vehplayerstate", "", player);
    new text[12];
    valstr(text, npcid);
    Test_Command("vehplayerstate", text, player);

    NPC_RemoveFromVehicle(npcid);
    wait_ms(50);
    Test_Check(GetVehicleDriver(hydra) == INVALID_PLAYER_ID && GetVehicleLastDriver(hydra) == npcid, "vehicles: after the NPC got out, it's the last driver");
    Test_Check(!IsVehicleOccupied(hydra) && HasVehicleBeenOccupied(hydra) && CountVehicleOccupants(hydra) == 0, "vehicles: empty now, but it was occupied");

    NPC_Destroy(npcid);
    DestroyVehicle(hydra);
    Test_ResetPlayer(player);
    Test_Connected[player] = false;
    Test_EndAsync();
    return 1;
}
