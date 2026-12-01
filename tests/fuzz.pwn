// Real open.mp/PawnPlus/bcrypt/sscanf runtime; player connections and SQL transport
// are simulated, allowing deterministic disconnect and error interleavings.
#include <open.mp>
#include <a_mysql>
#include <crashdetect>
#include <sscanf2>
#include <Pawn.CMD>
#define BCRYPT_COST (4)
#include <samp_bcrypt>
#define PP_SYNTAX_FOR_LIST
#include <PawnPlus>
#include <pp_hooks>
#include <tdialogs>

new bool:Test_Connected[MAX_PLAYERS];
new bool:Test_Rcon[MAX_PLAYERS];
new Test_Name[MAX_PLAYER_NAME + 1] = "abcdefghijklmnopqrstuvwx";
static Test_Kicks, Test_Bans, Test_Checks, Test_Failures, Test_AsyncPending;
new Map:Test_CheckedCommands;
static Test_State = TEST_SEED;

stock bool:Test_IsConnected(playerid)
{
    return 0 <= playerid < MAX_PLAYERS && Test_Connected[playerid];
}
stock Test_Kick(playerid) {
    #pragma unused playerid
    Test_Kicks++; return 1;
}
stock Test_Ban(playerid, const reason[]) {
    #pragma unused playerid, reason
    Test_Bans++; return 1;
}
stock Test_GetPos(playerid, &Float:x, &Float:y, &Float:z) {
    #pragma unused playerid
    x = 1642.0; y = -2335.0; z = 13.5; return 1;
}
stock bool:Test_IsAdmin(playerid)
{
    return 0 <= playerid < MAX_PLAYERS && Test_Rcon[playerid];
}
stock Test_GetName(playerid, name[], size = sizeof(name))
{
    #pragma unused playerid
    strcopy(name, Test_Name, size);
    return strlen(name);
}

#define IsPlayerConnected Test_IsConnected
#define Kick Test_Kick
#define BanEx Test_Ban
#define GetPlayerPos Test_GetPos
#define GetPlayerName Test_GetName
#define IsPlayerAdmin Test_IsAdmin
#include "../tests/transport.inc"
#define BASESCRIPT_ENTRYPOINT (1)
#include "source/entry"
#include "../tests/scenarios.inc"

// Community module tests: every module's tests.inc hooks OnTestBench (run.py
// generates module_tests.inc from entry.inc). They run after the core scenarios.
forward OnTestBench();
public OnTestBench() { return 1; }
// Runs after every OnTestBench test (including async ones) has finished, for
// tests that take a shared resource for themselves (e.g. every NPC slot).
forward OnTestBenchLate();
public OnTestBenchLate() { return 1; }
#include <module_tests>

stock Test_Check(bool:condition, const description[])
{
    Test_Checks++;
    if (!condition)
    {
        Test_Failures++;
        if (Test_Failures <= 30) printf("[TEST] FAIL: %s", description);
    }
    return 1;
}

// A simulated player ID that no real player or NPC is using right now, so it
// is outside open.mp's pool. NPCs can take any ID (other modules' tests make
// them, from the top ID down), so pick a low `preferred` and never hard-code one.
stock Test_FreePlayerId(preferred = 10)
{
    for (new id = preferred; id < MAX_PLAYERS; id++)
    {
        if (!NPC_IsValid(id) && !Test_Connected[id]) return id;
    }
    for (new id = 1; id < preferred; id++)
    {
        if (!NPC_IsValid(id) && !Test_Connected[id]) return id;
    }
    return MAX_PLAYERS - 1;
}

// Puts a simulated player back to a known state: connected, logged in as a
// regular player with a fresh session. Module tests may call it between cases.
stock Test_ResetPlayer(playerid)
{
    Test_Connected[playerid] = true;
    Test_Rcon[playerid] = false;
    PlayerVariables_Reset(playerid);
    Player_SetLoggedIn(playerid, true);
    Player_SetAdminLevel(playerid, 0);
    Account_StartSession(playerid);
    return 1;
}

// Checks that /command exists, asks for `level`, and is refused before login
// and to players below that level (RCON admins always pass).
stock Test_CheckCommand(const command[], const level)
{
    new name[32], params[1];
    strcopy(name, command);
    if (!map_valid(Test_CheckedCommands)) Test_CheckedCommands = map_new();
    map_str_set(Test_CheckedCommands, name, level);

    new description[96];
    format(description, sizeof(description), "/%s exists", name);
    Test_Check(PC_CommandExists(name) != 0, description);
    format(description, sizeof(description), "/%s asks for admin level %d", name, level);
    Test_Check(PC_GetFlags(name) == level, description);

    new const old_level = Player_GetAdminLevel(0);
    new const bool:old_logged_in = Player_IsLoggedIn(0);
    Player_SetLoggedIn(0, true);
    for (new player_level; player_level <= ADMIN_LEVEL_ADMIN; player_level++)
    {
        Player_SetAdminLevel(0, player_level);
        format(description, sizeof(description), "/%s allowed only from level %d", name, level);
        Test_Check(bool:OnPlayerCommandReceived(0, name, params, level) == (player_level >= level), description);
    }
    Player_SetAdminLevel(0, ADMIN_LEVEL_NONE);
    Test_Rcon[0] = true;
    format(description, sizeof(description), "/%s allowed for RCON admins", name);
    Test_Check(OnPlayerCommandReceived(0, name, params, level) != 0, description);
    Test_Rcon[0] = false;
    Player_SetLoggedIn(0, false);
    format(description, sizeof(description), "/%s blocked before login", name);
    Test_Check(OnPlayerCommandReceived(0, name, params, level) == 0, description);
    Player_SetLoggedIn(0, old_logged_in);
    Player_SetAdminLevel(0, old_level);
    return 1;
}

// Runs /command as `playerid` with `count` random inputs. Runtime errors fail the suite.
stock Test_FuzzCommand(const command[], const count = 50, const playerid = 0)
{
    static const alphabet[] = "0123456789-+. abcdefXYZ_~%{}[]\\'";
    new callback[48], params[128];
    format(callback, sizeof(callback), "pc_cmd_%s", command);
    // Aliases (like /center) have no pc_cmd_ function of their own.
    if (funcidx(callback) == -1) return 0;
    for (new i; i < count; i++)
    {
        new length = (Test_Next() & cellmax) % sizeof(params);
        // Mostly short inputs, which reach past the usage checks.
        if (i % 4) length %= 12;
        for (new j; j < length; j++) params[j] = alphabet[(Test_Next() & cellmax) % (sizeof(alphabet) - 1)];
        params[length] = EOS;
        pawn_call_public(callback, "ds", playerid, params);
    }
    return 1;
}

// Runs /command as `playerid`, straight to the command (no
// permission check). Returns what the command returned.
stock Test_Command(const command[], const params[] = "", const playerid = 0)
{
    new callback[48], text[144];
    format(callback, sizeof(callback), "pc_cmd_%s", command);
    if (funcidx(callback) == -1) return 0;
    strcopy(text, params);
    return pawn_call_public(callback, "ds", playerid, text);
}

// For tests that wait for timers: call Test_BeginAsync() before starting and
// Test_EndAsync() when done. The suite waits (up to 20 s) for all of them.
stock Test_BeginAsync() { Test_AsyncPending++; return 1; }
stock Test_EndAsync() { if (Test_AsyncPending > 0) Test_AsyncPending--; return 1; }

stock Test_Next()
{
    Test_State ^= Test_State << 13;
    Test_State ^= Test_State >>> 17;
    Test_State ^= Test_State << 5;
    return Test_State;
}

main() {}

#include <pp_hooks>
hook OnGameModeInit()
{
    DisableCrashDetectLongCall();
    SetTimer("Test_Run", 20, false);
    return 0;
}

forward Test_Run();
public Test_Run()
{
    printf("[TEST] seed=%d iterations=%d", TEST_SEED, TEST_ITERATIONS);
    Clock_Stop();
    Test_Check(Server_IsLocked() && !Server_IsReady(), "missing database keeps startup locked");
    Test_Check(!Server_Unlock(), "cannot manually unlock failed startup");
    TestDb_ConnectFails = false;
    Server_BeginStartup();
    Database_Connect();
    TestDb_NextError = 1064;
    Database_Execute("bad schema");
    Server_CheckStartup();
    Test_Check(!Server_IsReady(), "startup waits for pending setup queries");
    wait_ms(30);
    Server_CheckStartup();
    Test_Check(Server_IsLocked() && !Server_IsReady(), "failed schema keeps startup locked");
    Database_Close();
    Server_BeginStartup();
    Database_Connect();
    Server_CheckStartup();
    Test_Check(Server_IsReady() && !Server_IsLocked(), "successful setup unlocks startup");
    Test_Connected[0] = true;
    PlayerVariables_Reset(0);
    Player_SetLoggedIn(0, true);
    Account_StartSession(0);
    Test_Boundaries();
    Test_CommandInputs();
    Test_Vehicles();
    Test_Check(!Account_IsSessionValid(0, 0), "zero is never a valid session");
    Test_Check(!Account_IsSessionValid(-1, 1), "negative player ID rejected by session check");
    Test_Check(!Account_IsSessionValid(MAX_PLAYERS, 1), "oversized player ID rejected by session check");

    // Delayed sanctions must never affect a replacement connection.
    KickWithDelay(0, 10);
    BanWithDelay(0, "old connection", 10);
    Test_Connected[0] = false;
    pawn_call_public("OnPlayerDisconnect", "dd", 0, 1);
    Test_Connected[0] = true;
    Account_StartSession(0);
    wait_ms(40);
    Test_Check(Test_Kicks == 0, "reused player slot must not inherit delayed kick");
    Test_Check(Test_Bans == 0, "reused player slot must not inherit delayed ban");
    KickWithDelay(0, 10);
    BanWithDelay(0, "same connection", 10);
    wait_ms(40);
    Test_Check(Test_Kicks == 1, "same connection receives delayed kick");
    Test_Check(Test_Bans == 1, "same connection receives delayed ban");

    Player_SetMoney(0, cellmax);
    Player_GiveMoney(0, 1);
    Test_Check(Player_GetMoney(0) == cellmax, "money cannot wrap from maximum to negative");
    Player_SetMoney(0, cellmin);
    Player_GiveMoney(0, -1);
    Test_Check(Player_GetMoney(0) == cellmin, "money cannot wrap from minimum to positive");
    Player_SetScore(0, cellmax);
    Player_GiveScore(0, 1);
    Test_Check(Player_GetScore(0) == cellmax, "score cannot wrap from maximum to negative");

    new Float:x, Float:y, Float:z, Float:a;
    for (new i; i < TEST_ITERATIONS; i++)
    {
        new value = Test_Next();
        Test_Check(Vehicle_IsValidModel(value) == (value >= 400 && value <= 611 && value != 569 && value != 570), "model range fuzz");
        Test_Check(Clock_SetTime(value) == (value >= 0 && value < 24), "clock range fuzz");
        Test_Check(Spawn_GetPoint(value, x, y, z, a) == (value >= 0 && value < Spawn_GetPointCount()), "spawn index fuzz");
        new const amount = Test_Next();
        Player_SetMoney(0, value);
        Player_GiveMoney(0, amount);
        if (amount > 0 && value > cellmax - amount)
            Test_Check(Player_GetMoney(0) == value, "positive overflow preserves balance");
        else if (amount < 0 && value < cellmin - amount)
            Test_Check(Player_GetMoney(0) == value, "negative overflow preserves balance");
        else
            Test_Check(Player_GetMoney(0) == value + amount, "valid money arithmetic");
        Player_SetScore(0, value);
        Player_GiveScore(0, amount);
        if ((amount > 0 && value > cellmax - amount) || (amount < 0 && value < cellmin - amount))
            Test_Check(Player_GetScore(0) == value, "score overflow preserves score");
        else
            Test_Check(Player_GetScore(0) == value + amount, "valid score arithmetic");
    }
    // Exhaust each model: CreateVehicle cannot create trains with this native.
    for (new model = 400; model <= 611; model++)
    {
        new const vehicle = Vehicle_SpawnForPlayer(0, model);
        Test_Check(vehicle == INVALID_VEHICLE_ID || IsValidVehicle(vehicle), "spawn returns a valid vehicle or failure");
        Test_Check(Vehicle_GetCount(0) <= MAX_VEHICLES_PER_PLAYER, "vehicle limit invariant");
        Vehicle_DestroyAllForPlayer(0);
        if (vehicle != INVALID_VEHICLE_ID && IsValidVehicle(vehicle)) printf("[TEST] leaked model %d vehicle %d", model, vehicle);
        Test_Check(vehicle == INVALID_VEHICLE_ID || !IsValidVehicle(vehicle), "personal vehicle cleanup destroys the native vehicle");
    }

    new hash[BCRYPT_HASH_LENGTH];
    Account_HashPassword(0, "correct password", hash);
    Test_Check(strlen(hash) == 60, "real bcrypt produces complete hash");
    Test_Check(Account_CheckPassword(0, "correct password", hash), "real bcrypt accepts matching password");
    Test_Check(!Account_CheckPassword(0, "wrong password", hash), "real bcrypt rejects wrong password");

    // Fault injection keeps the real Database_Query/PawnPlus scheduler running.
    TestDb_NextValue = 987;
    new Cache:result = Database_Query("SELECT value");
    new value;
    Test_Check(result != MYSQL_INVALID_CACHE, "query returns retained result");
    cache_get_value_name_int(0, "value", value);
    Test_Check(value == 987, "query activates its own cache");
    cache_delete(result);
    TestDb_NextError = 1064;
    result = Database_Query("invalid query");
    Test_Check(result == MYSQL_INVALID_CACHE, "query error wakes waiting task");
    Test_Check(!Server_IsLocked(), "ordinary runtime SQL error does not lock healthy server");
    TestDb_RejectNext = true;
    result = Database_Query("refused query");
    Test_Check(result == MYSQL_INVALID_CACHE, "refused query returns without waiting");
    Test_Check(TestDb_Unprocessed == 0, "pending queries cleaned up");
    Test_Check(TestDb_SavedCaches == 0, "query caches released");
    Test_AsyncQueries();
    Test_Authentication(hash);
    Player_SetLoggedIn(0, true);

    // Password changes: no success message before a successful UPDATE result.
    Player_SetLoggedIn(0, true);
    Player_SetAccountID(0, 1);
    strcopy(TestDb_Password, hash);
    pawn_call_public("Account_ChangePassword", "d", 0);
    wait_ms(25);
    Test_Check(Account_IsChangingPassword(0), "password change marked busy during dialog");
    new const dialogs = Test_DialogCount;
    pawn_call_public("Account_ChangePassword", "d", 0);
    Test_Check(Test_DialogCount == dialogs, "concurrent password change does not replace dialog");
    Test_Answer(0, true, "correct password");
    wait_ms(40);
    Test_Check(task_valid(Test_DialogTask[0]), "new password dialog shown after verification");
    Test_Answer(0, true, "replacement password");
    wait_ms(60);
    Test_Check(Test_PasswordSuccesses == 1 && TestDb_PasswordWrites == 1, "successful password save acknowledged once");
    Test_Check(!Account_IsChangingPassword(0), "password change releases busy state");

    pawn_call_public("Account_ChangePassword", "d", 0);
    wait_ms(25);
    Test_Answer(0, true, "correct password");
    wait_ms(40);
    TestDb_NextError = 1064;
    Test_Answer(0, true, "replacement password");
    wait_ms(60);
    Test_Check(Test_PasswordSuccesses == 1, "failed password UPDATE never reports success");
    Test_Check(!Account_IsChangingPassword(0), "failed password save releases busy state");

    pawn_call_public("Account_ChangePassword", "d", 0);
    wait_ms(25);
    Test_Answer(0, true, "correct password");
    wait_ms(40);
    TestDb_NextAffected = 0;
    Test_Answer(0, true, "replacement password");
    for (new i; i < 100 && Account_IsChangingPassword(0); i++) wait_ms(10);
    Test_Check(Test_PasswordSuccesses == 1, "password UPDATE affecting no account never reports success");
    Test_Check(!Account_IsChangingPassword(0), "missing account releases password change busy state");

    pawn_call_public("Account_ChangePassword", "d", 0);
    wait_ms(25);
    Test_Answer(0, false, "");
    wait_ms(20);
    Test_Check(!Account_IsChangingPassword(0), "cancelled password change releases busy state");

    // Saved account values and positions fit in the production UPDATE buffer.
    Player_SetMoney(0, cellmin);
    Player_SetScore(0, cellmax);
    Player_SetKills(0, cellmax);
    Player_SetDeaths(0, cellmax);
    Player_SetSpawned(0, false);
    Player_SetSavedPos(0, -20000.0, 20000.0, 10000.0, 359.99);
    Player_SetSavedInterior(0, 18);
    Account_Save(0);
    Test_Check(strfind(TestDb_LastQuery, "WHERE `id` = 1") != -1, "account save includes complete WHERE clause");
    Test_Check(TestDb_FormatTruncations == 0, "production SQL buffers fit tested boundary values");
    wait_ms(20);

    // An INSERT can commit even after the connection that registered has gone.
    new const session = Account_StartSession(0);
    Player_SetLoggedIn(0, false);
    pawn_call_public("Test_Register", "d", session);
    wait_ms(10);
    TestDb_DisconnectNext = true;
    Test_Answer(0, true, "register password");
    wait_ms(80);
    Test_Check(TestDb_Promotions == 1, "first account receives owner even after disconnect during INSERT");
    Test_Check(!Player_IsLoggedIn(0), "registration cannot log in a replacement connection");

    TestDb_NextError = 2013;
    Database_Heartbeat();
    wait_ms(30);
    Test_Check(Server_IsLocked() && !Database_IsConnected(), "lost database connection locks server");
    Test_Check(!Server_Unlock(), "database outage cannot be manually unlocked");
    Test_Check(Database_Query("SELECT 1") == MYSQL_INVALID_CACHE, "offline query fails immediately");
    // Players kicked by the lock still get their last save sent (the plugin
    // reconnects on its own), instead of losing everything since the autosave.
    new const queries_before_save = TestDb_Queries;
    Test_Check(Database_Execute("UPDATE `accounts` SET `money` = 1 WHERE `id` = 1") != 0 && TestDb_Queries > queries_before_save, "saves are still sent while marked offline");
    Test_Check(TestDb_SavedCaches == 0, "all async account caches released");

    // Module tests start from a clean, connected, logged-in player 0.
    Test_ResetPlayer(0);
    pawn_call_public("OnTestBench", "");
    // Tests that wait for timers (Test_BeginAsync) get up to 20 seconds.
    for (new waited; Test_AsyncPending > 0 && waited < 20000; waited += 50) wait_ms(50);
    Test_Check(Test_AsyncPending == 0, "every async module test finished within 20 seconds");
    pawn_call_public("OnTestBenchLate", "");
    for (new waited; Test_AsyncPending > 0 && waited < 10000; waited += 50) wait_ms(50);
    Test_Check(Test_AsyncPending == 0, "every late module test finished within 10 seconds");
    Test_Check(Test_AsyncPending == 0, "async module tests finished in time");
    Test_Check(TestDb_SavedCaches == 0, "module tests released their caches");

    // Every command must have its permissions checked by some test.
    new CmdArray:registered = PC_GetCommandArray(), name[32], missing;
    for (new i, size = PC_GetArraySize(registered); i < size; i++)
    {
        PC_GetCommandName(registered, i, name);
        if (!map_has_str_key(Test_CheckedCommands, name))
        {
            if (++missing <= 10) printf("[TEST] FAIL: /%s has no Test_CheckCommand", name);
            Test_Failures++;
        }
        Test_Checks++;
    }
    PC_FreeArray(registered);

    printf("[TEST] %s: %d checks, %d failures", Test_Failures ? ("FAILED") : ("PASS"), Test_Checks, Test_Failures);
    SendRconCommand("exit");
    return 1;
}

forward Test_Register(session);
public Test_Register(session)
{
    return Account_RunRegister(0, session);
}
