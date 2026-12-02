/*
    !        neufox's Base Script: Module List
    *        Created by itsneufox

    ?        Description:
             Loads every library and module, in order.

             Order matters for two reasons:
               1. A module can only use functions from modules included above it.
               2. Hooks run in include order. The operation module locks the
                  server first, then the database connects, and only then do
                  the other modules create their tables and start up.

             Adding a module? Create its folder (see README.md), then add one
             #include line in the right section below.
*/
#if !defined BASESCRIPT_ENTRYPOINT
    #error "Compile gamemodes/basescript.pwn (the entry point), not source/entry.inc directly."
#endif

// Memory for the script's stack and heap. PawnPlus tasks and big dialogs
// need more than the default, so we raise it once here.
#pragma dynamic 65536

// Enables the PawnPlus `for_list(it : list)` loop syntax.
#define PP_SYNTAX_FOR_LIST

// ==============================================================================================================================================================
// Libraries (gamemodes/source/dependencies)
// ==============================================================================================================================================================
#include <open.mp>
#include <a_mysql>
#include <crashdetect>
#include <sscanf2>
#include <Pawn.CMD>
#include <samp_bcrypt>
#include <PawnPlus>
#include <pp_hooks>
#include <tdialogs>
#include <streamer>
#include <shellgame>                    // Hooks callbacks the old way (ALS); pp_hooks hooks still work after it

// ==============================================================================================================================================================
// Core (everything below may use these)
// ==============================================================================================================================================================
#include "source/server/misc/main"
#include "source/server/build/main"     // Build info as query rules
#include "source/server/operation/main" // Locks the server until startup finishes
#include "source/server/database/main"  // Before anything that queries MySQL
#include "source/player/variables/main"

// ==============================================================================================================================================================
// Server systems
// ==============================================================================================================================================================
#include "source/server/clock/main"
#include "source/server/vehicles/main"

// The playground: test vehicles/objects/actors, NPCs, the shell game and the
// self-test. World first (the others use its vehicles and /cleanup).
#include "source/server/world/main"
#include "source/server/npcs/main"
#include "source/server/shellgame/main"   // Before accounts: settles bets before the save on disconnect
#include "source/server/autotest/main"

// ==============================================================================================================================================================
// Playground: every open.mp native as a command (gamemodes/source/playground)
// ==============================================================================================================================================================
#include "source/playground/players/main"
#include "source/playground/vehicles/main"
#include "source/playground/actors/main"
#include "source/playground/textdraws/main"
#include "source/playground/menus/main"
#include "source/playground/gangzones/main"
#include "source/playground/objects/main"
#include "source/playground/pickups/main"
#include "source/playground/checkpoints/main"
#include "source/playground/labels/main"
#include "source/playground/variables/main"
#include "source/playground/database/main"
#include "source/playground/network/main"
#include "source/playground/core/main"
#include "source/playground/files/main"

// ==============================================================================================================================================================
// Player systems
// ==============================================================================================================================================================
#include "source/player/accounts/main"
#include "source/player/spawns/main"

// ==============================================================================================================================================================
// Always last
// ==============================================================================================================================================================
#include "source/player/commands/main" // Commands can call into every module above
#include "source/server/database/close" // Closes MySQL after every module has saved
