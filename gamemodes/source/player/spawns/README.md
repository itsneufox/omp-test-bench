# Spawns Module

Where players appear.

## File Layout

- `api.inc`: spawn point list, login camera position, spawning helpers.
- `main.inc`: hides class selection, spawns on login, random respawn after death.

## Runtime Flow

1. `OnPlayerRequestClass`: if not logged in, the player is put in spectate mode with a camera over Los Santos (behind the login dialog).
2. `OnPlayerLogin`: spawns them at their saved position, or a random spawn point for new accounts.
3. `OnPlayerSpawn`: applies interior, skin, money and score.
4. `OnPlayerDeath`: the next spawn is a random spawn point.

The real `OnPlayerRequestSpawn` callback rejects unauthenticated spawn requests;
an unexpected spawn before login returns the player to the login camera.

## Public API

- `Spawn_Player(playerid)`, `Spawn_SetNextSpawn(playerid, x, y, z, angle)`, `Spawn_ShowLoginScreen(playerid)`.
- `Spawn_GetPointCount()`, `Spawn_GetPoint(index, &x, &y, &z, &angle)`, `Spawn_GetRandomPoint(&x, &y, &z, &angle)`.

Add spawn points to `Spawn_Points` in `api.inc`. Stand where you want one in game and type `/pos`.
