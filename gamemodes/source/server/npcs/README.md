# NPC Playground Module

Every open.mp NPC native as a command. A player makes an NPC with `/createnpc`, and the other commands act on it: make it aim, move, drive, follow a patrol path, play a recording, change its weapon, read any of its values. The box on the right of the screen (the debug panel) shows everything about it, four times a second, and the NPC callbacks tell its owner what it's doing.

`/npchelp [1-6]` lists every command, one page per `commands_` file.

## Rules

- Each player owns at most one NPC (their "tracked" NPC) and one patrol path. They're destroyed when the player leaves or types `/cleanup`.
- `/claimnpc [id]` takes control of another NPC. Players can only take playground NPCs whose owner isn't online; moderators can take any NPC. A claimed NPC made by another script (like the trains) is only let go on `/cleanup`, never destroyed.
- Every command is open to everyone. Recordings, navigation nodes and paths are shared by the whole server, so `/npcloadrecord`, `/npcunloadrecord`, `/npcunloadallrecords`, `/npcopennode`, `/npcclosenode`, `/npcsetnodepoint` and `/npcdestroyallpaths` tell everyone who used them.
- `/npcopennode [id]` only opens a node whose file is in `scriptfiles/NPCs/nodes/NODES[id].DAT`. Without it, `NPC_OpenNode` downloads the file from assets.open.mp and blocks the server until the download finishes or times out (10 s connect, 30 s read).
- `/npcdestroyallpaths` destroys every player's patrol path too (`Npc_ForgetAllPatrolPaths`).
- Recordings are loaded by name only (`/npcloadrecord TRAIN_UNITY_TO_MARKET` loads `npcmodes/recordings/TRAIN_UNITY_TO_MARKET.rec`); names with `/`, `\` or `.` are refused.
- NPCs are players too: they take player IDs (from the top) and need `max_bots` in `config.json` (20 by default).

## File Layout

- `api.inc`: tracked NPCs and owners, patrol paths, timers, the debug panel, creating and destroying.
- `main.inc`: hooks, the timers, the NPC callbacks, the debug panel text and `/playgroundstatus`.
- `commands_manage.inc`, `commands_combat.inc`, `commands_settings.inc`, `commands_movement.inc`, `commands_vehicles.inc`, `commands_info.inc`: the commands.
- `help.inc`: `/npchelp`. Add a line there when you add a command.
- `tests.inc`: makes real NPCs and runs every command on them with random input, then calls every native in `omp_npc.inc` directly and checks it against its docs page (bad IDs, set/get round trips, paths, a node file it writes, recordings, vehicles). Run by CI.

## Commands added for natives that had none

| Command | Native |
| --- | --- |
| `/facepos [x] [y] [z]`, `/faceme` | `NPC_SetAngleToPos`, `NPC_SetAngleToPlayer` |
| `/clearanim` | `NPC_ClearAnimations` |
| `/setvehiclepos [x] [y] [z]`, `/setvehiclerot [x] [y] [z]` | `NPC_SetVehiclePos`, `NPC_SetVehicleRot` |
| `/checkvehiclepos`, `/checkvehiclerot` | `NPC_GetVehiclePos`, `NPC_GetVehicleRot` |
| `/checkenteringvehicleid` | `NPC_GetEnteringVehicleID` (and `NPC_GetEnteringVehicle`, `NPC_GetEnteringVehicleSeat`) |
| `/npcdestroyallpaths` | `NPC_DestroyAllPath` |

All levels: everyone.

## Good to know (found while testing)

- `NPC_Create` returns `INVALID_PLAYER_ID` (65535), not `INVALID_NPC_ID`, when the server is full. Check `NPC_IsValid` instead of the ID.
- `NPC_Destroy` takes effect a server tick later: `NPC_IsValid` is still true right after it.
- Spawning gives an NPC the skin of class 0, so set the skin after `NPC_Spawn`.
- `NPC_GetKeys` gives up/down and left/right back as unsigned 16-bit numbers (`-128` comes back as `65408`).

Where open.mp 1.6.7 differs from the docs pages (each one is asserted in `tests.inc` with a `// docs:` comment):

- Bad NPC IDs: getters return 0, not their documented failure value: `NPC_GetSkin`, `NPC_GetCustomSkin` (-1), `NPC_GetWeaponAccuracy` (-1.0), `NPC_GetWeaponActualReloadTime`, `NPC_GetWeaponClipSize`, `NPC_GetWeaponActualClipSize` (-1), `NPC_GetWeaponSkillLevel` (`UNKNOWN_WEAPONSKILL`), `NPC_GetVehicleSeat`, `NPC_GetEnteringVehicleSeat`, `NPC_GetVehicleHydraThrusters`, `NPC_GetCurrentPathPointIndex` (-1), `NPC_GetPlayerAimingAt`, `NPC_GetPlayerMovingTo` (`INVALID_PLAYER_ID`; 0 is a real player ID).
- `NPC_GetVelocity` returns the NPC's position.
- `NPC_SetWeaponSkillLevel` never changes skills 0-10 (its range check is inverted); skills stay 999. It returns true for bad skills too; `NPC_GetWeaponSkillLevel` gives 0 for them.
- `NPC_GetWeaponActualClipSize` / `NPC_GetWeaponActualReloadTime` return the custom size / time, not the game's.
- `NPC_GetWeaponAccuracy` is 0.0 (not -1.0) for a weapon that doesn't exist.
- `NPC_IsMovingToPlayer` ignores `playerid`: true for every real player while the NPC follows anyone.
- `NPC_IsEnteringVehicle` is false while the NPC walks to the door (it checks the current seat, not the one it's entering). `NPC_GetEnteringVehicle(ID)`/`Seat` work.
- `NPC_IsVehicleSirenUsed` reads the vehicle's synced siren state, so it stays false after `NPC_UseVehicleSiren(true)` in the test server.
- `NPC_GetVehicleHydraThrusters` is 0 on foot and 5000 in a vehicle that isn't a Hydra (docs: -1).
- `NPC_GetCustomSkin` is 0 without a custom skin (docs: -1).
- `NPC_ExitVehicle` and `NPC_RemoveFromVehicle` return true on foot.
- `NPC_GetAnimation` only reads back `NPC_SetAnimation`, not `NPC_ApplyAnimation` (the docs say the opposite).
- `NPC_GetAll` returns the array size + 1 when there are more NPCs than fit.
- `NPC_StartPlayback` by name loads the recording, and it stays loaded (`NPC_GetRecordCount` goes up).
- `NPC_CloseNode` returns true for bad node IDs; `NPC_GetNodeType` is 0 (not -1) for bad or closed nodes; `NPC_StopPlayingNode` is true when not playing; `NPC_UpdateNodePoint` is true for points that don't exist.

## Public API

- `Npc_GetTracked(playerid)`, `Npc_SetTracked(playerid, npcid)`, `Npc_RequireTracked(playerid)` (tells the player if they have none), `Npc_GetOwner(npcid)`, `Npc_IsPlaygroundNPC(npcid)`, `Npc_Forget(npcid)`.
- `Npc_CreateForPlayer(playerid, bool:armed)`, `Npc_DestroyTracked(playerid)`, `Npc_ReleaseAll(playerid)`.
- `Npc_GetPatrolPath(playerid)`, `Npc_SetPatrolPath(playerid, pathid)`, `Npc_DestroyPatrolPath(playerid)`.
- `Npc_StartPatrolTimer`, `Npc_StopPatrolTimer`, `Npc_StartEntryWatch`, `Npc_StopEntryWatch`, `Npc_IsWatchingEntry`.
- `Npc_CreatePanel(playerid)`, `Npc_DestroyPanel(playerid)`, `Npc_HasPanel(playerid)`.
- `Npc_ForgetAllPatrolPaths()`, `Npc_Announce(playerid, text[])` (tells everyone who changed a shared setting), `Npc_HasNodeFile(nodeid)`.
- `Npc_IsValidRecordName(name[])`, `Npc_GetWeaponStateName(state, name[])`, `Npc_GetHitTypeName(hit_type, name[])`.
