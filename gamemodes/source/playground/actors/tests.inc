/*
    !        neufox's OMP Test Bench: Actors Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every actor native against its open.mp docs page, on
             real actors. Where open.mp 1.6.7 does something else, the test
             checks what it really does and says so in a comment.

             IsActorStreamedIn needs a real player, so PgActor_TestStreaming
             puts an NPC next to an actor on its own "thread" until the
             streamer has run once (at most 1.2 s).

             Commands run as simulated player 7; only actors made here are
             destroyed.
*/
#define PGACTOR_TEST_PLAYER         (7)

static const PgActor_TestCommands[][] =
{
    "actorcreate", "actorselect", "actorlist", "actorpos", "actorangle", "actorhealth",
    "actorinvulnerable", "actorskin", "actorvw", "actoranim", "actorclearanim", "actorinfo", "actorhelp",
    // These two destroy actors, so they're fuzzed last.
    "actordestroy", "actorcleanup"
};

static stock bool:PgActor_TestNear(const Float:value, const Float:expected, const Float:tolerance = 0.01)
{
    return floatabs(value - expected) <= tolerance;
}

// An actor ID inside the pool range that no actor has right now.
static stock PgActor_TestFreeId()
{
    for (new actorid = MAX_ACTORS - 1; actorid >= 0; actorid--)
    {
        if (!IsValidActor(actorid))
        {
            return actorid;
        }
    }
    return INVALID_ACTOR_ID;
}

static stock PgActor_TestCount()
{
    new actors[MAX_ACTORS];
    return GetActors(actors);
}

// Gives the player a playground actor to point commands at, if they have none.
static stock PgActor_TestEnsureSelected(const playerid)
{
    if (PgActor_GetSelected(playerid) == INVALID_ACTOR_ID)
    {
        if (PgActor_GetCount(playerid) >= PGACTOR_MAX_PER_PLAYER)
        {
            PgActor_DestroyAll(playerid);
        }
        PgActor_Create(playerid, 0, 1650.0, -2335.0, 13.5, 0.0);
    }
    return PgActor_GetSelected(playerid);
}

// Every actor native on a real actor, and on `bad` (an ID with no actor).
static stock PgActor_TestNatives(const bad)
{
    new const before = PgActor_TestCount();

    // docs: CreateActor returns the actor ID (they start at 0).
    new const actorid = CreateActor(7, 10.0, 20.0, 3.0, 45.0);
    Test_Check(0 <= actorid < MAX_ACTORS && IsValidActor(actorid), "actors: CreateActor returns a valid ID");
    Test_Check(PgActor_TestCount() == before + 1, "actors: GetActors counts the new actor");
    Test_Check(!IsValidActor(bad) && !IsValidActor(INVALID_ACTOR_ID) && !IsValidActor(-1), "actors: IsValidActor is false for invalid IDs");

    // docs: GetActors returns the number of actors stored in the array.
    new actors[MAX_ACTORS];
    new const count = GetActors(actors);
    new bool:found;
    for (new i; i < count; i++)
    {
        if (actors[i] == actorid) found = true;
    }
    Test_Check(found, "actors: GetActors lists the new actor");
    new const second = CreateActor(0, 0.0, 0.0, 3.0, 0.0);
    new const third = CreateActor(0, 0.0, 0.0, 3.0, 0.0);
    new small[3] = { -7, -7, -7 };
    new const small_count = GetActors(small, 1);
    Test_Check(IsValidActor(small[0]) && small[1] == -7 && small[2] == -7, "actors: GetActors writes no more than size");
    // docs: the number stored; open.mp 1.6.7 returns size + 1 when there are more actors than fit.
    Test_Check(small_count == 2, "actors: GetActors returns size + 1 when the array is too small");
    if (small_count != 1)
    {
        printf("[TEST] note: GetActors(array, 1) returned %d with %d actors (docs: the number stored)", small_count, count + 2);
    }
    DestroyActor(second);
    DestroyActor(third);

    // Position (docs: true, or false when the actor doesn't exist).
    new Float:x, Float:y, Float:z;
    Test_Check(GetActorPos(actorid, x, y, z) && x == 10.0 && y == 20.0 && z == 3.0, "actors: GetActorPos gives the CreateActor position");
    Test_Check(SetActorPos(actorid, 1.0, 2.0, 3.5), "actors: SetActorPos is true");
    GetActorPos(actorid, x, y, z);
    Test_Check(x == 1.0 && y == 2.0 && z == 3.5, "actors: SetActorPos -> GetActorPos");
    x = 5.0;
    Test_Check(!SetActorPos(bad, 1.0, 1.0, 1.0) && !GetActorPos(bad, x, y, z) && x == 5.0, "actors: Get/SetActorPos are false for an invalid actor");

    // Facing angle.
    new Float:angle;
    Test_Check(GetActorFacingAngle(actorid, angle) && PgActor_TestNear(angle, 45.0), "actors: GetActorFacingAngle gives the CreateActor angle");
    Test_Check(SetActorFacingAngle(actorid, 90.0) && GetActorFacingAngle(actorid, angle) && PgActor_TestNear(angle, 90.0), "actors: SetActorFacingAngle -> GetActorFacingAngle");
    // Not on the docs page: angles are wrapped into 0-360.
    SetActorFacingAngle(actorid, 400.0);
    GetActorFacingAngle(actorid, angle);
    Test_Check(PgActor_TestNear(angle, 40.0), "actors: SetActorFacingAngle wraps 400 to 40");
    Test_Check(!SetActorFacingAngle(bad, 1.0) && !GetActorFacingAngle(bad, angle), "actors: Get/SetActorFacingAngle are false for an invalid actor");

    // Health.
    new Float:health;
    Test_Check(GetActorHealth(actorid, health) && health == 100.0, "actors: a new actor has 100 health");
    Test_Check(SetActorHealth(actorid, 42.5) && GetActorHealth(actorid, health) && health == 42.5, "actors: SetActorHealth -> GetActorHealth");
    health = 3.0;
    Test_Check(!SetActorHealth(bad, 1.0) && !GetActorHealth(bad, health) && health == 3.0, "actors: Get/SetActorHealth are false for an invalid actor");

    // docs: actors are invulnerable by default.
    Test_Check(IsActorInvulnerable(actorid), "actors: a new actor is invulnerable");
    Test_Check(SetActorInvulnerable(actorid, false) && !IsActorInvulnerable(actorid), "actors: SetActorInvulnerable(false)");
    Test_Check(SetActorInvulnerable(actorid) && IsActorInvulnerable(actorid), "actors: SetActorInvulnerable() defaults to true");
    Test_Check(!SetActorInvulnerable(bad) && !IsActorInvulnerable(bad), "actors: invulnerable natives are false for an invalid actor");

    // Skin.
    Test_Check(GetActorSkin(actorid) == 7, "actors: GetActorSkin gives the CreateActor skin");
    Test_Check(SetActorSkin(actorid, 250) && GetActorSkin(actorid) == 250, "actors: SetActorSkin -> GetActorSkin");
    Test_Check(!SetActorSkin(bad, 1) && GetActorSkin(bad) == 0, "actors: skin natives fail for an invalid actor");

    // docs: virtual world 0 by default, and 0 for an actor that doesn't exist.
    Test_Check(GetActorVirtualWorld(actorid) == 0, "actors: a new actor is in world 0");
    Test_Check(SetActorVirtualWorld(actorid, 9) && GetActorVirtualWorld(actorid) == 9, "actors: SetActorVirtualWorld -> GetActorVirtualWorld");
    Test_Check(!SetActorVirtualWorld(bad, 1) && GetActorVirtualWorld(bad) == 0, "actors: virtual world natives fail for an invalid actor");

    // Animations.
    new library[32], name[32], Float:delta, bool:loop, bool:lock_x, bool:lock_y, bool:freeze, time;
    Test_Check(GetActorAnimation(actorid, library, sizeof(library), name, sizeof(name), delta, loop, lock_x, lock_y, freeze, time), "actors: GetActorAnimation is true");
    Test_Check(library[0] == EOS && name[0] == EOS, "actors: a new actor has no animation");
    Test_Check(ApplyActorAnimation(actorid, "DANCING", "dnce_M_b", 4.1, true, true, false, true, 1500), "actors: ApplyActorAnimation is true");
    GetActorAnimation(actorid, library, sizeof(library), name, sizeof(name), delta, loop, lock_x, lock_y, freeze, time);
    Test_Check(!strcmp(library, "DANCING") && !strcmp(name, "dnce_M_b"), "actors: ApplyActorAnimation -> GetActorAnimation library and name");
    Test_Check(PgActor_TestNear(delta, 4.1) && loop && lock_x && !lock_y && freeze && time == 1500, "actors: ApplyActorAnimation -> GetActorAnimation flags");
    new short[4];
    GetActorAnimation(actorid, short, sizeof(short), name, sizeof(name), delta);
    Test_Check(!strcmp(short, "DAN"), "actors: GetActorAnimation cuts the library to librarySize");
    Test_Check(ClearActorAnimations(actorid), "actors: ClearActorAnimations is true");
    GetActorAnimation(actorid, library, sizeof(library), name, sizeof(name), delta, loop, lock_x, lock_y, freeze, time);
    Test_Check(library[0] == EOS && name[0] == EOS, "actors: ClearActorAnimations clears the animation");
    Test_Check(!ApplyActorAnimation(bad, "DANCING", "dnce_M_b", 4.1, true, false, false, true, 0) && !ClearActorAnimations(bad), "actors: animation natives are false for an invalid actor");
    Test_Check(!GetActorAnimation(bad, library, sizeof(library), name, sizeof(name), delta), "actors: GetActorAnimation is false for an invalid actor");

    // docs: GetActorSpawnInfo is true for a valid actor. It keeps the CreateActor values.
    new skin, Float:sx, Float:sy, Float:sz, Float:sa;
    Test_Check(GetActorSpawnInfo(actorid, skin, sx, sy, sz, sa), "actors: GetActorSpawnInfo is true");
    Test_Check(skin == 7 && sx == 10.0 && sy == 20.0 && sz == 3.0 && PgActor_TestNear(sa, 45.0), "actors: GetActorSpawnInfo gives the CreateActor values, not the current ones");
    skin = 77;
    Test_Check(!GetActorSpawnInfo(bad, skin, sx, sy, sz, sa) && skin == 77, "actors: GetActorSpawnInfo is false for an invalid actor");

    // Streaming needs a real player: simulated player 0 isn't one.
    Test_Check(!IsActorStreamedIn(actorid, 0) && !IsActorStreamedIn(bad, 0), "actors: IsActorStreamedIn is false without a real player");

    // docs: DestroyActor is true, then false (the actor doesn't exist).
    Test_Check(DestroyActor(actorid), "actors: DestroyActor is true");
    Test_Check(!IsValidActor(actorid) && !DestroyActor(actorid), "actors: DestroyActor is false the second time");
    Test_Check(!DestroyActor(bad) && !DestroyActor(INVALID_ACTOR_ID), "actors: DestroyActor is false for invalid IDs");
    Test_Check(PgActor_TestCount() == before, "actors: the pool is back to where it was");
    return 1;
}

// The playground API and the commands, as simulated player `player`.
static stock PgActor_TestCommandsRun(const player)
{
    Test_Check(PgActor_GetCount(player) == 0 && PgActor_GetSelected(player) == INVALID_ACTOR_ID, "actors: the player starts with no actors");
    Test_Command("actorcreate", "", player);
    new const first = PgActor_GetSelected(player);
    Test_Check(IsValidActor(first) && GetActorSkin(first) == 0 && PgActor_GetOwner(first) == player, "actors: /actorcreate makes and selects an actor");
    new Float:x, Float:y, Float:z;
    GetActorPos(first, x, y, z);
    Test_Check(x == 1642.0 + 2.0 && y == -2335.0 && z == 13.5, "actors: /actorcreate puts it 2 m east of the player");
    Test_Command("actorcreate", "312", player);
    Test_Command("actorcreate", "-1", player);
    Test_Command("actorcreate", "abc", player);
    Test_Check(PgActor_GetCount(player) == 1, "actors: /actorcreate refuses bad skins");
    Test_Command("actorcreate", "100", player);
    Test_Command("actorcreate", "101", player);
    Test_Check(PgActor_GetCount(player) == 3 && GetActorSkin(PgActor_GetSelected(player)) == 101, "actors: /actorcreate with a skin");
    new const pool = PgActor_TestCount();
    Test_Command("actorcreate", "", player);
    Test_Check(PgActor_GetCount(player) == PGACTOR_MAX_PER_PLAYER && PgActor_TestCount() == pool, "actors: at most three actors each");
    Test_Check(PgActor_Create(player, 0, 0.0, 0.0, 3.0, 0.0) == INVALID_ACTOR_ID, "actors: PgActor_Create refuses a fourth");
    Test_Check(PgActor_Create(-1, 0, 0.0, 0.0, 3.0, 0.0) == INVALID_ACTOR_ID && PgActor_Create(MAX_PLAYERS, 0, 0.0, 0.0, 3.0, 0.0) == INVALID_ACTOR_ID, "actors: PgActor_Create refuses bad players");
    Test_Check(PgActor_Get(player, -1) == INVALID_ACTOR_ID && PgActor_Get(player, PGACTOR_MAX_PER_PLAYER) == INVALID_ACTOR_ID && PgActor_Get(-1, 0) == INVALID_ACTOR_ID, "actors: bad slots and players give INVALID_ACTOR_ID");
    Test_Check(PgActor_GetOwner(INVALID_ACTOR_ID) == INVALID_PLAYER_ID, "actors: INVALID_ACTOR_ID has no owner");

    // Destroying the selected one.
    new const last = PgActor_GetSelected(player);
    Test_Command("actordestroy", "", player);
    Test_Check(!IsValidActor(last) && PgActor_GetCount(player) == 2 && PgActor_GetSelected(player) == INVALID_ACTOR_ID, "actors: /actordestroy destroys the selected actor");

    // Selecting: only actors the player may use.
    new const foreign = CreateActor(0, 0.0, 0.0, 3.0, 0.0);
    new id[12];
    valstr(id, foreign);
    Test_Command("actorselect", id, player);
    Test_Check(PgActor_GetSelected(player) == INVALID_ACTOR_ID && !PgActor_CanUse(player, foreign), "actors: /actorselect refuses someone else's actor");
    Test_Command("actordestroy", id, player);
    Test_Check(IsValidActor(foreign), "actors: /actordestroy refuses someone else's actor");
    DestroyActor(foreign);
    valstr(id, first);
    Test_Command("actorselect", id, player);
    Test_Check(PgActor_GetSelected(player) == first, "actors: /actorselect picks your actor");
    Test_Check(!PgActor_CanUse(player + 1, first) && !PgActor_CanUse(-1, first), "actors: only the owner can use it");

    // State commands act on the selected actor.
    Test_Command("actorpos", "10 20 30", player);
    GetActorPos(first, x, y, z);
    Test_Check(x == 10.0 && y == 20.0 && z == 30.0, "actors: /actorpos x y z");
    Test_Command("actorpos", "here", player);
    GetActorPos(first, x, y, z);
    Test_Check(x == 1644.0 && y == -2335.0, "actors: /actorpos here");
    Test_Command("actorangle", "123", player);
    new Float:angle;
    GetActorFacingAngle(first, angle);
    Test_Check(PgActor_TestNear(angle, 123.0), "actors: /actorangle");
    Test_Command("actorhealth", "55", player);
    new Float:health;
    GetActorHealth(first, health);
    Test_Check(health == 55.0, "actors: /actorhealth");
    Test_Command("actorinvulnerable", "0", player);
    Test_Check(!IsActorInvulnerable(first), "actors: /actorinvulnerable 0");
    Test_Command("actorinvulnerable", "5", player);
    Test_Check(!IsActorInvulnerable(first), "actors: /actorinvulnerable refuses 5");
    Test_Command("actorskin", "45", player);
    Test_Check(GetActorSkin(first) == 45, "actors: /actorskin");
    Test_Command("actorskin", "312", player);
    Test_Check(GetActorSkin(first) == 45, "actors: /actorskin refuses 312");
    Test_Command("actorvw", "3", player);
    Test_Check(GetActorVirtualWorld(first) == 3, "actors: /actorvw");
    Test_Command("actoranim", "PED WALK_DRUNK 4.0 1 1 1 0 0", player);
    new library[32], name[32], Float:delta;
    GetActorAnimation(first, library, sizeof(library), name, sizeof(name), delta);
    Test_Check(!strcmp(library, "PED") && !strcmp(name, "WALK_DRUNK"), "actors: /actoranim");
    Test_Command("actoranim", "PED", player);
    GetActorAnimation(first, library, sizeof(library), name, sizeof(name), delta);
    Test_Check(!strcmp(name, "WALK_DRUNK"), "actors: /actoranim needs a library and a name");
    Test_Command("actorclearanim", "", player);
    GetActorAnimation(first, library, sizeof(library), name, sizeof(name), delta);
    Test_Check(library[0] == EOS, "actors: /actorclearanim");

    // /actorcleanup, /cleanup and leaving destroy only playground actors.
    World_CreateActor(player);
    new const world_actor = World_GetActor(player);
    valstr(id, world_actor);
    Test_Command("actorselect", id, player);
    Test_Check(PgActor_GetSelected(player) == world_actor, "actors: the /createactor actor can be picked");
    Test_Command("actordestroy", "", player);
    Test_Command("actorcleanup", "", player);
    Test_Check(IsValidActor(world_actor), "actors: /actordestroy and /actorcleanup leave the /createactor actor alone");
    Test_Check(PgActor_GetCount(player) == 0 && !IsValidActor(first), "actors: /actorcleanup destroys them all");
    World_DestroyActor(player);
    Test_Check(PgActor_GetSelected(player) == INVALID_ACTOR_ID, "actors: a destroyed actor is no longer selected");
    PgActor_Create(player, 0, 0.0, 0.0, 3.0, 0.0);
    new const third = PgActor_GetSelected(player);
    pawn_call_public("OnPlaygroundCleanup", "d", player);
    Test_Check(PgActor_GetCount(player) == 0 && !IsValidActor(third), "actors: /cleanup destroys them");
    PgActor_Create(player, 0, 0.0, 0.0, 3.0, 0.0);
    new const fourth = PgActor_GetSelected(player);
    pawn_call_public("OnPlayerDisconnect", "dd", player, 1);
    Test_Check(PgActor_GetCount(player) == 0 && !IsValidActor(fourth), "actors: leaving destroys them");
    return 1;
}

#include <pp_hooks>
hook OnTestBench()
{
    PgActor_TestNatives(PgActor_TestFreeId());
    PgActor_TestNatives(INVALID_ACTOR_ID);

    new const player = PGACTOR_TEST_PLAYER;
    Test_ResetPlayer(player);
    PgActor_TestCommandsRun(player);

    // Every command: open to everyone, survives random input (with an actor to act on).
    for (new i; i < sizeof(PgActor_TestCommands); i++)
    {
        Test_CheckCommand(PgActor_TestCommands[i], ADMIN_LEVEL_NONE);
        PgActor_TestEnsureSelected(player);
        Test_FuzzCommand(PgActor_TestCommands[i], 50, player);
    }
    PgActor_DestroyAll(player);
    for (new i; i < sizeof(PgActor_TestCommands); i++)
    {
        Test_FuzzCommand(PgActor_TestCommands[i], 10, player);
    }
    PgActor_DestroyAll(player);
    Test_Check(PgActor_GetCount(player) == 0, "actors: fuzzing left no actors behind");
    Test_ResetPlayer(player);
    Test_Connected[player] = false;

    Test_BeginAsync();
    pawn_call_public("PgActor_TestStreaming", "");
    return 0;
}

// docs: IsActorStreamedIn is 1 when the actor is streamed in for the player.
forward PgActor_TestStreaming();
public PgActor_TestStreaming()
{
    new const npcid = NPC_Create("PgActorWatch");
    Test_Check(NPC_IsValid(npcid), "actors: the streaming test has an NPC");
    if (!NPC_IsValid(npcid))
    {
        Test_EndAsync();
        return 0;
    }
    NPC_Spawn(npcid);
    NPC_SetPos(npcid, 1800.0, -2400.0, 13.5);
    new const near = CreateActor(0, 1802.0, -2400.0, 13.5, 0.0);
    new const far = CreateActor(0, -1800.0, 2400.0, 13.5, 0.0);
    // Streaming runs every stream_rate (1000 ms in config.json): wait for one pass.
    new waited;
    while (!IsActorStreamedIn(near, npcid) && waited < 1200)
    {
        wait_ms(50);
        waited += 50;
    }
    Test_Check(IsActorStreamedIn(near, npcid), "actors: an actor next to the NPC is streamed in");
    Test_Check(!IsActorStreamedIn(far, npcid), "actors: an actor across the map isn't");
    Test_Check(!IsActorStreamedIn(near, INVALID_PLAYER_ID), "actors: IsActorStreamedIn is false for an invalid player");
    DestroyActor(near);
    DestroyActor(far);
    NPC_Destroy(npcid);
    Test_EndAsync();
    return 1;
}
