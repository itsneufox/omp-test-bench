new Test_WorkersFinished, Test_LoginEvents;

#include <pp_hooks>
hook OnPlayerLogin(playerid, bool:is_new_account)
{
    #pragma unused playerid, is_new_account
    Test_LoginEvents++;
    return 0;
}

stock Test_Boundaries()
{
    Test_Check(strlen(ReturnPlayerName(0)) == 24, "maximum-length player name preserved");
    new params[256], command[32];
    for (new skin = -2; skin <= 313; skin++)
    {
        Player_SetSkin(0, 60);
        format(params, sizeof(params), "%d", skin);
        pc_cmd_skin(0, params);
        Test_Check(Player_GetSkin(0) == ((skin >= 0 && skin <= 311 && skin != 74) ? skin : 60), "skin command boundary");
    }
    for (new h = -1; h <= 24; h++)
        for (new m = -1; m <= 60; m++)
            Test_Check(Clock_SetTime(h, m) == (0 <= h < 24 && 0 <= m < 60), "clock hour/minute boundaries");
    for (new minute; minute < 1440; minute++)
    {
        Clock_SetTime(minute / 60, minute % 60);
        Clock_Tick();
        Test_Check(Clock_GetHour() * 60 + Clock_GetMinute() == (minute + 1) % 1440, "clock tick and midnight rollover");
    }
    new password[132];
    for (new length; length <= 130; length++)
    {
        password[length] = EOS;
        Test_Check(Account_IsValidPassword(password) == (length >= 6 && length <= 64), "password length boundaries");
        password[length] = 'x';
    }
    static const commands[][24] = {
        "help", "stats", "pm", "time", "kill", "skin", "pos", "changepassword", "v", "myvehicles", "dv",
        "acmds", "goto", "gethere", "heal", "kick", "announce",
        "ban", "givemoney", "setmoney", "settime",
        "setadmin", "lockserver", "unlockserver"
    };
    static const levels[] = {0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,2,2,2,2,3,3,3};
    params[0] = EOS;
    for (new i; i < sizeof(commands); i++)
    {
        strcopy(command, commands[i]);
        Test_Check(PC_CommandExists(command) != 0, "documented command exists");
        Test_Check(PC_GetFlags(command) == levels[i], "command declares required admin level");
        for (new level; level <= 3; level++)
        {
            Player_SetAdminLevel(0, level);
            Test_Check(bool:OnPlayerCommandReceived(0, command, params, levels[i]) == (level >= levels[i]), "admin command permission matrix");
        }
        Test_Rcon[0] = true;
        Test_Check(OnPlayerCommandReceived(0, command, params, levels[i]) != 0, "RCON command bypass");
        Test_Rcon[0] = false;
        Player_SetLoggedIn(0, false);
        Test_Check(OnPlayerCommandReceived(0, command, params, levels[i]) == 0, "unauthenticated command blocked");
        Player_SetLoggedIn(0, true);
    }
    Player_SetAdminLevel(0, 0);
    Player_SetLoggedIn(0, false);
    Test_Check(OnPlayerRequestSpawn(0) == 0, "unauthenticated spawn request blocked");
    pawn_call_public("OnPlayerSpawn", "d", 0);
    Test_Check(!Player_IsSpawned(0), "unauthenticated spawn cannot set spawned state");
    Player_SetDeaths(0, 0);
    pawn_call_public("OnPlayerDeath", "ddd", 0, 0, 0);
    Test_Check(Player_GetDeaths(0) == 0, "unauthenticated deaths ignored");
    Player_SetLoggedIn(0, true);
    Test_Check(OnPlayerRequestSpawn(0) == 1, "authenticated spawn request allowed");
    Player_SetKills(0, 0);
    pawn_call_public("OnPlayerDeath", "ddd", 0, 0, 0);
    Test_Check(Player_GetKills(0) == 0, "suicide does not grant a kill");
    Player_SetDeaths(0, cellmax);
    pawn_call_public("OnPlayerDeath", "ddd", 0, INVALID_PLAYER_ID, 0);
    Test_Check(Player_GetDeaths(0) == cellmax, "death count cannot overflow");
    Player_SetLoggedIn(0, false);
    Test_Check(OnPlayerText(0, params) == 0, "unauthenticated chat blocked");
    Player_SetLoggedIn(0, true);
    Test_Check(OnPlayerText(0, params) == 1, "authenticated chat allowed");
}

stock Test_CommandInputs()
{
    static const commands[][24] = {
        "help", "stats", "pm", "time", "kill", "skin", "pos", "changepassword", "v", "myvehicles", "dv",
        "acmds", "goto", "gethere", "heal", "kick", "announce", "ban", "givemoney", "setmoney", "settime",
        "setadmin", "lockserver", "unlockserver"
    };
    static const alphabet[] = "0123456789-+ abcdef~%{}[]\\'";
    new params[256], command[32], callback[48];
    Player_SetAdminLevel(0, 3);
    for (new i; i < 1000; i++)
    {
        new index = (Test_Next() & cellmax) % sizeof(commands);
        new length = (Test_Next() & cellmax) % sizeof(params);
        for (new j; j < length; j++) params[j] = alphabet[(Test_Next() & cellmax) % (sizeof(alphabet) - 1)];
        params[length] = EOS;
        strcopy(command, commands[index]);
        format(callback, sizeof(callback), "pc_cmd_%s", command);
        if (OnPlayerCommandReceived(0, command, params, PC_GetFlags(command)))
            pawn_call_public(callback, "ds", 0, params);
        Test_Check(Player_IsLoggedIn(0), "malformed command input cannot alter authentication");
        if (i % 25 == 0) wait_ms(1);
    }
    wait_ms(30);
    if (Account_IsChangingPassword(0) && task_valid(Test_DialogTask[0])) Test_Answer(0, false, "");
    wait_ms(20);
    Test_Check(!Account_IsChangingPassword(0), "command fuzz leaves no password change stuck");
    if (Server_IsLocked()) Server_Unlock();
    Misc_ResetPlayerTimers(0);
    Vehicle_CleanupPlayer(0);
    PlayerVariables_Reset(0);
    Player_SetLoggedIn(0, true);
    Account_StartSession(0);
    return 1;
}

stock Test_Vehicles()
{
    Test_Connected[1] = true;
    for (new i; i < 1000; i++)
    {
        new player = Test_Next() & 1;
        if ((Test_Next() & 3) == 0) Vehicle_DestroyAllForPlayer(player);
        else
        {
            new old = Vehicle_GetPlayerVehicle(player, 0);
            new count = Vehicle_GetCount(player);
            new vehicle = Vehicle_SpawnForPlayer(player, 411 + ((Test_Next() & cellmax) % 3));
            Test_Check(vehicle != INVALID_VEHICLE_ID, "vehicle fuzz spawn succeeds");
            Test_Check(Vehicle_GetOwner(vehicle) == player, "vehicle owner matches spawner");
            if (count == MAX_VEHICLES_PER_PLAYER && old != vehicle)
                Test_Check(!IsValidVehicle(old), "oldest vehicle replaced at cap");
        }
        Test_Check(Vehicle_GetCount(player) <= MAX_VEHICLES_PER_PLAYER, "vehicle fuzz stays under cap");
        for (new j; j < Vehicle_GetCount(player); j++)
            Test_Check(IsValidVehicle(Vehicle_GetPlayerVehicle(player, j)), "tracked vehicles remain valid");
    }
    Vehicle_CleanupPlayer(0);
    Vehicle_CleanupPlayer(1);
    Test_Connected[1] = false;
    Test_Check(Vehicle_GetCount(-1) == 0 && Vehicle_GetCount(MAX_PLAYERS) == 0, "invalid player vehicle counts rejected");
    Test_Check(Vehicle_GetPlayerVehicle(0, -1) == INVALID_VEHICLE_ID, "negative vehicle index rejected");
    Test_Check(Vehicle_GetOwner(-1) == INVALID_PLAYER_ID && Vehicle_GetOwner(INVALID_VEHICLE_ID) == INVALID_PLAYER_ID, "invalid vehicle owner lookup rejected");
    new vehicles[MAX_VEHICLES], count;
    for (; count < MAX_VEHICLES - 1; count++)
    {
        vehicles[count] = CreateVehicle(411, 0.0, 0.0, 10.0, 0.0, -1, -1, -1);
        if (vehicles[count] == INVALID_VEHICLE_ID) break;
    }
    new vehicle = Vehicle_SpawnForPlayer(0, 411);
    if (vehicle != INVALID_VEHICLE_ID)
    {
        Test_Check(Vehicle_GetOwner(vehicle) == 0, "last available vehicle ID has an owner slot");
        Vehicle_DestroyAllForPlayer(0);
    }
    for (new i; i < count; i++) DestroyVehicle(vehicles[i]);
    for (new i = 1; i <= MAX_VEHICLES; i++)
        Test_Check(!IsValidVehicle(i), "vehicle pool fully cleaned");
}

stock Test_AsyncQueries()
{
    Test_WorkersFinished = 0;
    for (new i; i < 100; i++)
    {
        TestDb_NextValue = Test_Next();
        new const bool:fail = (Test_Next() & 3) == 0;
        TestDb_NextError = fail ? 1064 : 0;
        pawn_call_public("Test_QueryWorker", "dd", TestDb_NextValue, fail);
    }
    for (new i; i < 100 && Test_WorkersFinished < 100; i++) wait_ms(10);
    Test_Check(Test_WorkersFinished == 100, "all concurrent query workers finish");
    Test_Check(TestDb_SavedCaches == 0, "concurrent query caches freed");
    return 1;
}
forward Test_QueryWorker(expected, bool:fail);
public Test_QueryWorker(expected, bool:fail)
{
    new Cache:result = Database_Query("SELECT concurrent value");
    if (fail) Test_Check(result == MYSQL_INVALID_CACHE, "concurrent failed query gets its own error");
    else
    {
        Test_Check(result != MYSQL_INVALID_CACHE, "concurrent successful query gets result");
        new value;
        cache_get_value_name_int(0, "value", value);
        Test_Check(value == expected, "concurrent result delivered to correct waiter");
    }
    if (result != MYSQL_INVALID_CACHE) cache_delete(result);
    Test_WorkersFinished++;
    return 1;
}

stock Test_Authentication(const hash[])
{
    strcopy(TestDb_Password, hash);
    Player_SetLoggedIn(0, false);
    new session = Account_StartSession(0);
    pawn_call_public("Test_Login", "ds", session, hash);
    wait_ms(10);
    Test_Answer(0, true, "correct password");
    for (new i; i < 100 && !Player_IsLoggedIn(0); i++) wait_ms(10);
    Test_Check(Player_IsLoggedIn(0) && Test_LoginEvents == 1, "valid login loads account and emits one event");
    Test_Check(Player_GetAccountID(0) == 1 && Player_GetMoney(0) == 5000, "login loads saved data");
    wait_ms(20);

    Player_SetLoggedIn(0, false);
    session = Account_StartSession(0);
    pawn_call_public("Test_Login", "ds", session, hash);
    wait_ms(10);
    for (new i; i < MAX_LOGIN_ATTEMPTS; i++)
    {
        Test_Answer(0, true, "wrong password");
        wait_ms(40);
    }
    Test_Check(!Player_IsLoggedIn(0) && Test_LoginEvents == 1, "wrong passwords never log in");
    Misc_ResetPlayerTimers(0);

    session = Account_StartSession(0);
    pawn_call_public("Test_Login", "ds", session, hash);
    wait_ms(10);
    Account_EndSession(0);
    Account_StartSession(0);
    Test_Answer(0, true, "correct password");
    wait_ms(40);
    Test_Check(!Player_IsLoggedIn(0), "stale login dialog cannot authenticate replacement player");
    return 1;
}
forward Test_Login(session, const hash[]);
public Test_Login(session, const hash[])
{
    return Account_RunLogin(0, session, 1, hash);
}
