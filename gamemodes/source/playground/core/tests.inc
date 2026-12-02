/*
    !        neufox's OMP Test Bench: Core Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every core, float, string, time, console and omp_core
             native against its open.mp docs page (tests_*.inc), then every
             /corehelp command. Every server setting is put back afterwards.
             The timer tests wait about 250 ms.
*/
#include "source/playground/core/tests_math"
#include "source/playground/core/tests_string"
#include "source/playground/core/tests_time"
#include "source/playground/core/tests_server"

static const Core_TestCommands[][] =
{
    "heapspace", "varargs", "charcase", "swapchars", "random", "minmax", "clamp", "property", "propertystr", "pubvar", "funcidx",
    "float", "floatstr", "floatmath", "floatround", "floatsqroot", "floatlog", "trig", "arc", "atan2", "vectorsize",
    "strlen", "strpack", "strcat", "strmid", "strins", "strdel", "strval", "valstr", "strcmp", "strfind", "uucode", "memcpy",
    "gettime", "cvttimestamp", "settimer", "delay", "timer", "callfunc", "print", "format", "sha256",
    "serverinfo", "moderestart", "cvar", "serverrule", "gametextall", "hidegametextall", "msgall", "playermsgall", "deathmsg",
    "weaponinfo", "animname", "explosion", "nickname", "nickchar", "connectnpc",
    "weather", "worldtime", "gravity", "gamemodetext", "nametagdistance", "chatradius", "markerradius", "playermarkers", "toggle",
    "coredefaults", "corecleanup", "corehelp"
};

static stock Core_TestModule()
{
    // Properties: namespaced per player, capped, released on cleanup.
    Test_Check(Core_SetProperty(1, "score", 10) && Core_GetProperty(1, "score") == 10 && Core_PropertyExists(1, "score"), "core: /property set and get");
    Test_Check(!Core_PropertyExists(2, "score") && Core_GetProperty(2, "score") == 0, "core: properties are per player");
    Test_Check(Core_SetProperty(1, "score", 11) && Core_CountProperties(1) == 1, "core: setting a property again doesn't use a new slot");
    Test_Check(Core_SetStringProperty(1, 5, "hello"), "core: /propertystr set");
    new text[32];
    Test_Check(Core_GetStringProperty(1, 5, text) && !strcmp(text, "hello"), "core: /propertystr get");
    Test_Check(!Core_GetStringProperty(2, 5, text) && text[0] == EOS, "core: string properties are per player");
    Test_Check(!Core_SetStringProperty(1, 1000, "x") && !Core_SetStringProperty(1, -1, "x") && !Core_SetProperty(1, "bad name", 1), "core: bad property IDs and names are refused");
    Core_SetProperty(1, "a", 1);
    Core_SetProperty(1, "b", 2);
    Core_SetStringProperty(1, 6, "x");
    Test_Check(Core_CountProperties(1) == CORE_MAX_PROPERTIES, "core: 5 properties");
    Test_Check(!Core_SetProperty(1, "c", 3) && !Core_SetStringProperty(1, 7, "y"), "core: a 6th property is refused");
    Test_Check(Core_DeleteProperty(1, "a") == 1 && !Core_PropertyExists(1, "a"), "core: /property delete returns the old value");
    Core_ReleaseAll(1);
    Test_Check(Core_CountProperties(1) == 0 && !Core_PropertyExists(1, "score") && !Core_GetStringProperty(1, 5, text), "core: cleanup deletes the player's properties");

    // /cvar only reads its list (GetConsoleVarAsString crashes on SA-MP names of non-strings).
    Test_Check(Core_FindCvar("maxplayers") == -1 && Core_FindCvar("lanmode") == -1 && Core_FindCvar("") == -1, "core: /cvar refuses names that aren't on its list");
    new value[64], name[48], bool:all_read = true;
    for (new i; i < Core_GetCvarCount(); i++)
    {
        Core_GetCvarName(i, name);
        if (Core_FindCvar(name) != i || !Core_FormatCvar(i, value)) all_read = false;
    }
    Test_Check(all_read, "core: every /cvar name can be read");
    Core_FormatCvar(Core_FindCvar("max_players"), value);
    Test_Check(strval(value) == GetMaxPlayers(), "core: /cvar max_players");
    Test_Check(!Core_FormatCvar(-1, value) && !Core_FormatCvar(Core_GetCvarCount(), value) && value[0] == EOS, "core: bad /cvar indexes are refused");

    Test_Check(Core_IsValidName("a_B9") && !Core_IsValidName("") && !Core_IsValidName("a b") && !Core_IsValidName("abcdefghijklmnopqrstuvwxy"), "core: Core_IsValidName");
    Test_Check(Core_IsFinite(1.0) && !Core_IsFinite(floatdiv(1.0, 0.0)) && !Core_IsFinite(floatdiv(-1.0, 0.0)), "core: Core_IsFinite");
    Test_Check(Core_IsSafeGameText("~r~hi") && !Core_IsSafeGameText("~r hi") && !Core_IsSafeGameText(""), "core: /gametextall refuses an odd number of ~");
    Test_Check(Core_GetTimer(-1, 0) == INVALID_TIMER && Core_GetTimer(0, CORE_MAX_TIMERS) == INVALID_TIMER && Core_CountRules(-1) == 0 && Core_CountProperties(MAX_PLAYERS) == 0, "core: bad player IDs never index out of bounds");
    Test_Check(!Core_ReleaseAll(-1) && !Core_ReleaseAll(MAX_PLAYERS), "core: Core_ReleaseAll refuses bad player IDs");

    // /coredefaults puts everything back.
    SetGravity(0.03);
    SetWeather(7);
    SetGameModeText("Core changed");
    Core_SetToggle(CORE_TOGGLE_ZONENAMES, !Core_GetToggle(CORE_TOGGLE_ZONENAMES));
    Core_SetToggle(CORE_TOGGLE_NAMETAGLOS, false);
    LimitGlobalChatRadius(12.0);
    Core_RestoreDefaults();
    new mode[64], default_mode[64];
    GetConsoleVarAsString("game.mode", mode);
    Core_GetDefaultModeText(default_mode);
    Test_Check(GetGravity() == Core_GetDefaultGravity() && GetWeather() == Core_GetDefaultWeather() && !strcmp(mode, default_mode), "core: Core_RestoreDefaults restores gravity, weather and mode text");
    Test_Check(GetConsoleVarAsBool("game.use_nametag_los") && !GetConsoleVarAsBool("game.use_zone_names") && !GetConsoleVarAsBool("game.use_chat_radius"), "core: Core_RestoreDefaults restores the toggles and chat radius (config.json values)");
    return 1;
}

// A few commands with known input.
static stock Core_TestCommandResults()
{
    Test_ResetPlayer(1);
    Test_ResetPlayer(2);
    Test_Command("weather", "5", 1);
    Test_Check(GetWeather() == 5, "core: /weather 5");
    Test_Command("weather", "999", 1);
    Test_Check(GetWeather() == 5, "core: /weather refuses 999");
    Test_Command("gravity", "60.0", 1);
    Test_Check(GetGravity() == Core_GetDefaultGravity(), "core: /gravity refuses values past 50");
    Test_Command("gravity", "0.01", 1);
    Test_Check(Core_Near(GetGravity(), 0.01), "core: /gravity 0.01");
    new const hour = Clock_GetHour(), minute = Clock_GetMinute();
    Test_Command("worldtime", "3", 1);
    Test_Check(GetWorldTime() == 3 && Clock_GetHour() == 3, "core: /worldtime sets the clock and the world time");
    Test_Command("worldtime", "24", 1);
    Test_Check(Clock_GetHour() == 3, "core: /worldtime refuses 24");
    Clock_SetTime(hour, minute);
    Test_Command("toggle", "zonenames on", 1);
    Test_Check(GetConsoleVarAsBool("game.use_zone_names"), "core: /toggle zonenames on");
    Test_Command("toggle", "entryexits off", 1);
    Test_Check(!GetConsoleVarAsBool("game.use_entry_exit_markers"), "core: /toggle entryexits off");
    Test_Command("toggle", "entryexits on", 1);
    Test_Check(GetConsoleVarAsBool("game.use_entry_exit_markers"), "core: /toggle entryexits on (console variable)");
    Test_Command("chatradius", "25", 1);
    Test_Check(GetConsoleVarAsBool("game.use_chat_radius") && GetConsoleVarAsFloat("game.chat_radius") == 25.0, "core: /chatradius 25");
    Test_Command("chatradius", "off", 1);
    Test_Check(!GetConsoleVarAsBool("game.use_chat_radius"), "core: /chatradius off");
    Test_Command("gamemodetext", "Core command", 1);
    new mode[64];
    GetConsoleVarAsString("game.mode", mode);
    Test_Check(!strcmp(mode, "Core command"), "core: /gamemodetext");
    Test_Command("coredefaults", "", 1);
    Test_Check(GetWeather() == Core_GetDefaultWeather() && GetGravity() == Core_GetDefaultGravity() && !GetConsoleVarAsBool("game.use_zone_names"), "core: /coredefaults");

    Test_Command("timer", "start 5000 1", 1);
    Test_Command("timer", "start 50 1", 1);
    Test_Check(Core_CountTimers(1) == 1, "core: /timer start (and refuses 50 ms)");
    // Server rules need the network component (see tests_server.inc).
    new const bool:rules = IsValidServerRule("build");
    Test_Command("serverrule", "add core_cmd_rule hi", 1);
    Test_Check(IsValidServerRule("core_cmd_rule") == rules && Core_CountRules(1) == (rules ? 1 : 0), "core: /serverrule add");
    Test_Command("serverrule", "remove build", 1);
    Test_Check(IsValidServerRule("build") == rules, "core: /serverrule can't remove the build rule");
    Test_Command("property", "set hp 7", 1);
    Test_Check(Core_GetProperty(1, "hp") == 7, "core: /property set");
    Test_Command("pubvar", "set 12", 1);
    Test_Check(Core_PublicValue == 12, "core: /pubvar set");
    Core_PublicValue = 0;
    Test_Command("corecleanup", "", 1);
    Test_Check(Core_CountTimers(1) == 0 && !IsValidServerRule("core_cmd_rule") && Core_CountProperties(1) == 0, "core: /corecleanup releases everything");
    // OnPlaygroundCleanup runs in every module: use players nobody else tests with.
    new const owner = 40, other = 41;
    Test_ResetPlayer(owner);
    Test_ResetPlayer(other);
    Test_Command("settimer", "1000", owner);
    Test_Check(Core_GetSetTimerOwner() == owner, "core: /settimer 1000");
    Test_Command("settimer", "1000", other);
    Test_Check(Core_GetSetTimerOwner() == owner, "core: another player can't take the @timer");
    pawn_call_public("OnPlaygroundCleanup", "d", owner);
    Test_Check(Core_GetSetTimerOwner() == INVALID_PLAYER_ID, "core: OnPlaygroundCleanup stops the player's @timer");

    // Inputs that would make the natives raise runtime errors (or crash) are refused.
    Test_Command("clamp", "5 10 1", 1);
    Test_Command("strins", "50 x abc", 1);
    Test_Command("floatsqroot", "-4", 1);
    Test_Command("floatlog", "0 10", 1);
    Test_Command("floatmath", "-8 ^ 0.5", 1);
    Test_Command("cvttimestamp", "1735689599", 1);
    Test_Command("cvar", "maxplayers", 1);
    Test_Check(true, "core: refused inputs ran without runtime errors");
    return 1;
}

#include <pp_hooks>
hook OnTestBench()
{
    Core_TestCore();
    Core_TestFloat();
    Core_TestString();
    Core_TestTime();
    Core_TestTimers();
    Core_TestConsole();
    Core_TestMessages();
    Core_TestLookups();
    Core_TestServerConfig();
    Core_TestWorldSettings();
    Core_TestModule();
    Core_TestCommandResults();

    // Every command: level, and random input. Global settings changed by the
    // random input are put back afterwards.
    new bool:nick_chars[256];
    for (new c; c < sizeof(nick_chars); c++) nick_chars[c] = IsNickNameCharacterAllowed(c);
    new const hour = Clock_GetHour(), minute = Clock_GetMinute();
    for (new i; i < sizeof(Core_TestCommands); i++)
    {
        Test_CheckCommand(Core_TestCommands[i], ADMIN_LEVEL_NONE);
        // /delay blocks the server for up to 50 ms per call.
        Test_FuzzCommand(Core_TestCommands[i], !strcmp(Core_TestCommands[i], "delay") ? 10 : 50);
    }
    Core_ReleaseAll(0);
    Core_RestoreDefaults();
    Clock_SetTime(hour, minute);
    Core_PublicValue = 0;
    new bool:nick_restored = true;
    for (new c; c < sizeof(nick_chars); c++)
    {
        AllowNickNameCharacter(c, nick_chars[c]);
        if (IsNickNameCharacterAllowed(c) != nick_chars[c]) nick_restored = false;
    }
    Test_Check(nick_restored, "core: nickname characters restored after the command tests");
    Test_Check(Core_CountTimers(0) == 0 && Core_CountRules(0) == 0 && Core_CountProperties(0) == 0 && Core_GetSetTimerOwner() == INVALID_PLAYER_ID, "core: nothing left over after the command tests");

    Test_BeginAsync();
    pawn_call_public("Core_TestTimersAsync", "");
    return 0;
}
