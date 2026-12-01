# Variables Playground

Every open.mp server and player variable native (`omp_variable.inc`) as a command, and tests that check each one against its docs page. `/varhelp` lists the commands.

## Rules

- Names typed in commands get the `pg_` prefix (`VARS_PREFIX`), so other scripts' variables can be read but never changed.
- Server variables are global: each one remembers who made it, only they can change or delete it, at most 5 per player and 50 in all. Setting or deleting one is announced to everyone.
- Player variables go on yourself: at most 10 with the prefix.
- `/varcleanup`, `/cleanup` and leaving delete your server variables and your `pg_` player variables.
- String values are passed as a `%s` argument (the setters format their value).

## Commands

All commands are level 0 (everyone).

| Command | Natives |
|---------|---------|
| `/varhelp` | |
| `/svarset [int/float/string] [name] [value]` | `SetSVarInt`, `SetSVarFloat`, `SetSVarString` |
| `/svarget [full name]` | `GetSVarType`, `GetSVarInt`, `GetSVarFloat`, `GetSVarString` |
| `/svardelete [name]` | `DeleteSVar` |
| `/svarlist` | `GetSVarsUpperIndex`, `GetSVarNameAtIndex` |
| `/pvarset [int/float/string] [name] [value]` | `SetPVarInt`, `SetPVarFloat`, `SetPVarString` |
| `/pvarget [full name]` | `GetPVarType`, `GetPVarInt`, `GetPVarFloat`, `GetPVarString` |
| `/pvardelete [name]` | `DeletePVar` |
| `/pvarlist` | `GetPVarsUpperIndex`, `GetPVarNameAtIndex` |
| `/varcleanup` | deletes all of yours |

## Public API

- `Vars_IsValidName(name[])`, `Vars_MakeName(name[], output[])` (adds the prefix), `Vars_HasPrefix(name[])`.
- `Vars_ClaimSVar(playerid, full_name[])` (call before setting), `Vars_GetSVarOwner(full_name[])`, `Vars_CountSVars(playerid)`, `Vars_DeleteSVar(playerid, full_name[])`.
- `Vars_CountPVars(playerid)`, `Vars_CanSetPVar(playerid, full_name[])`.
- `Vars_ReleaseAll(playerid)`.

## Docs vs open.mp 1.6.7

- **`GetSVarNameAtIndex` / `GetPVarNameAtIndex` with an index outside 0 to upper index - 1 crash the server** ("Unexpected index", then SIGSEGV). Only ever loop `i < GetSVarsUpperIndex()`.
- `GetSVarsUpperIndex` / `GetPVarsUpperIndex` return the number of variables (docs: "the highest set ID"), so valid indexes are 0 to that minus 1.
- `SetSVarInt`/`SetPVarInt`/...: docs say a name over 40 characters fails; it's accepted. An empty SVar name is refused as documented.
- `GetSVarString` / `GetPVarString` return the full length even when the buffer is smaller (the text is cut to the buffer).
- `SetPVarString`: docs say no specific return value; it returns true (false for a player outside the pool).
- `GetSVarNameAtIndex` / `GetPVarNameAtIndex`: docs say no specific return value; they return the name's length.
