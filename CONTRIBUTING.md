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
    Coins_Set(0, 10);
    Coins_Give(0, 5);
    Test_Check(Coins_Get(0) == 15, "coins: giving adds to the balance");

    Coins_Set(0, 0); // put things back the way you found them
    return 0;        // always 0, so the next module's tests run too
}
```

What you can use:

| Name | What it does |
|------|--------------|
| `Test_Check(bool:condition, const description[])` | Counts a check; fails the run if `condition` is false. Start descriptions with your module name. |
| `Test_ResetPlayer(playerid)` | Puts a fake player back to connected, logged in, admin level 0. |
| `Test_Next()` | A random number from the run's seed. Use it to try lots of inputs; the seed makes failures repeatable. |
| `pc_cmd_<name>(playerid, "params")` | Runs one of your commands directly as that player. |
| `Test_Rcon[playerid] = true` | Makes the fake player an RCON admin. |

Things to know:

- **Player 0** is a simulated player that is connected and logged in. No real
  game client is involved.
- **MySQL is simulated.** Queries succeed and return one row, so your code runs
  through its success path. The real SQL is checked by `tests/sql.py`.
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
