# Autotest Module

A self-test of NPCs, vehicles, objects and actors, using the real open.mp natives. It makes an NPC, a car, a box and an actor, then runs seven stages half a second apart: putting the NPC in the car as driver and as passenger, moving and rotating the car, taking the NPC out, and making it shoot the car, the box and the actor. It checks 17 things and cleans up after itself.

Anyone can run it with `/runautotest`; the result is shown to them and every check is printed to the server log (`[AUTO-TEST] ... PASS/FAIL`). CI runs it on every pull request (`tests.inc`) and fails if any check fails.

## File Layout

- `api.inc`: the test itself.
- `main.inc`: `OnAutotestFinished`, `/runautotest`.
- `tests.inc`: runs it in CI.

## OnAutotestFinished

`OnAutotestFinished(passed, failed)` is called when the test is done. Hook it to read the result.

## Public API

- `Autotest_Start()` (false if it's already running), `Autotest_IsRunning()`, `Autotest_Cleanup()`.
- `Autotest_GetPassed()`, `Autotest_GetFailed()`, `Autotest_GetNPC()`.
