/*
    !        neufox's OMP Test Bench: Autotest API
    *        Created by itsneufox

    ?        Description:
             A self-test of NPCs, vehicles, objects and actors. It makes one of
             each, then runs seven stages half a second apart (NPCs need a
             server tick to catch up): putting the NPC in a vehicle as driver
             and passenger, moving and rotating the vehicle, removing the NPC
             and making it shoot the vehicle, the object and the actor.

             Each check prints [AUTO-TEST] ... PASS/FAIL. When it's done,
             OnAutotestFinished(passed, failed) is called. CI runs it too.
*/
// ==============================================================================================================================================================
// Settings
// ==============================================================================================================================================================
#define AUTOTEST_STAGE_DELAY        (500)   // milliseconds between stages
#define AUTOTEST_X                  (2490.0)
#define AUTOTEST_Y                  (-1680.0)
#define AUTOTEST_Z                  (13.5)

// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
static Autotest_NPC = INVALID_NPC_ID;
static Autotest_Vehicle = INVALID_VEHICLE_ID;
static Autotest_Object = INVALID_OBJECT_ID;
static Autotest_Actor = INVALID_ACTOR_ID;
static Autotest_Stage;
static Autotest_Timer = INVALID_TIMER;
static Autotest_Passed, Autotest_Failed;
static bool:Autotest_Running;

// ==============================================================================================================================================================
// Getters
// ==============================================================================================================================================================
stock bool:Autotest_IsRunning()
{
    return Autotest_Running;
}

stock Autotest_GetPassed()
{
    return Autotest_Passed;
}

stock Autotest_GetFailed()
{
    return Autotest_Failed;
}

stock Autotest_GetNPC()
{
    return Autotest_NPC;
}

// ==============================================================================================================================================================
// Running
// ==============================================================================================================================================================
static stock Autotest_Check(const label[], const bool:passed)
{
    printf("[AUTO-TEST] %s: %s", label, passed ? ("PASS") : ("FAIL"));
    if (passed)
    {
        Autotest_Passed++;
    }
    else
    {
        Autotest_Failed++;
    }
    return 1;
}

static stock Autotest_Next(const stage)
{
    Autotest_Stage = stage;
    Autotest_Timer = SetTimer("Autotest_RunStage", AUTOTEST_STAGE_DELAY, false);
    return 1;
}

// Starts the test. Returns false if it's already running.
stock bool:Autotest_Start()
{
    if (Autotest_Running)
    {
        return false;
    }
    Autotest_Running = true;
    Autotest_Passed = 0;
    Autotest_Failed = 0;
    Autotest_Stage = 0;
    Autotest_Timer = SetTimer("Autotest_RunStage", 100, false);
    return true;
}

// Destroys everything the test made.
stock Autotest_Cleanup()
{
    if (Autotest_Timer != INVALID_TIMER)
    {
        KillTimer(Autotest_Timer);
        Autotest_Timer = INVALID_TIMER;
    }
    if (Autotest_NPC != INVALID_NPC_ID && NPC_IsValid(Autotest_NPC))
    {
        NPC_Destroy(Autotest_NPC);
    }
    if (Autotest_Vehicle != INVALID_VEHICLE_ID)
    {
        DestroyVehicle(Autotest_Vehicle);
    }
    if (Autotest_Object != INVALID_OBJECT_ID)
    {
        DestroyObject(Autotest_Object);
    }
    if (Autotest_Actor != INVALID_ACTOR_ID)
    {
        DestroyActor(Autotest_Actor);
    }
    Autotest_NPC = INVALID_NPC_ID;
    Autotest_Vehicle = INVALID_VEHICLE_ID;
    Autotest_Object = INVALID_OBJECT_ID;
    Autotest_Actor = INVALID_ACTOR_ID;
    return 1;
}

static stock Autotest_Finish()
{
    printf("[AUTO-TEST] Finished: %d passed, %d failed.", Autotest_Passed, Autotest_Failed);
    Autotest_Timer = INVALID_TIMER;
    Autotest_Cleanup();
    Autotest_Running = false;
    pawn_call_public("OnAutotestFinished", "dd", Autotest_Passed, Autotest_Failed);
    return 1;
}

forward Autotest_RunStage();
public Autotest_RunStage()
{
    Autotest_Timer = INVALID_TIMER;

    if (Autotest_Stage == 0)
    {
        Autotest_Vehicle = CreateVehicle(411, AUTOTEST_X, AUTOTEST_Y, AUTOTEST_Z, 0.0, 1, 1, -1, false);
        Autotest_Object = CreateObject(1271, AUTOTEST_X + 8.0, AUTOTEST_Y, AUTOTEST_Z, 0.0, 0.0, 0.0);
        Autotest_Actor = CreateActor(0, AUTOTEST_X + 12.0, AUTOTEST_Y, AUTOTEST_Z, 0.0);

        // NPC_Create returns INVALID_PLAYER_ID (not INVALID_NPC_ID) when the server is full.
        new const npcid = NPC_Create("AutoTestNPC");
        Autotest_NPC = NPC_IsValid(npcid) ? npcid : INVALID_NPC_ID;
        if (Autotest_NPC != INVALID_NPC_ID)
        {
            NPC_Spawn(Autotest_NPC);
            NPC_SetPos(Autotest_NPC, AUTOTEST_X + 3.0, AUTOTEST_Y, AUTOTEST_Z);
        }

        new const bool:npc_ok = Autotest_NPC != INVALID_NPC_ID;
        new const bool:vehicle_ok = IsValidVehicle(Autotest_Vehicle);
        Autotest_Check("Setup NPC created", npc_ok);
        Autotest_Check("Setup vehicle created", vehicle_ok);
        Autotest_Check("Setup object created", IsValidObject(Autotest_Object));
        Autotest_Check("Setup actor created", IsValidActor(Autotest_Actor));

        if (!npc_ok || !vehicle_ok)
        {
            return Autotest_Finish();
        }

        Autotest_Check("NPC_PutInVehicle driver", NPC_PutInVehicle(Autotest_NPC, Autotest_Vehicle, 0));
        return Autotest_Next(1);
    }

    if (!NPC_IsValid(Autotest_NPC) || !IsValidVehicle(Autotest_Vehicle))
    {
        Autotest_Check("Test NPC and vehicle still exist", false);
        return Autotest_Finish();
    }

    switch (Autotest_Stage)
    {
        case 1:
        {
            Autotest_Check("NPC in vehicle before NPC_SetVehiclePos", NPC_GetVehicle(Autotest_NPC) == Autotest_Vehicle);
            NPC_SetVehiclePos(Autotest_NPC, AUTOTEST_X + 8.0, AUTOTEST_Y, AUTOTEST_Z);
            Autotest_Check("NPC still in vehicle after NPC_SetVehiclePos", NPC_GetVehicle(Autotest_NPC) == Autotest_Vehicle);

            new Float:x, Float:y, Float:z;
            NPC_GetPos(Autotest_NPC, x, y, z);
            printf("[AUTO-TEST] NPC position after NPC_SetVehiclePos: %.2f, %.2f, %.2f", x, y, z);
            return Autotest_Next(2);
        }
        case 2:
        {
            NPC_SetVehicleRot(Autotest_NPC, float(random(360)), float(random(360)), float(random(360)));
            new Float:rx, Float:ry, Float:rz;
            NPC_GetRot(Autotest_NPC, rx, ry, rz);
            printf("[AUTO-TEST] NPC rotation after NPC_SetVehicleRot: %.2f, %.2f, %.2f", rx, ry, rz);
            return Autotest_Next(3);
        }
        case 3:
        {
            NPC_SetPos(Autotest_NPC, AUTOTEST_X + 15.0, AUTOTEST_Y, AUTOTEST_Z);
            Autotest_Check("NPC leaves the vehicle after NPC_SetPos", NPC_GetVehicle(Autotest_NPC) == INVALID_VEHICLE_ID);
            Autotest_Check("NPC_PutInVehicle passenger", NPC_PutInVehicle(Autotest_NPC, Autotest_Vehicle, 1));
            Autotest_Check("NPC in passenger seat 1", NPC_GetVehicleSeat(Autotest_NPC) == 1);
            return Autotest_Next(4);
        }
        case 4:
        {
            NPC_SetVehiclePos(Autotest_NPC, AUTOTEST_X + 22.0, AUTOTEST_Y, AUTOTEST_Z);
            Autotest_Check("Passenger still in vehicle after NPC_SetVehiclePos", NPC_GetVehicle(Autotest_NPC) == Autotest_Vehicle);
            return Autotest_Next(5);
        }
        case 5:
        {
            new Float:vx, Float:vy, Float:vz;
            GetVehiclePos(Autotest_Vehicle, vx, vy, vz);
            Autotest_Check("NPC_RemoveFromVehicle", NPC_RemoveFromVehicle(Autotest_NPC));
            Autotest_Check("NPC not in a vehicle after NPC_RemoveFromVehicle", NPC_GetVehicle(Autotest_NPC) == INVALID_VEHICLE_ID);

            new Float:x, Float:y, Float:z;
            NPC_GetPos(Autotest_NPC, x, y, z);
            new const Float:distance_squared = (x - vx) * (x - vx) + (y - vy) * (y - vy) + (z - vz) * (z - vz);
            Autotest_Check("NPC is moved away from the vehicle after NPC_RemoveFromVehicle", distance_squared > 0.25);
            return Autotest_Next(6);
        }
        case 6:
        {
            NPC_SetWeapon(Autotest_NPC, WEAPON_M4);

            new Float:x, Float:y, Float:z;
            GetVehiclePos(Autotest_Vehicle, x, y, z);
            Autotest_Check("NPC_Shoot vehicle", bool:NPC_Shoot(Autotest_NPC, WEAPON_M4, Autotest_Vehicle, BULLET_HIT_TYPE_VEHICLE, x, y, z, 0.0, 0.0, 0.0, true, NPC_ENTITY_CHECK_ALL));

            GetObjectPos(Autotest_Object, x, y, z);
            Autotest_Check("NPC_Shoot object", bool:NPC_Shoot(Autotest_NPC, WEAPON_M4, Autotest_Object, BULLET_HIT_TYPE_OBJECT, x, y, z, 0.0, 0.0, 0.0, true, NPC_ENTITY_CHECK_ALL));

            GetActorPos(Autotest_Actor, x, y, z);
            Autotest_Check("NPC_Shoot actor (as player hit type)", bool:NPC_Shoot(Autotest_NPC, WEAPON_M4, Autotest_Actor, BULLET_HIT_TYPE_PLAYER, x, y, z, 0.0, 0.0, 0.0, true, NPC_ENTITY_CHECK_ALL));
            return Autotest_Finish();
        }
    }
    return 1;
}
