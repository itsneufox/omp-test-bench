# Files Playground

Every native in `file.inc` as a command, on the player's own files, and tests that check them against the open.mp docs (the include's comments where there's no docs page). `/filehelp [1-2]` lists the commands.

## Commands

All level 0 (`ADMIN_LEVEL_NONE`).

| Commands | Natives |
|----------|---------|
| `/fwrite`, `/fappend`, `/fread` | `fopen` (all modes), `fwrite`, `fread`, `fflush`, `flength`, `ftell`, `fclose` |
| `/fputchar`, `/fgetchar`, `/fseek` | `fputchar`, `fgetchar`, `fseek` |
| `/fblockwrite`, `/fblockread` | `fblockwrite`, `fblockread` |
| `/finfo`, `/fcopy`, `/frename`, `/fremove`, `/ftouch`, `/fattrib` | `fexist`, `fstat`, `filecrc`, `fcopy`, `frename`, `fremove`, `ftouch`, `fattrib` |
| `/fdir [create, rename, remove]` | `fcreatedir`/`dcreate`, `drename`, `fremove` |
| `/flist` | `fmatch`, `ffind`, `dfind` |
| `/ftemp` | `ftemp` |
| `/cfg [write, writevalue, read, readvalue, delete]` | `writecfg`, `writecfgvalue`, `readcfg`, `readcfgvalue`, `deletecfg` |
| `/filecleanup`, `/filehelp` | |

## Rules

- A player's files are `scriptfiles/playground/p<id>_<name>.txt` (`.bin` for blocks, `.ini` for `/cfg`, no extension for folders). Names are 1-16 letters, digits or `_`, so nothing outside the player's own files can be reached.
- 6 files and folders per player, deleted on `OnPlaygroundCleanup` (`/cleanup`, `/filecleanup`, disconnect). Every command opens and closes its own handle.

## Docs mismatches (open.mp 1.6.7.3218)

- `fseek` returns 0 on success and -1 on failure, not the new position.
- `fexist` doesn't match wildcards (docs: the number of matching files); it's 1 or 0, also 1 for folders.
- `fcopy` of a missing file returns true and copies nothing.
- `fattrib` with a timestamp fails on Linux; with the defaults it's true, even for a missing file.
- `fopen("")` opens the scriptfiles folder (`flength` -1).
- Invalid handles don't crash: every handle native returns 0/false (`fgetchar` 0, not EOF).
- `fmatch` with `*` also lists `.` and `..`; `ffind` lists files only, `dfind` folders only (with `.` and `..`); all three give packed names without the folder.
- `deletecfg` returns true for a missing key or file. `readcfgvalue` gives 0, not `defvalue`, for a key that isn't a number.
- The `fgetchar` docs list a `value` parameter the include doesn't have.

## Public API

- `Files_IsValidName(name)`, `Files_MakePath(playerid, name, extension, path)`, `Files_MakePattern(playerid, pattern)`.
- `Files_Track(playerid, path)`, `Files_Untrack`, `Files_IsTracked`, `Files_Find`, `Files_Count(playerid)`, `Files_RemoveAll(playerid)`.
- `Files_WriteText(path, text, append)`, `Files_ReadText(path, output)`.
