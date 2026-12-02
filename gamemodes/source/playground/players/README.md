# Players Playground

Every open.mp player, class and dialog native (`omp_player.inc`, `omp_class.inc`, `omp_dialog.inc`) as a command that acts on you, and a test for each one checked against its docs page.

`/playerhelp [1-6]` lists the commands, one page per `commands_` file. Every command is level 0 (`ADMIN_LEVEL_NONE`). Without a value, most `/my...` commands show the getter's value; with one they call the setter and print what it returned.

## Commands

| Page / file | Commands |
|---|---|
| 1 `commands_character.inc` | `/myhealth` `/myarmour` `/myskin` `/mypos` `/myposfindz` `/myangle` `/myinterior` `/myworld` `/myvelocity` `/mydistance` `/myfightstyle` `/myskill` `/myspecialaction` `/myanim` `/myclearanim` `/myaniminfo` `/mydrunk` `/mygravity` `/mystate` |
| 2 `commands_world.inc` | `/mywanted` `/myweather` `/mytime` `/myclock` `/myshopname` `/myaudio` `/mystopaudio` `/myexplosion` `/mysound` `/mybounds` `/myremovebuilding` `/mymapicon` `/myremovemapicon` `/mystuntbonus` `/mycrimereport` `/mycollisions` |
| 3 `commands_client.inc` | `/mymessage` `/mygametext` `/mygametextf` `/mygametextinfo` `/myhidegametext` `/mydeathmessage` `/myplayermessage` `/myteam` `/myscore` `/mycolour` `/myname` `/mychatbubble` `/mynametag` `/mymarker` `/mystreamed` `/myplayers` `/mycontrol` `/myghost` `/myteleport` `/myweaponsallowed` `/myrecord` |
| 4 `commands_equipment.inc` | `/mymoney` `/mygiveweapon` `/myremoveweapon` `/myresetweapons` `/myammo` `/myarmweapon` `/myweapons` `/myenter` `/myexit` `/myseat` |
| 5 `commands_camera.inc` | `/mycampos` `/mycamlookat` `/mycambehind` `/mycammove` `/mycamobject` `/mycamplayerobject` `/mycaminfo` `/mycamtarget` `/mywidescreen` `/myspectate` `/myspectateinfo` `/mylastshot` |
| 6 `commands_class.inc` | `/myspawninfo` `/myspawn` `/myclassselection` `/myclass` `/editclass` `/mydialog` `/mydialoginfo` `/myhidedialog` `/playerreset` |

## Rules

- Only `/editclass` changes something for everyone (the class list). It's announced to all players, and `/editclass reset` puts every class back as it was before the first edit.
- `/myname` is announced to all players. `/playerreset` (and `/cleanup`) gives the real name back.
- `/mymoney` and `/myscore` change only what the client shows; the account's money and score (`Player_GetMoney`, `Player_GetScore`) aren't touched, and the next spawn puts them back.
- Map icons: slots 0 to `PLAYERS_MAX_MAP_ICONS - 1` (10), tracked per player.
- `/myrecord` writes `scriptfiles/playground_<id>.rec`; one recording per player, stopped when they leave.
- `/mydialog` uses dialog ID `PLAYERS_DIALOG_ID` (4100), outside tdialogs' IDs, and `hook OnDialogResponse` only answers that ID.
- `/playerreset`, `/cleanup` and leaving undo: map icons, recording, name, spectating, world bounds, camera, controls, widescreen, drunk level, gravity (back to `GetGravity()`), audio stream and the `/mydialog` dialog. Removed buildings come back only when the player reconnects.
- The deprecated aliases (`SendClientMessagef`, `GameTextForPlayerf`, `SendPlayerMessageToPlayerf`, `GetPlayerDialog`) can't be called: deprecation is a warning, and warnings are errors. The commands and tests use the natives they alias (`= SendClientMessage` etc.).

## API (`api.inc`)

- `Players_SetMapIcon(playerid, iconid, x, y, z, marker, colour, style)`, `Players_RemoveMapIcon`, `Players_HasMapIcon`, `Players_GetMapIconCount`.
- `Players_StartRecording(playerid, type)`, `Players_StopRecording`, `Players_IsRecording`, `Players_GetRecordingName`.
- `Players_Rename(playerid, name[])` (returns what `SetPlayerName` returned), `Players_HasOriginalName`, `Players_RestoreName`.
- `Players_EditClassSkin(classid, skin)`, `Players_AreClassesEdited`, `Players_RestoreClasses`.
- `Players_ResetPlayer(playerid)`, `Players_ForgetPlayer(playerid)`.

## Tests

`tests.inc` checks every native with `INVALID_PLAYER_ID`, `-1` and `MAX_PLAYERS`, then on two real NPCs. An NPC has no client, so values a client reports (health, armour, position, facing angle, velocity, weapon, special action, state) come from the NPC's own sync: `SetPlayerHealth` & co. return true but don't change what `GetPlayerHealth` & co. read. Those getters are checked against `NPC_Set...` values after a server tick (`Players_TestSynced`, about 200 ms of waiting). The class list is saved first and checked to be exactly the same afterwards, before player/spawns' tests run.

## Docs vs open.mp 1.6.7

| Native | Docs | open.mp 1.6.7 |
|---|---|---|
| `CreateExplosionForPlayer`, `ApplyAnimation`, `ClearAnimations` | always true, even for a player who doesn't exist | false for an invalid player ID |
| `TogglePlayerGhostMode`, `AllowPlayerWeapons` | always true | false for an invalid player ID |
| `SetPlayerSkin` | an invalid skin (e.g. 400) becomes 0 | `GetPlayerSkin` reads 400 back |
| `GetPlayerInterior` | always 0 for NPCs | the NPC's interior (`NPC_SetInterior`) |
| `GetPlayerColor` | 0 until `SetPlayerColor` is used | the default colour (`GetDefaultPlayerColour`) |
| `SetPlayerName` | changing only the case doesn't work | it works (returns 1) |
| `GetPlayers` | returns the number stored in the array | stores only `size` IDs but returns `size + 1` when there are more players |
| `SetPlayerMapIcon`, `RemovePlayerMapIcon` | icon IDs 0-99 | true for 100 and -1 too |
| `GetPlayerVehicleID` | 0 when not in a vehicle | `INVALID_VEHICLE_ID` for an invalid player ID |
| `ShowPlayerDialog` | dialog ID -1 closes the dialog | it does, but logs "Invalid dialog ID -1 used" |
| `GetPlayerCameraAspectRatio`, `GetPlayerCameraZoom`, `GetPlayerZAim` | the ratio is one of 1.3333334, 1.2470589, 1.7764707 | on an NPC they're never set and differ run to run (0.0, 1.0, 1.37, 1.64; Z aim once -8.9e33): uninitialised aim data |

Not in the docs, found by the tests: `GetPlayerWeather` is -1 and `GetPlayerSpectateID` 0 for an invalid ID; `ShowPlayerDialog` formats its extra arguments into the body, not the title; `GetPlayerName` returns the full name length even when the buffer is shorter; `GetPlayerSurfingOffsets` gives the player's position when they aren't surfing; on an NPC, `HasGameText`/`GetGameText` never see game text and `GetPlayerAmmo` is 0 (its weapon slots aren't synced); `IsPlayerUsingOmp` on an NPC is 1 on some machines and 0 on others (NPCs never report a client); a player is streamed in for themselves.

Needs a real client: everything the player sees (camera, game text, dialogs, audio, explosions, map icons, removed buildings) and the setters of client-reported values (health, position, weapons, special action...).
