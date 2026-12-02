/*
    ================================================================================
    Textdraw Studio (filterscript)
    ================================================================================

    An in-game textdraw editor, ported from devbluen's Textdraw Studio
    (https://github.com/devbluen/textdraw-studio, a standalone open.mp
    gamemode) with the author's permission; see tdstudio/NOTICE.

        /tdstudio       enter the studio, or leave it
        /tdmouse        show/hide the cursor while editing

    Everyone can use it. While editing, a player is alone in virtual world
    12000 + playerid and is put back where they were when they leave.
    Projects are saved in scriptfiles/tdstudio.db (SQLite); players who open
    the same project edit it together.

    Nothing here creates a global textdraw: the editor's UI and every element
    of a design are player textdraws, one copy per session member.

    Source (filterscripts/tdstudio/, one flat folder):
        core_*.inc  glue written for the port (players in the studio,
                    dialogs, clicks, player textdraw rendering, events,
                    self-test)
        the rest    upstream's editor (gamemodes/src), adapted; the first
                    line of each file names its upstream file. Export,
                    import, the login screen, the other languages and the
                    version check are not included.

    How to use it: filterscripts/tdstudio.md
*/

#define FILTERSCRIPT

// Includes are found through qawno/include (every build passes -iqawno/include):
// with -Z+ the compiler does not resolve "relative" includes again on its
// second pass, <../../filterscripts/...> works from any directory.

#include <open.mp>
#include <../../gamemodes/source/dependencies/crashdetect>

// Dialog bodies (4096 cells) are built on the stack; the default stack is too small.
#pragma dynamic 32768

#define TDS_LOADED_TAG      "[TDSTUDIO]"

// The studio must never touch the shared global textdraw pool. Any use of
// the global textdraw API below this line fails to compile.
#define TextDrawCreate(          TDS_GLOBAL_TEXTDRAWS_ARE_NOT_ALLOWED(
#define TextDrawShowForPlayer(   TDS_GLOBAL_TEXTDRAWS_ARE_NOT_ALLOWED(
#define TextDrawShowForAll(      TDS_GLOBAL_TEXTDRAWS_ARE_NOT_ALLOWED(

// upstream's y_hooks return values (see core_events.inc)
#define Y_HOOKS_CONTINUE_RETURN_1   (1)
#define Y_HOOKS_BREAK_RETURN_1      (-2)

            // Port glue: formatting
#include <../../filterscripts/tdstudio/core_va>

            // Upstream: constants, language keys and the enums everything uses
#include <../../filterscripts/tdstudio/util_variables>
#include <../../filterscripts/tdstudio/lang_keys>
#include <../../filterscripts/tdstudio/tb_type_align>
#include <../../filterscripts/tdstudio/tb_type_button>
#include <../../filterscripts/tdstudio/tb_type_font>
#include <../../filterscripts/tdstudio/tb_type_type>
#include <../../filterscripts/tdstudio/tb_type_mode>
#include <../../filterscripts/tdstudio/tb_type_key>
#include <../../filterscripts/tdstudio/sb_types>
#include <../../filterscripts/tdstudio/core_forwards>

            // Port glue: players in the studio, dialogs, clicks
#include <../../filterscripts/tdstudio/core_studio>
#include <../../filterscripts/tdstudio/ss_header>
#include <../../filterscripts/tdstudio/core_dialog>
#include <../../filterscripts/tdstudio/core_click>

            // Upstream: utilities
#include <../../filterscripts/tdstudio/util_functions>
#include <../../filterscripts/tdstudio/lang_lang>
#include <../../filterscripts/tdstudio/util_times>
#include <../../filterscripts/tdstudio/util_interaction>
#include <../../filterscripts/tdstudio/db_tables>
#include <../../filterscripts/tdstudio/db_connection>
#include <../../filterscripts/tdstudio/util_web_colors>
#include <../../filterscripts/tdstudio/misc_camera>
#include <../../filterscripts/tdstudio/misc_logger>
#include <../../filterscripts/tdstudio/misc_message>

            // Upstream: taskbar
#include <../../filterscripts/tdstudio/tb_header>
#include <../../filterscripts/tdstudio/tb_buttons>
#include <../../filterscripts/tdstudio/tb_textdraw>
#include <../../filterscripts/tdstudio/tb_textdrawUpdate>
#include <../../filterscripts/tdstudio/tb_key>
#include <../../filterscripts/tdstudio/tb_message>
#include <../../filterscripts/tdstudio/tb_project_create>
#include <../../filterscripts/tdstudio/tb_project_list>
#include <../../filterscripts/tdstudio/tb_project_management>
#include <../../filterscripts/tdstudio/tb_project_copy>
#include <../../filterscripts/tdstudio/tb_btn_list>
#include <../../filterscripts/tdstudio/tb_btn_position_and_size>
#include <../../filterscripts/tdstudio/tb_btn_create>
#include <../../filterscripts/tdstudio/tb_btn_delete>
#include <../../filterscripts/tdstudio/tb_btn_trash>
#include <../../filterscripts/tdstudio/tb_btn_rollback>
#include <../../filterscripts/tdstudio/tb_btn_mode>
#include <../../filterscripts/tdstudio/tb_btn_font>
#include <../../filterscripts/tdstudio/tb_btn_text>
#include <../../filterscripts/tdstudio/tb_btn_align>
#include <../../filterscripts/tdstudio/tb_btn_proportion>
#include <../../filterscripts/tdstudio/tb_btn_box>
#include <../../filterscripts/tdstudio/tb_btn_selectable>
#include <../../filterscripts/tdstudio/tb_btn_colors>
#include <../../filterscripts/tdstudio/tb_btn_copy>
#include <../../filterscripts/tdstudio/tb_btn_outline>
#include <../../filterscripts/tdstudio/tb_btn_shadow>
#include <../../filterscripts/tdstudio/tb_btn_model>
#include <../../filterscripts/tdstudio/tb_btn_groups>
#include <../../filterscripts/tdstudio/tb_btn_settings>
#include <../../filterscripts/tdstudio/tb_moviment>
#include <../../filterscripts/tdstudio/tb_update>
#include <../../filterscripts/tdstudio/tb_views_default>
#include <../../filterscripts/tdstudio/tb_taskbar>

            // Upstream: the design (sessions, elements, groups, history)
#include <../../filterscripts/tdstudio/ss_general>
#include <../../filterscripts/tdstudio/ss_history>
#include <../../filterscripts/tdstudio/ss_td_circleDraw>
#include <../../filterscripts/tdstudio/ss_td_roundedBox>
#include <../../filterscripts/tdstudio/ss_td>
#include <../../filterscripts/tdstudio/ss_tdData>
#include <../../filterscripts/tdstudio/ss_tdTrash>
#include <../../filterscripts/tdstudio/ss_tdColorPick>
#include <../../filterscripts/tdstudio/ss_td_circleConfig>
#include <../../filterscripts/tdstudio/ss_groups>
#include <../../filterscripts/tdstudio/ss_groupsData>
#include <../../filterscripts/tdstudio/ss_player>
#include <../../filterscripts/tdstudio/ss_playerData>
#include <../../filterscripts/tdstudio/ss_groups_list>
#include <../../filterscripts/tdstudio/ss_groups_items>
#include <../../filterscripts/tdstudio/ss_groups_draws>
#include <../../filterscripts/tdstudio/ss_session>

            // Upstream: sprite browser
#include <../../filterscripts/tdstudio/sb_views_default>
#include <../../filterscripts/tdstudio/sb_instance>
#include <../../filterscripts/tdstudio/sb_spriteBrowser>

            // Port glue: player textdraws for the design, event dispatch, self-test
#include <../../filterscripts/tdstudio/core_render>
#include <../../filterscripts/tdstudio/core_events>
#include <../../filterscripts/tdstudio/core_selftest>

            // Commands: the gamemode's Pawn.CMD include
#include <../../gamemodes/source/dependencies/Pawn.CMD>

//==============================================================================================================================================================
//
// Callbacks
//
//==============================================================================================================================================================

forward TdsStudio_SelfTest(step);
forward TdsStudio_Start();

static bool:TdsReady;

public OnFilterScriptInit()
{
    // Self-test first, on its own database file (core_selftest.inc). Each
    // step is its own callback so none trips crashdetect's long-callback
    // warning. Nobody can enter the studio until TdsStudio_Start has run.
    fremove(TDS_SELFTEST_DB);
    if (!Connection_Open(TDS_SELFTEST_DB))
        return 1;

    // The simulated editor does in a second what players do in an hour;
    // crashdetect would report the busier ticks as long callbacks.
    DisableCrashDetectLongCall();

    SetTimerEx("TdsStudio_SelfTest", 1, false, "i", 0);

    // If a self-test step dies on a runtime error, open the studio anyway
    // (the result line then says FAILED).
    SetTimer("TdsStudio_Start", 20000, false);
    return 1;
}

public TdsStudio_SelfTest(step)
{
    if (step == 0)
    {
        TdsSelfTest_Run();
        TdsSelfTest_FuzzBegin();
    }
    else if (step <= TDS_FUZZ_STEPS)
        TdsSelfTest_FuzzStep();
    else
    {
        TdsSelfTest_FuzzEnd();
        TdsSelfTest_SetDone();
        Connection_Close();
        fremove(TDS_SELFTEST_DB);
        fremove(TDS_SELFTEST_DB"-wal");
        fremove(TDS_SELFTEST_DB"-shm");
        SetTimer("TdsStudio_Start", 1, false);
        return 1;
    }

    SetTimerEx("TdsStudio_SelfTest", 1, false, "i", step + 1);
    return 1;
}

public TdsStudio_Start()
{
    if (TdsReady)
        return 1;

    EnableCrashDetectLongCall();

    // Normally the self-test has finished and closed its database; after a
    // failed step, clean up what it left.
    if (TdsSelfTest_Running())
    {
        TdsSelfTest_Abort();
        Connection_Close();
        fremove(TDS_SELFTEST_DB);
    }

    if (!Connection_Open())
        return 1;

    new sprites = SpriteBrowser_Seed();
    new bool:icons = TaskBar_LoadIcons();
    new checks = TdsSelfTest_Result();
    TdsReady = true;

    printf(TDS_LOADED_TAG " Textdraw Studio "STUDIO_VERSION" loaded: %d sprites, taskbar icons %s, self-test %s (%d checks, %d simulated actions), %d sessions x %d textdraws, 0 global textdraws",
        sprites, icons ? ("served via artwork") : ("off (text labels)"), checks > 0 ? ("passed") : ("FAILED"), checks > 0 ? checks : -checks,
        TdsSelfTest_FuzzActions(), TDS_MAX_SESSIONS, TDS_MAX_ELEMENTS);
    return 1;
}

public OnFilterScriptExit()
{
    for (new slot = 0; slot < TDS_MAX_EDITORS; slot++)
    {
        new playerid = Studio_SlotPlayer(slot);
        if (playerid != INVALID_PLAYER_ID)
            Studio_Leave(playerid);
    }
    Connection_Close();
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    if (Studio_IsIn(playerid))
        Studio_Leave(playerid, false);
    Interaction_Reset(playerid);
    return 1;
}

// Dying ends the editing (world and clock are put back); the gamemode
// respawns the player as usual.
public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    if (Studio_IsIn(playerid))
        Studio_Leave(playerid);
    return 1;
}

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    return Dialog_HandleResponse(playerid, dialogid, response, listitem, inputtext) ? 1 : 0;
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if (!Studio_IsIn(playerid))
        return 0;
    return TdsEvent_OnPlayerClickTextDraw(playerid, clickedid) ? 1 : 0;
}

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    if (!Studio_IsIn(playerid))
        return 0;
    return TdsEvent_OnPlayerClickPlayerTD(playerid, playertextid) ? 1 : 0;
}

//==============================================================================================================================================================
//
// Commands (Pawn.CMD; the gamemode's login gate in player/commands/gate.inc applies)
//
//==============================================================================================================================================================

CMD:tdstudio(playerid, params[])
{
    #pragma unused params

    if (Studio_IsIn(playerid))
    {
        Studio_Leave(playerid);
        SendLang(playerid, -1, E_LANG_MSG_STUDIO_LEAVE);
        return 1;
    }

    if (!Studio_IsLoggedIn(playerid))
        return SendClientMessage(playerid, -1, ""#MESSAGE_RED"You need to log in first.");

    if (!TdsReady || !IDConnection)
        return SendClientMessage(playerid, -1, ""#MESSAGE_RED"The Textdraw Studio is not available right now.");

    if (IsPlayerInAnyVehicle(playerid))
        return SendClientMessage(playerid, -1, ""#MESSAGE_RED"Leave your vehicle first.");

    if (GetPlayerState(playerid) == PLAYER_STATE_WASTED || GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
        return SendClientMessage(playerid, -1, ""#MESSAGE_RED"You can't open the studio right now.");

    switch (Studio_Enter(playerid))
    {
        case -1: return SendClientMessage(playerid, -1, ""#MESSAGE_RED"The Textdraw Studio is full (%d players). Try again later.", TDS_MAX_EDITORS);
        case 1: SendLang(playerid, -1, E_LANG_MSG_STUDIO_ENTER);
    }
    return 1;
}

CMD:tdmouse(playerid, params[])
{
    #pragma unused params

    if (!Studio_IsIn(playerid))
        return SendClientMessage(playerid, -1, ""#MESSAGE_RED"You are not in the Textdraw Studio (/tdstudio).");

    TaskBar_CursorToggle(playerid);
    return 1;
}
