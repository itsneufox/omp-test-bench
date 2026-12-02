# Textdraw Studio (filterscript)

An in-game textdraw editor, ported from [devbluen/textdraw-studio](https://github.com/devbluen/textdraw-studio) (a standalone open.mp gamemode) with the author's permission; license pending (see [tdstudio/NOTICE](tdstudio/NOTICE)). Loaded as a side script (`config.json` → `pawn.side_scripts`).

## Use

| Command | |
|---------|--|
| `/tdstudio` | enter the studio; again to leave |
| `/tdmouse` | cursor on/off while editing |

Everyone (level 0, logged in). Entering puts you alone in virtual world `12000 + playerid` and shows the taskbar at the bottom of the screen; leaving (or *Project > Leave the studio*, or dying) puts back your world, interior, position, facing angle and clock. Disconnecting just frees your place.

Taskbar, left to right: project, settings, element list, trash, groups, create, copy, delete, position, size, letter size, text, font, alignment, proportional, outline, shadow, colour, background colour, box colour, box, selectable, model/shape options, player/global, undo. Buttons that need a selected element are greyed out until you select one (element list, arrows mode, or click a *selectable* element).

Position/size/letter size/colours/model rotation are edited with the keys, as upstream:

| Key | |
|-----|--|
| arrows | move / resize / change the value (left-right switches R,G,B,A or X,Y,Z,zoom) |
| sprint | faster |
| `N` | type the value in a dialog |
| `H` (`KEY_CTRL_BACK`) | movement speed |
| `Y` | tips on/off |
| `F` / `Enter` | done (saves) |

### Projects and sessions

*Project > New Workspace* creates a project (you own it), *Project > Open Project* lists every project with its owner and how many are editing it. Opening a project someone already has open joins them: every member sees every edit as it happens. Only the owner can rename or delete a project, and only while nobody has it open. *Project > Close Project* leaves it; when the last member leaves, the session is unloaded and all its textdraws are destroyed.

Projects live in `scriptfiles/tdstudio.db` (SQLite, nothing in the gamemode's MySQL), so they can be opened again later.

## Limits

| | |
|--|--|
| Players in the studio | 32 (`TDS_MAX_EDITORS`) |
| Projects open at once | 6 (`TDS_MAX_SESSIONS`) |
| Elements per project | 200 (`TDS_MAX_ELEMENTS`) |
| Player textdraws per member for the design | 1600 (`TDS_MAX_PIECES`). A text/sprite/model is 1, a progress shape 1 per dot (up to 120), a rounded box up to 6 |
| Editor UI per member | 28 player textdraws (taskbar), +128 while the sprite browser is open |
| Projects | 10 per player, 300 in total |
| Undo | 30 steps per project; trash keeps the last 50 deleted elements |
| Saved colours | 200 (shared) |
| Element text | 256 characters |

**Textdraw pool.** The studio never creates a global textdraw (the global API is `#define`d to a compile error in `tdstudio.pwn`). The editor UI and every element are player textdraws: each member of a session has their own copy, so a design only costs player textdraws for the players editing it. One member needs at most 1600 + 156 = 1756 of the 2304 per-player textdraws (open.mp with `textdraw.player_limit` 2304), leaving 500+ for the gamemode's own (shell game log, NPC panel, playground). On a server with the old 256 per player, elements that don't fit are simply not drawn.

## Taskbar icons

Upstream asks players to copy `textdrawStudio.txd` into GTA. Here the icons are served with open.mp's artwork: `models/tdstudio.txd` (upstream's file without three unused large images, 840 KB) is the texture library of a dummy model (`models/tdstudio.dff`, a single triangle, model `-29001` on base `19379`), and the buttons use `mdl-29001:<icon>`. That needs artwork enabled and a 0.3.DL client; DL clients download it when they connect (the model is registered for all worlds). Clients without it (0.3.7, or artwork off) get text labels instead of icons.

## What's not ported

Export and import (to/from Pawn code), the login/register screen (the gamemode does accounts), the Portuguese/Spanish/French texts and the `/lang` picker (English only), the GitHub version check, and renaming the server. Upstream cleared the chat before every message; that is left out on a shared server.

## Code

`tdstudio.pwn` lists the includes in order; everything is in `tdstudio/`, one flat folder (the compiler identifies includes by the first 63 characters of their path, so names are short and unique).

| Files | |
|-------|--|
| `core_*.inc` | written for the port: `studio` (entering/leaving, editor slots, world), `render` (player textdraws per member), `dialog` (easyDialog/DialogMod API), `click` (clickable textdraws), `va` (variadic `format` without YSI), `events` (callback dispatch), `forwards`, `selftest` |
| `tb_*`, `ss_*`, `sb_*`, `util_*`, `lang_*`, `db_*`, `misc_*` | upstream's taskbar, session, sprite browser, utilities, texts, database and misc; the first line of each names its upstream file |

How upstream was adapted:

- **No YSI.** `hook OnX` became `<file>_OnX` stocks called from `core_events.inc` in upstream's include order; `foreach`/iterators became loops over arrays (`SessionDraws_Loop`, `Session_LoopMembers`, ...); `inline` dialog builders became `DialogMod_Reset` + rows + `DialogMod_Create`; `va_return` and `___(n)` are `core_va.inc`. sscanf, strlib, rgb, zcmd, easyDialog and textdraw-simple-click are replaced by small functions; commands use the gamemode's Pawn.CMD.
- **Sessions.** Upstream had one session for the whole server. Element and group indexes are now global, `session * 200 + layer`, so most functions are unchanged; the per-session state (project, undo, piece count) is in arrays.
- **Player textdraws.** Where upstream changed a global textdraw, the port re-applies the element to every member (`Render_Element`); progress shapes and rounded boxes compute their dots/pieces and render them per member. The selection highlight only tints your own copy.
- Lists (elements, groups, colour copy) read from memory instead of the database; SQL strings use `%q`; several upstream bugs that read the wrong result set or looped without `do` are fixed.

## Gamemode

One public in `gamemodes/source/player/commands/gate.inc`: `Gate_IsPlayerLoggedIn(playerid)`, which the studio calls with `CallRemoteFunction` before letting a player in.

## Tests

At start-up the filterscript tests itself on a separate database file (`scriptfiles/tdstudio_selftest.db`, deleted afterwards): a data test (every kind of element, edits through the database, copy, trash, groups, layers, rename) and a simulated editor (a player ID no one can have) that presses random buttons and answers the dialogs with random rows and input for 2000 actions. Then it prints

```
[TDSTUDIO] Textdraw Studio v1.9.1 loaded: 572 sprites, taskbar icons ..., self-test passed (42 checks, 2000 simulated actions), 6 sessions x 200 textdraws, 0 global textdraws
```

`tests/run.py --smoke` checks that line and fails on runtime errors. Nobody can enter until it has run (about a second after start).

Needs a real client to check: the taskbar and sprite browser layout, the icons through artwork (and the text-label fallback on 0.3.7), clicking elements, the key editing, two players editing one project, and that leaving puts everything back.
