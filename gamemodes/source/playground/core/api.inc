/*
    !        neufox's OMP Test Bench: Core Playground API
    *        Created by itsneufox

    ?        Description:
             What players make with the core commands (timers, server rules,
             properties, the script's @timer) and the server settings they can
             change. Everything a player makes is capped and released on
             OnPlaygroundCleanup (/cleanup, /corecleanup and disconnect).
*/
// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
#define CORE_MAX_TIMERS             (3)     // SetTimer timers per player
#define CORE_MAX_RULES              (3)     // server rules per player
#define CORE_MAX_PROPERTIES         (5)     // properties per player (integer and string ones together)
#define CORE_MAX_NAME               (24)    // rule and property names
#define CORE_MIN_TIMER_MS           (100)
#define CORE_MAX_TIMER_MS           (60000)
#define CORE_MAX_DELAY_MS           (50)    // delay() blocks the whole server
#define CORE_SETTIMER_FIRES         (5)     // @timer stops itself after this many calls
#define CORE_CONNECTNPC_COOLDOWN    (30000)
#define CORE_STRING_PROPERTY_BASE   (0x50470000) // string property IDs: base + playerid * 1000 + id

// /pubvar reads and writes this with getpubvar/setpubvar.
public Core_PublicValue = 0;

static Core_Timer[MAX_PLAYERS][CORE_MAX_TIMERS];
static Core_Rule[MAX_PLAYERS][CORE_MAX_RULES][CORE_MAX_NAME + 1];
static Core_Property[MAX_PLAYERS][CORE_MAX_PROPERTIES][CORE_MAX_NAME + 1];
static Core_StringProperty[MAX_PLAYERS][CORE_MAX_PROPERTIES]; // user IDs, -1 = free

static Core_SetTimerOwner = INVALID_PLAYER_ID;
static Core_SetTimerFires;
static Core_LastConnectNPC;

// Settings read at startup, so /coredefaults (and the tests) can put them back.
static Float:Core_DefaultGravity;
static Core_DefaultWeather;
static Core_DefaultModeText[64];
static Core_DefaultRestartTime; // whole seconds, see Core_GetModeRestartSeconds
static Float:Core_DefaultChatRadius;
static bool:Core_DefaultUseChatRadius;
static Float:Core_DefaultMarkerRadius;
static bool:Core_DefaultUseMarkerRadius;
static Float:Core_DefaultNameTagDistance;
static Core_DefaultMarkerMode;
static bool:Core_DefaultToggle[10];

forward Core_OnPlayerTimer(playerid, slot);
forward Core_Echo(playerid, value);
forward @timer();

// ==============================================================================================================================================================
// Toggles (/toggle): one setter native and one way to read it back each
// ==============================================================================================================================================================
enum
{
    CORE_TOGGLE_NAMETAGS,
    CORE_TOGGLE_CHATFILTER,
    CORE_TOGGLE_STUNTBONUS,
    CORE_TOGGLE_ADMINTELEPORT,
    CORE_TOGGLE_INTERIORWEAPONS,
    CORE_TOGGLE_ALLANIMATIONS,
    CORE_TOGGLE_ZONENAMES,
    CORE_TOGGLE_ENTRYEXITS,
    CORE_TOGGLE_NAMETAGLOS,
    CORE_TOGGLE_PEDANIMS
}

static const Core_ToggleNames[][] =
{
    "nametags", "chatfilter", "stuntbonus", "adminteleport", "interiorweapons",
    "allanimations", "zonenames", "entryexits", "nametaglos", "pedanims"
};

// The console variable each toggle is stored in (open.mp config.json names).
static const Core_ToggleVars[][] =
{
    "game.use_nametags", "chat_input_filter", "game.use_stunt_bonuses", "rcon.allow_teleport", "game.allow_interior_weapons",
    "game.use_all_animations", "game.use_zone_names", "game.use_entry_exit_markers", "game.use_nametag_los", "game.use_player_ped_anims"
};

stock Core_GetToggleCount()
{
    return sizeof(Core_ToggleNames);
}

stock Core_GetToggleName(const toggle, name[], const size = sizeof(name))
{
    if (!(0 <= toggle < sizeof(Core_ToggleNames)))
    {
        name[0] = EOS;
        return 0;
    }
    return strcopy(name, Core_ToggleNames[toggle], size);
}

// Returns the toggle index for a name, or -1.
stock Core_FindToggle(const name[])
{
    for (new i; i < sizeof(Core_ToggleNames); i++)
    {
        if (name[0] && !strcmp(name, Core_ToggleNames[i], true))
        {
            return i;
        }
    }
    return -1;
}

stock bool:Core_GetToggle(const toggle)
{
    switch (toggle)
    {
        case CORE_TOGGLE_CHATFILTER: return ChatTextReplacementToggled();
        case CORE_TOGGLE_ADMINTELEPORT: return IsAdminTeleportAllowed();
        case CORE_TOGGLE_INTERIORWEAPONS: return AreInteriorWeaponsAllowed();
        case CORE_TOGGLE_ALLANIMATIONS: return AreAllAnimationsEnabled();
    }
    if (!(0 <= toggle < sizeof(Core_ToggleVars)))
    {
        return false;
    }
    // No getter native for these: they're kept in the server config.
    return GetConsoleVarAsBool(Core_ToggleVars[toggle]);
}

// Sets a boolean console variable ("game.use_nametag_los 1").
stock bool:Core_SetConsoleBool(const name[], const bool:value)
{
    new command[64];
    format(command, sizeof(command), "%s %d", name, value ? 1 : 0);
    return SendRconCommand(command);
}

// Three of these natives only switch the setting one way. Switching it back
// goes through the console variable, like the server's own config does.
stock bool:Core_SetToggle(const toggle, const bool:enable)
{
    switch (toggle)
    {
        case CORE_TOGGLE_NAMETAGS: ShowNameTags(enable);
        case CORE_TOGGLE_CHATFILTER: ToggleChatTextReplacement(enable);
        case CORE_TOGGLE_STUNTBONUS: EnableStuntBonusForAll(enable);
        case CORE_TOGGLE_ADMINTELEPORT: AllowAdminTeleport(enable);
        case CORE_TOGGLE_INTERIORWEAPONS: AllowInteriorWeapons(enable);
        case CORE_TOGGLE_ALLANIMATIONS: EnableAllAnimations(enable);
        case CORE_TOGGLE_ZONENAMES: EnableZoneNames(enable);
        case CORE_TOGGLE_ENTRYEXITS:
        {
            if (enable) Core_SetConsoleBool(Core_ToggleVars[toggle], true);
            else DisableInteriorEnterExits();
        }
        case CORE_TOGGLE_NAMETAGLOS:
        {
            if (enable) Core_SetConsoleBool(Core_ToggleVars[toggle], true);
            else DisableNameTagLOS();
        }
        case CORE_TOGGLE_PEDANIMS:
        {
            if (enable) UsePlayerPedAnims();
            else Core_SetConsoleBool(Core_ToggleVars[toggle], false);
        }
        default: return false;
    }
    return true;
}

// ==============================================================================================================================================================
// Console variables (/cvar)
//
// GetConsoleVarAsString crashes the server when given a SA-MP name of a
// variable that isn't a string (like "maxplayers"), so /cvar only reads this list.
// ==============================================================================================================================================================
enum
{
    CORE_CVAR_STRING,
    CORE_CVAR_INT,
    CORE_CVAR_FLOAT,
    CORE_CVAR_BOOL
}

static const Core_CvarNames[][] =
{
    "name", "game.mode", "game.map", "language", "website", "password",
    "max_players", "max_bots", "game.weather", "game.time", "game.player_marker_mode", "game.vehicle_respawn_time", "network.port",
    "game.gravity", "game.chat_radius", "game.nametag_draw_radius", "game.player_marker_draw_radius", "sleep",
    "game.use_nametags", "game.use_nametag_los", "game.use_entry_exit_markers", "game.use_player_ped_anims", "game.use_stunt_bonuses",
    "game.use_zone_names", "game.use_chat_radius", "game.use_player_marker_draw_radius", "game.allow_interior_weapons",
    "game.use_all_animations", "rcon.allow_teleport", "chat_input_filter", "announce"
};

static const Core_CvarTypes[] =
{
    CORE_CVAR_STRING, CORE_CVAR_STRING, CORE_CVAR_STRING, CORE_CVAR_STRING, CORE_CVAR_STRING, CORE_CVAR_STRING,
    CORE_CVAR_INT, CORE_CVAR_INT, CORE_CVAR_INT, CORE_CVAR_INT, CORE_CVAR_INT, CORE_CVAR_INT, CORE_CVAR_INT,
    CORE_CVAR_FLOAT, CORE_CVAR_FLOAT, CORE_CVAR_FLOAT, CORE_CVAR_FLOAT, CORE_CVAR_FLOAT,
    CORE_CVAR_BOOL, CORE_CVAR_BOOL, CORE_CVAR_BOOL, CORE_CVAR_BOOL, CORE_CVAR_BOOL,
    CORE_CVAR_BOOL, CORE_CVAR_BOOL, CORE_CVAR_BOOL, CORE_CVAR_BOOL,
    CORE_CVAR_BOOL, CORE_CVAR_BOOL, CORE_CVAR_BOOL, CORE_CVAR_BOOL
};

stock Core_GetCvarCount()
{
    return sizeof(Core_CvarNames);
}

// Returns the list index for a console variable name, or -1.
stock Core_FindCvar(const name[])
{
    for (new i; i < sizeof(Core_CvarNames); i++)
    {
        if (name[0] && !strcmp(name, Core_CvarNames[i], true))
        {
            return i;
        }
    }
    return -1;
}

stock Core_GetCvarName(const index, name[], const size = sizeof(name))
{
    if (!(0 <= index < sizeof(Core_CvarNames)))
    {
        name[0] = EOS;
        return 0;
    }
    return strcopy(name, Core_CvarNames[index], size);
}

stock Core_GetCvarType(const index)
{
    return (0 <= index < sizeof(Core_CvarTypes)) ? Core_CvarTypes[index] : -1;
}

// Writes the value of list entry `index` as text. The password is never shown.
stock bool:Core_FormatCvar(const index, output[], const size = sizeof(output))
{
    output[0] = EOS;
    if (!(0 <= index < sizeof(Core_CvarNames)))
    {
        return false;
    }
    switch (Core_CvarTypes[index])
    {
        case CORE_CVAR_STRING:
        {
            if (!strcmp(Core_CvarNames[index], "password"))
            {
                new value[64];
                format(output, size, "%s", GetConsoleVarAsString("password", value) ? "(set, hidden)" : "(none)");
            }
            else
            {
                GetConsoleVarAsString(Core_CvarNames[index], output, size);
            }
        }
        case CORE_CVAR_INT: format(output, size, "%d", GetConsoleVarAsInt(Core_CvarNames[index]));
        case CORE_CVAR_FLOAT: format(output, size, "%.4f", GetConsoleVarAsFloat(Core_CvarNames[index]));
        case CORE_CVAR_BOOL: format(output, size, "%s", GetConsoleVarAsBool(Core_CvarNames[index]) ? "true" : "false");
    }
    return true;
}

// ==============================================================================================================================================================
// Defaults
// ==============================================================================================================================================================
stock Core_SaveDefaults()
{
    Core_DefaultGravity = GetGravity();
    Core_DefaultWeather = GetWeather();
    GetConsoleVarAsString("game.mode", Core_DefaultModeText, sizeof(Core_DefaultModeText));
    Core_DefaultRestartTime = Core_GetModeRestartSeconds();
    Core_DefaultChatRadius = GetConsoleVarAsFloat("game.chat_radius");
    Core_DefaultUseChatRadius = GetConsoleVarAsBool("game.use_chat_radius");
    Core_DefaultMarkerRadius = GetConsoleVarAsFloat("game.player_marker_draw_radius");
    Core_DefaultUseMarkerRadius = GetConsoleVarAsBool("game.use_player_marker_draw_radius");
    Core_DefaultNameTagDistance = GetConsoleVarAsFloat("game.nametag_draw_radius");
    Core_DefaultMarkerMode = GetConsoleVarAsInt("game.player_marker_mode");
    for (new i; i < sizeof(Core_DefaultToggle); i++)
    {
        Core_DefaultToggle[i] = Core_GetToggle(i);
    }
    return 1;
}

// Puts every setting the core commands change back to how it was at startup
// (the world time belongs to server/clock and isn't touched).
stock Core_RestoreDefaults()
{
    SetGravity(Core_DefaultGravity);
    SetWeather(Core_DefaultWeather);
    SetGameModeText("%s", Core_DefaultModeText);
    if (Core_DefaultRestartTime > 0)
    {
        SetModeRestartTime(float(Core_DefaultRestartTime));
    }
    LimitGlobalChatRadius(Core_DefaultChatRadius);
    Core_SetConsoleBool("game.use_chat_radius", Core_DefaultUseChatRadius);
    LimitPlayerMarkerRadius(Core_DefaultMarkerRadius);
    Core_SetConsoleBool("game.use_player_marker_draw_radius", Core_DefaultUseMarkerRadius);
    SetNameTagDrawDistance(Core_DefaultNameTagDistance);
    ShowPlayerMarkers(PLAYER_MARKERS_MODE:Core_DefaultMarkerMode);
    for (new i; i < sizeof(Core_DefaultToggle); i++)
    {
        if (Core_GetToggle(i) != Core_DefaultToggle[i])
        {
            Core_SetToggle(i, Core_DefaultToggle[i]);
        }
    }
    return 1;
}

// GetModeRestartTime is declared Float: but open.mp 1.6.7 returns whole
// seconds as a plain integer (12 comes back as the bits 0x0000000C).
stock Core_GetModeRestartSeconds()
{
    return _:GetModeRestartTime();
}

stock Core_GetDefaultRestartSeconds()
{
    return Core_DefaultRestartTime;
}

stock Float:Core_GetDefaultGravity()
{
    return Core_DefaultGravity;
}

stock Core_GetDefaultWeather()
{
    return Core_DefaultWeather;
}

stock Core_GetDefaultModeText(output[], const size = sizeof(output))
{
    return strcopy(output, Core_DefaultModeText, size);
}

// ==============================================================================================================================================================
// Names (rules and properties)
// ==============================================================================================================================================================

// Rule and property names: 1-24 letters, digits or underscores.
stock bool:Core_IsValidName(const name[])
{
    new const length = strlen(name);
    if (!(1 <= length <= CORE_MAX_NAME))
    {
        return false;
    }
    for (new i; i < length; i++)
    {
        new const c = name[i];
        if (!(('a' <= c <= 'z') || ('A' <= c <= 'Z') || ('0' <= c <= '9') || c == '_'))
        {
            return false;
        }
    }
    return true;
}

// ==============================================================================================================================================================
// Timers (/timer)
// ==============================================================================================================================================================
stock Core_GetTimer(const playerid, const slot)
{
    if (!(0 <= playerid < MAX_PLAYERS) || !(0 <= slot < CORE_MAX_TIMERS))
    {
        return INVALID_TIMER;
    }
    return Core_Timer[playerid][slot];
}

stock Core_CountTimers(const playerid)
{
    new count;
    for (new slot; slot < CORE_MAX_TIMERS; slot++)
    {
        if (Core_GetTimer(playerid, slot) != INVALID_TIMER) count++;
    }
    return count;
}

// Returns the slot holding `timerid` for this player, or -1.
stock Core_FindTimer(const playerid, const timerid)
{
    if (timerid == INVALID_TIMER) return -1;
    for (new slot; slot < CORE_MAX_TIMERS; slot++)
    {
        if (Core_GetTimer(playerid, slot) == timerid) return slot;
    }
    return -1;
}

// Starts a timer that messages the player. Returns its ID, or INVALID_TIMER
// (bad player, bad interval or no free slot).
stock Core_StartTimer(const playerid, const interval, const bool:repeating)
{
    if (!(0 <= playerid < MAX_PLAYERS) || !(CORE_MIN_TIMER_MS <= interval <= CORE_MAX_TIMER_MS))
    {
        return INVALID_TIMER;
    }
    for (new slot; slot < CORE_MAX_TIMERS; slot++)
    {
        if (Core_Timer[playerid][slot] == INVALID_TIMER)
        {
            Core_Timer[playerid][slot] = SetTimerEx("Core_OnPlayerTimer", interval, repeating, "dd", playerid, slot);
            return Core_Timer[playerid][slot];
        }
    }
    return INVALID_TIMER;
}

// Kills one of the player's timers. Other timers (other players', other
// modules') can't be killed this way.
stock bool:Core_KillTimer(const playerid, const timerid)
{
    new const slot = Core_FindTimer(playerid, timerid);
    if (slot == -1)
    {
        return false;
    }
    KillTimer(timerid);
    Core_Timer[playerid][slot] = INVALID_TIMER;
    return true;
}

stock Core_KillTimers(const playerid)
{
    for (new slot; slot < CORE_MAX_TIMERS; slot++)
    {
        Core_KillTimer(playerid, Core_GetTimer(playerid, slot));
    }
    return 1;
}

public Core_OnPlayerTimer(playerid, slot)
{
    if (!(0 <= playerid < MAX_PLAYERS) || !(0 <= slot < CORE_MAX_TIMERS))
    {
        return 0;
    }
    new const timerid = Core_Timer[playerid][slot];
    if (timerid == INVALID_TIMER)
    {
        return 0;
    }
    new const bool:repeating = IsRepeatingTimer(timerid);
    SendInfoMessage(playerid, "Timer %d fired (%s, every %d ms).", timerid, repeating ? "repeating" : "once", GetTimerInterval(timerid));
    if (!repeating)
    {
        Core_Timer[playerid][slot] = INVALID_TIMER;
    }
    return 1;
}

// ==============================================================================================================================================================
// The script's @timer (settimer from time.inc)
// ==============================================================================================================================================================
stock Core_GetSetTimerOwner()
{
    return Core_SetTimerOwner;
}

// How many times @timer ran since the last settimer.
stock Core_GetSetTimerFires()
{
    return Core_SetTimerFires;
}

// Starts (or with 0 ms stops) the script's single settimer timer.
stock bool:Core_SetScriptTimer(const playerid, const milliseconds, const bool:singleshot)
{
    if (milliseconds != 0 && !(CORE_MIN_TIMER_MS <= milliseconds <= CORE_MAX_TIMER_MS))
    {
        return false;
    }
    settimer(milliseconds, singleshot);
    Core_SetTimerOwner = milliseconds ? playerid : INVALID_PLAYER_ID;
    Core_SetTimerFires = 0;
    return true;
}

public @timer()
{
    Core_SetTimerFires++;
    if (Core_SetTimerOwner != INVALID_PLAYER_ID)
    {
        SendInfoMessage(Core_SetTimerOwner, "@timer called (%d of %d).", Core_SetTimerFires, CORE_SETTIMER_FIRES);
    }
    if (Core_SetTimerFires >= CORE_SETTIMER_FIRES)
    {
        settimer(0);
        Core_SetTimerOwner = INVALID_PLAYER_ID;
    }
    return 1;
}

// ==============================================================================================================================================================
// CallLocalFunction / CallRemoteFunction target
// ==============================================================================================================================================================
public Core_Echo(playerid, value)
{
    #pragma unused playerid
    return value * 2;
}

// ==============================================================================================================================================================
// Server rules (/serverrule)
// ==============================================================================================================================================================
stock Core_FindRule(const playerid, const name[])
{
    if (!(0 <= playerid < MAX_PLAYERS)) return -1;
    for (new slot; slot < CORE_MAX_RULES; slot++)
    {
        if (Core_Rule[playerid][slot][0] && !strcmp(Core_Rule[playerid][slot], name))
        {
            return slot;
        }
    }
    return -1;
}

stock Core_CountRules(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS)) return 0;
    new count;
    for (new slot; slot < CORE_MAX_RULES; slot++)
    {
        if (Core_Rule[playerid][slot][0]) count++;
    }
    return count;
}

// Adds a new rule owned by the player. Rules that already exist (the build
// rules, other players' rules) are refused.
stock bool:Core_AddRule(const playerid, const name[], const value[])
{
    if (!(0 <= playerid < MAX_PLAYERS) || !Core_IsValidName(name) || IsValidServerRule(name))
    {
        return false;
    }
    for (new slot; slot < CORE_MAX_RULES; slot++)
    {
        if (!Core_Rule[playerid][slot][0])
        {
            if (!AddServerRule(name, "%s", value))
            {
                return false;
            }
            strcopy(Core_Rule[playerid][slot], name, CORE_MAX_NAME + 1);
            return true;
        }
    }
    return false;
}

stock bool:Core_SetRule(const playerid, const name[], const value[])
{
    if (Core_FindRule(playerid, name) == -1)
    {
        return false;
    }
    return SetServerRule(name, "%s", value);
}

stock bool:Core_RemoveRule(const playerid, const name[])
{
    new const slot = Core_FindRule(playerid, name);
    if (slot == -1)
    {
        return false;
    }
    RemoveServerRule(name);
    Core_Rule[playerid][slot][0] = EOS;
    return true;
}

stock Core_RemoveRules(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS)) return 0;
    for (new slot; slot < CORE_MAX_RULES; slot++)
    {
        if (Core_Rule[playerid][slot][0])
        {
            RemoveServerRule(Core_Rule[playerid][slot]);
            Core_Rule[playerid][slot][0] = EOS;
        }
    }
    return 1;
}

// ==============================================================================================================================================================
// Properties (/property, /propertystr)
//
// Properties are shared by every script, so each player's names get a
// "pg<playerid>_" prefix and string property IDs an offset.
// ==============================================================================================================================================================
stock Core_GetPropertyKey(const playerid, const name[], key[], const size = sizeof(key))
{
    return format(key, size, "pg%d_%s", playerid, name);
}

stock Core_GetStringPropertyKey(const playerid, const id)
{
    return CORE_STRING_PROPERTY_BASE + playerid * 1000 + id;
}

stock Core_CountProperties(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS)) return 0;
    new count;
    for (new slot; slot < CORE_MAX_PROPERTIES; slot++)
    {
        if (Core_Property[playerid][slot][0]) count++;
        if (Core_StringProperty[playerid][slot] != -1) count++;
    }
    return count;
}

static stock Core_FindProperty(const playerid, const name[])
{
    for (new slot; slot < CORE_MAX_PROPERTIES; slot++)
    {
        if (Core_Property[playerid][slot][0] && !strcmp(Core_Property[playerid][slot], name))
        {
            return slot;
        }
    }
    return -1;
}

static stock Core_FindStringProperty(const playerid, const id)
{
    for (new slot; slot < CORE_MAX_PROPERTIES; slot++)
    {
        if (Core_StringProperty[playerid][slot] == id)
        {
            return slot;
        }
    }
    return -1;
}

// Stores an integer property. Returns false for a bad name or when the
// player already has CORE_MAX_PROPERTIES.
stock bool:Core_SetProperty(const playerid, const name[], const value)
{
    if (!(0 <= playerid < MAX_PLAYERS) || !Core_IsValidName(name))
    {
        return false;
    }
    new slot = Core_FindProperty(playerid, name);
    if (slot == -1)
    {
        if (Core_CountProperties(playerid) >= CORE_MAX_PROPERTIES) return false;
        for (slot = 0; slot < CORE_MAX_PROPERTIES; slot++)
        {
            if (!Core_Property[playerid][slot][0]) break;
        }
        strcopy(Core_Property[playerid][slot], name, CORE_MAX_NAME + 1);
    }
    new key[CORE_MAX_NAME + 16];
    Core_GetPropertyKey(playerid, name, key);
    setproperty(.name = key, .value = value);
    return true;
}

stock bool:Core_PropertyExists(const playerid, const name[])
{
    if (!(0 <= playerid < MAX_PLAYERS) || !Core_IsValidName(name)) return false;
    new key[CORE_MAX_NAME + 16];
    Core_GetPropertyKey(playerid, name, key);
    return existproperty(.name = key);
}

stock Core_GetProperty(const playerid, const name[])
{
    if (!(0 <= playerid < MAX_PLAYERS) || !Core_IsValidName(name)) return 0;
    new key[CORE_MAX_NAME + 16];
    Core_GetPropertyKey(playerid, name, key);
    return getproperty(.name = key);
}

// Returns what deleteproperty returned (the old value, 0 if there was none).
stock Core_DeleteProperty(const playerid, const name[])
{
    if (!(0 <= playerid < MAX_PLAYERS) || !Core_IsValidName(name)) return 0;
    new const slot = Core_FindProperty(playerid, name);
    if (slot != -1) Core_Property[playerid][slot][0] = EOS;
    new key[CORE_MAX_NAME + 16];
    Core_GetPropertyKey(playerid, name, key);
    return deleteproperty(.name = key);
}

stock bool:Core_SetStringProperty(const playerid, const id, const text[])
{
    if (!(0 <= playerid < MAX_PLAYERS) || !(0 <= id < 1000))
    {
        return false;
    }
    new slot = Core_FindStringProperty(playerid, id);
    if (slot == -1)
    {
        if (Core_CountProperties(playerid) >= CORE_MAX_PROPERTIES) return false;
        slot = Core_FindStringProperty(playerid, -1);
        Core_StringProperty[playerid][slot] = id;
    }
    setproperty(0, "", Core_GetStringPropertyKey(playerid, id), text);
    return true;
}

// Unpacks the string property into `output`. Returns false if there is none.
stock bool:Core_GetStringProperty(const playerid, const id, output[], const size = sizeof(output))
{
    output[0] = EOS;
    if (!(0 <= playerid < MAX_PLAYERS) || !(0 <= id < 1000)) return false;
    new const key = Core_GetStringPropertyKey(playerid, id);
    if (!existproperty(0, "", key)) return false;
    new packed[128 char];
    getproperty(0, "", key, packed);
    strunpack(output, packed, size);
    return true;
}

stock bool:Core_DeleteStringProperty(const playerid, const id)
{
    if (!(0 <= playerid < MAX_PLAYERS) || !(0 <= id < 1000)) return false;
    new const slot = Core_FindStringProperty(playerid, id);
    if (slot != -1) Core_StringProperty[playerid][slot] = -1;
    new const key = Core_GetStringPropertyKey(playerid, id);
    if (!existproperty(0, "", key)) return false;
    deleteproperty(0, "", key);
    return true;
}

stock Core_DeleteProperties(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS)) return 0;
    for (new slot; slot < CORE_MAX_PROPERTIES; slot++)
    {
        if (Core_Property[playerid][slot][0])
        {
            new name[CORE_MAX_NAME + 1];
            strcopy(name, Core_Property[playerid][slot]);
            Core_DeleteProperty(playerid, name);
        }
        if (Core_StringProperty[playerid][slot] != -1)
        {
            Core_DeleteStringProperty(playerid, Core_StringProperty[playerid][slot]);
        }
    }
    return 1;
}

// ==============================================================================================================================================================
// ConnectNPC (/connectnpc)
// ==============================================================================================================================================================

// Returns how many ms are left before /connectnpc can be used again (0 = now).
stock Core_GetConnectNPCCooldown()
{
    if (!Core_LastConnectNPC) return 0;
    new const left = CORE_CONNECTNPC_COOLDOWN - (GetTickCount() - Core_LastConnectNPC);
    return left > 0 ? left : 0;
}

// The name is made here, never from player input: open.mp hands it to a shell.
stock Core_ConnectNPC(const playerid)
{
    Core_LastConnectNPC = GetTickCount();
    if (!Core_LastConnectNPC) Core_LastConnectNPC = 1;
    new name[MAX_PLAYER_NAME + 1];
    format(name, sizeof(name), "PG_Bot_%d", playerid);
    return ConnectNPC(name, "idle");
}

// ==============================================================================================================================================================
// Players
// ==============================================================================================================================================================
stock Core_ResetPlayer(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS)) return 0;
    for (new slot; slot < CORE_MAX_TIMERS; slot++) Core_Timer[playerid][slot] = INVALID_TIMER;
    for (new slot; slot < CORE_MAX_RULES; slot++) Core_Rule[playerid][slot][0] = EOS;
    for (new slot; slot < CORE_MAX_PROPERTIES; slot++)
    {
        Core_Property[playerid][slot][0] = EOS;
        Core_StringProperty[playerid][slot] = -1;
    }
    return 1;
}

// Releases everything the player made with the core commands.
stock Core_ReleaseAll(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS)) return 0;
    Core_KillTimers(playerid);
    Core_RemoveRules(playerid);
    Core_DeleteProperties(playerid);
    if (Core_SetTimerOwner == playerid)
    {
        Core_SetScriptTimer(playerid, 0, false);
    }
    return 1;
}

stock Core_InitPlayers()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        Core_ResetPlayer(playerid);
    }
    return 1;
}
