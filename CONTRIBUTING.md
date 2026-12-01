# Contributing to neufox's OMP Test Bench

This server is built by the community. Anyone can add a feature by opening a
pull request. A robot (GitHub Actions CI) checks every pull request, and nothing
gets merged until all its checks pass and a maintainer approves it.

New to Pawn? Read [README.md](README.md) first. Sections 3 to 5 explain how
modules work.

## The short version

1. **Fork** the repo and create a branch (`git checkout -b add-coins`).
2. **Copy** `gamemodes/source/_template/` into `source/server/<name>/` or
   `source/player/<name>/` and follow its README.
3. **Add** one `#include "source/.../<name>/main"` line to `source/entry.inc`.
4. **Write tests** in your module's `tests.inc` (the template already has one).
5. **Run the checks** locally (see below), then open a pull request.

## What CI checks

| Check | What it means | Run it yourself |
|-------|---------------|-----------------|
| Lint | Every module is in `entry.inc`, has a `README.md` and a `tests.inc`; no CRLF line endings, no silenced warnings, no `mysql.ini` or `.amx` files committed | `python3 tests/lint.py` |
| Runtime tests | Compiles everything with **warnings treated as errors**, boots open.mp and runs the core scenarios plus every module's `tests.inc`, with 3 different random seeds | `python3 tests/run.py` |
| Production boot | Boots the real gamemode, restarts it (`gmx`) and checks that nothing crashes | `python3 tests/run.py --smoke` |
| SQL | Runs the account SQL against a real, temporary MariaDB | `python3 tests/sql.py` |
| Windows compile | Compiles with the Windows compiler too | `build.bat` |

The tests need Linux (or WSL) with 32-bit libraries. On Debian/Ubuntu:
`sudo dpkg --add-architecture i386 && sudo apt install libc6:i386 libstdc++6:i386 libatomic1:i386`.
If your machine can't run 32-bit programs, install `qemu-user` and add `--qemu`.

If a runtime test fails in CI, the log shows the seed. Run that exact case with
`python3 tests/run.py --seed <seed>`. The full server output is attached to the
failed run under **Artifacts**.

## Writing tests (`tests.inc`)

Every new module needs a `tests.inc` next to its `main.inc`. CI finds it on its
own. It hooks `OnTestBench`, which runs after the server has started:

```pawn
#include <pp_hooks>
hook OnTestBench()
{
    Test_CheckCommand("coins", ADMIN_LEVEL_NONE);       // one line per command
    Test_CheckCommand("givecoins", ADMIN_LEVEL_ADMIN);

    Coins_Set(0, 10);
    Coins_Give(0, 5);
    Test_Check(Coins_Get(0) == 15, "coins: giving adds to the balance");

    Test_FuzzCommand("givecoins");  // random input: any runtime error fails CI

    Coins_Set(0, 0); // put things back the way you found them
    return 0;        // always 0, so the next module's tests run too
}
```

**Every command needs a `Test_CheckCommand` line** (with the admin level it
asks for). CI lists every command the server has and fails if one isn't
checked by some test.

What you can use:

| Name | What it does |
|------|--------------|
| `Test_Check(bool:condition, const description[])` | Counts a check; fails the run if `condition` is false. Start descriptions with your module name. |
| `Test_CheckCommand(const name[], level)` | Checks `/name` exists, asks for `level`, is refused below it and before login. Required for every command. |
| `Test_Command(const name[], const params[] = "", playerid = 0)` | Runs `/name params` as that player, straight to the command. |
| `Test_FuzzCommand(const name[], count = 50, playerid = 0)` | Runs `/name` with `count` random inputs. |
| `Test_ResetPlayer(playerid)` | Puts a fake player back to connected, logged in, admin level 0. |
| `Test_Next()` | A random number from the run's seed. Use it to try lots of inputs; the seed makes failures repeatable. |
| `Test_BeginAsync()`, `Test_EndAsync()` | For tests that wait for timers (see below). |
| `Test_Rcon[playerid] = true` | Makes the fake player an RCON admin. |

Things to know:

- **Player 0** is a simulated player that is connected and logged in. No real
  game client is involved.
- **MySQL is simulated.** Queries succeed and return one row, so your code runs
  through its success path. The real SQL is checked by `tests/sql.py`.
  `TestDb_LastQuery` holds the last query your code sent.
- **Everything else is real**: vehicles, objects, actors, timers, and NPCs
  (they need `max_bots`; see `server/npcs/tests.inc`). Natives that act on a
  player's game (`SetPlayerPos`, textdraws, dialogs) do nothing for the fake
  players; `GetPlayerPos` always says the Los Santos airport.
- **Waiting for something?** Tests run in order, so a test that waits must
  say so: call `Test_BeginAsync()`, start the work (for example with
  `pawn_call_public("MyModule_TestRun", "")`, where that public can use
  `wait_ms`), and call `Test_EndAsync()` at the end. CI waits up to 20 seconds.
  Use players 1 and up while waiting, because the other modules' tests use player 0.
- Test what can go wrong as well as what should work: bad input, negative
  numbers, out-of-range IDs, players who aren't logged in.
- A test that can never fail isn't a test. Before you push, break your code on
  purpose once and check that your test catches it.

## Rules for pull requests

- **One feature per pull request.** Small pull requests get reviewed faster.
- **Keep the style:** one folder per module, `Module_Function` names, `static`
  data, and getters/setters for other modules (README section 4).
- **Fix warnings, don't hide them.** `#pragma warning` is rejected by lint.
- **Don't edit the core files without asking first.** `dependencies/`, the
  server binaries, `components/`, `plugins/`, `qawno/`, `tests/` and `.github/`
  need a maintainer's review (see `.github/CODEOWNERS`). Open an issue first.
- **Never commit `mysql.ini`.** It has your database password. `mysql.ini.example` is the safe template.
- Write the README for your module the way the existing ones are written: for
  beginners.

## Reviews

A maintainer reads every pull request before merging. Passing CI is required
but it isn't the only thing that matters: the code also has to be readable,
fit the server and be fun. Expect questions; it's not personal.
