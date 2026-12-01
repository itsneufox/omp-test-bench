# NPC Playground Module

Every open.mp NPC native as a command. A player makes an NPC with `/createnpc`, and the other commands act on it: make it aim, move, drive, follow a patrol path, play a recording, change its weapon, read any of its values. The box on the right of the screen (the debug panel) shows everything about it, four times a second, and the NPC callbacks tell its owner what it's doing.

`/npchelp [1-6]` lists every command, one page per `commands_` file.

## Rules

- Each player owns at most one NPC (their "tracked" NPC) and one patrol path. They're destroyed when the player leaves or types `/cleanup`.
- `/claimnpc [id]` takes control of another NPC. Players can only take playground NPCs whose owner isn't online; moderators can take any NPC. A claimed NPC made by another script (like the trains) is only let go on `/cleanup`, never destroyed.
- Recordings and navigation nodes are shared by the whole server, so `/npcloadrecord`, `/npcunloadrecord`, `/npcunloadallrecords`, `/npcopennode`, `/npcclosenode` and `/npcsetnodepoint` need a moderator.
- Recordings are loaded by name only (`/npcloadrecord TRAIN_UNITY_TO_MARKET` loads `npcmodes/recordings/TRAIN_UNITY_TO_MARKET.rec`); names with `/`, `\` or `.` are refused.
- NPCs are players too: they take player IDs (from the top) and need `max_bots` in `config.json` (20 by default).

## File Layout

- `api.inc`: tracked NPCs and owners, patrol paths, timers, the debug panel, creating and destroying.
- `main.inc`: hooks, the timers, the NPC callbacks, the debug panel text and `/playgroundstatus`.
- `commands_manage.inc`, `commands_combat.inc`, `commands_settings.inc`, `commands_movement.inc`, `commands_vehicles.inc`, `commands_info.inc`: the commands.
- `help.inc`: `/npchelp`. Add a line there when you add a command.
- `tests.inc`: makes real NPCs and runs every command on them with random input (run by CI).

## Good to know (found while testing)

- `NPC_Create` returns `INVALID_PLAYER_ID` (65535), not `INVALID_NPC_ID`, when the server is full. Check `NPC_IsValid` instead of the ID.
- `NPC_Destroy` takes effect a server tick later: `NPC_IsValid` is still true right after it.
- Spawning gives an NPC the skin of class 0, so set the skin after `NPC_Spawn`.
- `NPC_GetKeys` gives up/down and left/right back as unsigned 16-bit numbers (`-128` comes back as `65408`).

## Public API

- `Npc_GetTracked(playerid)`, `Npc_SetTracked(playerid, npcid)`, `Npc_RequireTracked(playerid)` (tells the player if they have none), `Npc_GetOwner(npcid)`, `Npc_IsPlaygroundNPC(npcid)`, `Npc_Forget(npcid)`.
- `Npc_CreateForPlayer(playerid, bool:armed)`, `Npc_DestroyTracked(playerid)`, `Npc_ReleaseAll(playerid)`.
- `Npc_GetPatrolPath(playerid)`, `Npc_SetPatrolPath(playerid, pathid)`, `Npc_DestroyPatrolPath(playerid)`.
- `Npc_StartPatrolTimer`, `Npc_StopPatrolTimer`, `Npc_StartEntryWatch`, `Npc_StopEntryWatch`, `Npc_IsWatchingEntry`.
- `Npc_CreatePanel(playerid)`, `Npc_DestroyPanel(playerid)`, `Npc_HasPanel(playerid)`.
- `Npc_IsValidRecordName(name[])`, `Npc_GetWeaponStateName(state, name[])`, `Npc_GetHitTypeName(hit_type, name[])`.
