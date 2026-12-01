# Contributing

Fork, branch, PR against `main`. `All checks passed` must be green and a maintainer must approve. Paths in [CODEOWNERS](.github/CODEOWNERS) (binaries, dependencies, `tests/`, `.github/`) need maintainer review; open an issue before touching them.

## Adding a module

1. Copy `gamemodes/source/_template/` to `source/server/<name>/` or `source/player/<name>/`.
2. Fix the `#include "source/_template/api"` path in its `main.inc`.
3. Add `#include "source/<area>/<name>/main"` to `entry.inc`. Order matters: you can only call modules included above you, and hooks run in include order.
4. Write `tests.inc` and `README.md` (API + commands).

| File | Contents |
|------|----------|
| `main.inc` | hooks and commands |
| `api.inc` | `Module_Function` API; data is `static` |
| `enum.inc` | enums, if any |
| `tests.inc` | `hook OnTestBench` (required) |
| `README.md` | API, commands, levels (required) |

## Conventions

- **Hooks:** `hook OnX(...)` from pp_hooks, `#include <pp_hooks>` before the first one. Return `0` (non-zero stops the chain). One hook per callback per file. Extra hookable callbacks: `OnPlayerLogin(playerid, bool:is_new_account)`, `OnServerReady()`.
- **State:** never touch another module's data. Use its getters/setters (`Player_GetMoney`, not `GetPlayerMoney`).
- **Commands:** Pawn.CMD `CMD:name(playerid, params[])`, `flags:name(level)` for admin levels, `alias:name("other")`. The login gate in `player/commands/gate.inc` applies to all commands.
- **Async (PawnPlus):** code that waits (`Database_Query`, `task_await`, async dialogs) must run in a `public` started with `pawn_call_public`. After any wait, re-check the player (`Player_IsLoggedIn` + same account ID). Always `cache_delete` query results.
- **SQL:** `mysql_format` with `%e` for every string. Never `%s` with user input.
- **Warnings are errors.** `#pragma warning` is rejected by lint.
- LF line endings, UTF-8. Don't commit `mysql.ini`, `.amx`, or logs.

## Tests (`tests.inc`)

Discovered from `entry.inc`, compiled into the test gamemode, run after the core scenarios:

```pawn
#include <pp_hooks>
hook OnTestBench()
{
    Coins_Set(0, 10);
    Coins_Give(0, 5);
    Test_Check(Coins_Get(0) == 15, "coins: give adds");
    Coins_Set(0, 0);

    Test_CheckCommand("coins", ADMIN_LEVEL_NONE);      // required for every command
    Test_CheckCommand("givecoins", ADMIN_LEVEL_ADMIN);
    Test_FuzzCommand("givecoins");                     // random input; runtime errors fail CI
    return 0;
}
```

**Every command needs a `Test_CheckCommand`.** CI enumerates all registered commands and fails on any that isn't checked.

| Helper | |
|--------|--|
| `Test_Check(bool:cond, const desc[])` | assertion; prefix `desc` with the module name |
| `Test_ResetPlayer(playerid)` | connected, logged in, level 0, fresh session |
| `Test_Next()` | seeded PRNG for generated inputs |
| `Test_CheckCommand(const name[], level)` | command exists, declares `level`, refused below it and before login |
| `Test_Command(const name[], const params[] = "", playerid = 0)` | run `/name params` directly |
| `Test_FuzzCommand(const name[], count = 50, playerid = 0)` | run `/name` with `count` random inputs |
| `Test_BeginAsync()` / `Test_EndAsync()` | bracket tests that wait (timers, `wait_ms`); 20 s limit |
| `Test_Rcon[playerid]` | toggle RCON admin |
| `TestDb_LastQuery` | last query your code sent |

Environment: real open.mp runtime, plugins, timers, PawnPlus, bcrypt, and real vehicles, objects, actors and NPCs (`server/npcs/tests.inc`). Players are simulated: player 0 is connected and logged in; natives that act on a client (`SetPlayerPos`, textdraws, dialogs) are no-ops for them and `GetPlayerPos` returns the LS airport. MySQL transport is simulated (queries succeed, one row). No network listener. Async tests: start the work with `pawn_call_public` between `Test_BeginAsync()`/`Test_EndAsync()` and use players 1+ while waiting (other modules use player 0). Restore any global state you change. Test failure paths (invalid IDs, bad input, not logged in, wrong level), not only the happy path. Break your code once to make sure the test catches it.

Not covered by CI: anything that needs a real client (textdraw layout, visuals, sync). Say what you checked in game in the PR.

## Local checks

```sh
python3 tests/lint.py && python3 tests/run.py && python3 tests/run.py --smoke && python3 tests/sql.py
```

CI failures print the seed: `python3 tests/run.py --seed <N>` reproduces it. Server output is uploaded as a run artifact.
