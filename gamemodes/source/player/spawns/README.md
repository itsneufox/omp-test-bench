# Spawns Module

Class selection (the skins players pick from) and where players appear.

## File Layout

- `api.inc`: the class list (`Spawn_Classes`), the spawn point list (`Spawn_Points`), the class preview camera, spawning helpers.
- `main.inc`: adds the classes, shows the preview, lets players spawn once they're logged in, random respawn after death.
- `tests.inc`: checks the classes, the spawn rules and the death respawn (run by CI).

## Runtime Flow

1. `OnGameModeInit`: every skin in `Spawn_Classes` is added with `AddPlayerClass`, in order (the first line is class 0).
2. `OnPlayerRequestClass`: the player is looking at a class. It's remembered, and the preview camera points at the skin. This screen is what players see behind the login dialog.
3. `OnPlayerRequestSpawn` (the player pressed **Spawn**): refused until they log in ("Log in first"). After login, the skin of the class they're looking at becomes their skin (saved to their account), and they appear at their saved position, or a random spawn point for new accounts.
4. `OnPlayerSpawn`: applies interior, skin, money and score.
5. `OnPlayerDeath`: the next spawn is a random spawn point, outside. (Pressing **F4** sends them back to class selection after they die.)

Logging in doesn't spawn anyone: the player stays in class selection and picks a skin. `/skin` still changes the skin any time after spawning.

If a player somehow spawns before logging in, they're put in spectate mode with a camera over Los Santos (`Spawn_ShowLoginScreen`), and logging in sends them back to class selection.

## Public API

- Classes: `Spawn_GetClassCount()`, `Spawn_GetClassSkin(classid)` (-1 if there's no such class), `Spawn_GetViewedClass(playerid)` (-1 if none), `Spawn_SetViewedClass(playerid, classid)`.
- Spawning: `Spawn_PrepareSpawn(playerid)`, `Spawn_SetNextSpawn(playerid, x, y, z, angle)`, `Spawn_ShowClassPreview(playerid)`, `Spawn_ShowLoginScreen(playerid)`, `Spawn_ReturnToClassSelection(playerid)`.
- Spawn points: `Spawn_GetPointCount()`, `Spawn_GetPoint(index, &x, &y, &z, &angle)`, `Spawn_GetRandomPoint(&x, &y, &z, &angle)`.

Add skins to `Spawn_Classes` in `api.inc`. Add classes only there: the tests check that the class list and the server's classes match.

Spawn points are in `Spawn_Points` in `api.inc` (all on Grove Street, between the shell game tables). Stand where you want one in game and type `/pos`.
