# Testing

Run the deterministic runtime suite from the project root:

```sh
python3 tests/run.py --seed 723104 --iterations 10000
```

The bundled Linux executables are 32-bit. If the host cannot execute them
directly, install QEMU's user-mode i386 emulator and add `--qemu`:

```sh
python3 tests/run.py --qemu --seed 723104 --iterations 10000 --log /tmp/basescript-fuzz.log
python3 tests/run.py --qemu --seed 42 --iterations 10000
python3 tests/run.py --qemu --smoke --log /tmp/basescript-smoke.log
python3 tests/sql.py --seed 723104 --cases 1000
```

Python 3 and the bundled compiler, server, components and plugins are required.
Each run compiles with warnings treated as errors and creates a temporary server
directory. It does not use the project's database credentials, bans or log files.
The network component is omitted, so no game port is opened.

The separate SQL suite requires `mariadb-install-db` and `mariadbd`. It extracts
the schema and query templates from the production source, then uses MariaDB
bootstrap mode with networking disabled. A temporary database checks generated
registrations, owner promotion, account saves, password updates, account/name
lookups, last-login timestamps, and complete data round trips. It also verifies
unique-name and column-length constraints and checks that its assertion table
rejects false assertions. Bootstrap mode does not test the MySQL plugin's wire
protocol, connection lifecycle or caches.

## Runtime coverage

The tests include the production modules and run in open.mp with PawnPlus,
crashdetect, sscanf, Pawn.CMD and bcrypt. The suite exercises:

- All 24 commands' declared permissions, all account admin levels, RCON access,
  unauthenticated access, and 1,000 generated command inputs per seed.
- Money and score arithmetic across generated signed 32-bit values and overflow
  boundaries; skin and password length boundaries; full-length player names.
- Every clock minute, midnight rollover, and invalid hour/minute values.
- All 212 vehicle model IDs, generated ownership/replacement/cleanup sequences,
  the last available vehicle ID, and cleanup of the complete native vehicle pool.
- Delayed kick/ban cancellation when a connection ends and its player ID is reused.
- Login success, wrong passwords, stale dialogs, spawn/chat access before login,
  suicide accounting, and death-counter overflow.
- Real bcrypt hashing and password verification. Tests use cost 4 to keep the
  suite fast; the production cost remains 12.
- A hundred concurrent database waiters with mixed success/error results, cache
  ownership and cleanup, rejected queries, startup failures and connection loss.
- Password-change overlap, dialog replacement, cancellation, confirmed updates,
  failed updates and updates affecting no account.
- Registration committing after disconnect, including first-account promotion,
  and account-save query buffer boundaries.

After the core scenarios, the suite runs every module's `tests.inc` (listed in
`entry.inc` order). `run.py` generates the include list; each file hooks
`OnTestBench` and reports through `Test_Check`. See CONTRIBUTING.md.

`tests/transport.inc` simulates player connections, dialogs, SQL submission,
formatting and result caches. It injects failures into the real account and query
control flow; it is not a SQL engine. The vehicle pool, lists, tasks, timers,
command registration, parameter parser and bcrypt workers are real.

The separate `--smoke` run compiles the production entry point without those
substitutions. It checks plugin/script loading, the missing-database startup
lock, a real gamemode restart, and restoration of the configured join password
when the gamemode exits.

Generated overlong strings can produce sscanf's expected "String buffer
overflow" warnings; the parser bounds its output. Injected SQL errors are also
expected. Assertion failures, runtime errors, compiler warnings and timeouts
fail the suite.

## Recorded verification (2026-11-17)

- Runtime seed 723104, 10,000 iterations: 61,864 checks passed.
- Runtime seed 42, 10,000 iterations: 61,666 checks passed.
- MariaDB seed 723104: 1,000 account round trips and 1,009 database assertions passed.
- Production startup/restart smoke test: all seven checks passed, including two
  complete script loads and password restoration during the restart.
- Production Pawn compilation passed with warnings treated as errors.

## Remaining live verification

This workspace blocks all socket binding, including localhost and Unix sockets.
Consequently a live MySQL plugin connection and real game clients could not be
tested here. The SQL suite checks MariaDB directly without sockets; passing
these suites does not establish that the remaining integrations are bug-free.
The Windows compiler, server and plugins were not executed on this Linux host.

On a host with networking available, use a disposable database and two clients to
verify schema creation, registration and first-owner persistence, concurrent
registration, login/reconnect, password changes, autosave, shutdown saves and a
gamemode restart. Stop MySQL while players are connected and check that the
heartbeat locks the server and denies unlock. Reconnect after restarting the
server and verify saved data. Check the login camera, respawns, interiors, chat,
command permissions and vehicle cleanup in the actual client.
