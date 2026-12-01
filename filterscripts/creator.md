# Ultimate Creator (filterscripts/creator.pwn)

In-game map editor by NexiusTailer: [Ultimate-Creator](https://github.com/NexiusTailer/Ultimate-Creator)
v1.4.6, English build (`v1.4.6/English/creator.pwn`). License: AGPL-3.0, see
[creator.LICENSE](creator.LICENSE). Patched copies stay under AGPL-3.0, and the
source has to be offered to anyone who uses it (this repo is public, so it is).

Open to everyone (the upstream `ONLY_FOR_RCON_ADMINS` switch is off). `/edit`
(or `/flymode`) enters and leaves the editor; every other creator command only
works inside it. Maps are saved in `scriptfiles/` (`ucmaps.lst` plus one file
per map), and anyone in the editor can open, save or delete them. Upstream
limits are kept: 4096 objects, actors, pickups and 3D texts, 512 map icons,
1000 removed buildings per map.

Dependencies: Streamer (bundled) and foreach (`gamemodes/source/dependencies/foreach.inc`,
Open-GTO/foreach v2.2.8, MPL-1.1). Filterscripts are compiled with
`-igamemodes/source/dependencies -iqawno/include` and warnings as errors.
YSF is listed in upstream's `pawn.json` but the script never includes it. The
few natives it uses that 0.3.7 lacked (`GetGravity`, `GetObjectModel`,
`GetPlayerObjectModel`, `GetVehicleComponentInSlot`) are built into open.mp.
ColAndreas isn't bundled, so these features say "only available after
ColAndreas connection": sticking objects, vehicles, actors, pickups and labels
to the ground (`/stickobj`, `/inclineobj`, `/stickveh`, ...), and copying or
removing the default GTA map objects (`/copyobjects`, `/remobjects`).

## Editor world

Everything the map creates lives in virtual world **9000**
(`CREATOR_VIRTUAL_WORLD`). Players outside the editor never see it or collide
with it. The creator has one map that every editor works on together, so all
editors share this one world instead of getting one each (a world per player
would need a map per player, which means rewriting the script).

- `/edit` moves you into world 9000. Leaving the editor puts you back in world 0
  (at the camera's position, like upstream). Leaving also hides the map's gang
  zones and checkpoints.
- Streamer objects, pickups, 3D texts, map icons and actors are created in
  world 9000. Vehicles are too, and they go back to it when they respawn. The
  world you set for a pickup or 3D text (`/pvw`, `/lvw`) is still saved into
  the exported map, but in the editor the item stays in world 9000.
- Gang zones, checkpoints, race checkpoints and removed buildings have no world
  of their own. They are shown or applied to editors only, when they enter the
  editor. A removed building stays removed for that player until they reconnect.
- `/setvw` and the "teleport to virtual world" dialog refuse to change your world.
- If something else moves an editor out of world 9000 (for example `/gethere`),
  the editor moves them back. Anyone who ends up in world 9000 without editing
  (for example by `/goto` to an editor) goes back to world 0.
- `tests/lint.py` fails if any other script uses world 9000.

## Test bench patches

Every change is marked `// test bench:` in the source.

Compiling against the open.mp includes:

| Patch | Why |
|-------|-----|
| `#define SAMP_COMPAT` before `<a_samp>` | untagged natives, both spellings and the legacy API. Without it there are about 400 tag and deprecation warnings. |
| `INVALID_3DTEXT_ID` redefined as untagged `65535` | the script keeps label ids untagged; open.mp tags the constant `Text3D`. |
| `MAPICON`, `SELECT_OBJECT` string macros renamed `UC_MAPICON`, `UC_SELECT_OBJECT` | open.mp uses those names for its own tags, which broke `MAPICON_LOCAL`. |
| `const fontface[]` in `uc_Set(Dynamic)ObjectMaterialText`, `const text[]` in `ShowCreatorDialog` | `FontNames` and string literals are const. |
| 11 `0`/`1` arguments changed to `false`/`true` (`SetTimerEx`, `TogglePlayerSpectating`, `EnablePlayerCameraTarget`) | bool tags |
| `#error` if streamer.inc or foreach.inc is missing | upstream `#tryinclude`s them and would silently build without them. |

Test bench behaviour:

| Patch | Why |
|-------|-----|
| `CREATOR_VIRTUAL_WORLD`, `tb_CreateDynamicObject/Pickup/MapIcon/3DTextLabel/Actor`, `tb_CreateVehicle`, `tb_AddStaticVehicle` | force everything into the editor world (see above). |
| world changes for pickups and labels (`Streamer_SetIntData`) stay in the editor world | see above |
| `tb_EnterEditorWorld` / `tb_LeaveEditorWorld` (called from `FlyMode`, `CancelFlyMode`, `OnPlayerSpawn`) | move the player in and out, and show or hide gang zones, checkpoints and removed buildings |
| Editors only in `RemoveBuilding`, `uc_GangZoneShowForAll` and the checkpoint loops; no `RemoveBuildingForPlayer` on connect | so other players don't see these, and their own checkpoints aren't touched |
| `OnPlayerUpdate` keeps the world right | see above |
| `OnPlayerConnect` resets `ucCameraMode` | so a new player in a freed slot isn't treated as an editor |
| `/setvw` and the world dialog are locked | see above |
| `OnPlayerCommandText`: outside the editor only `/edit` and `/flymode` are handled | Pawn.CMD gives filterscripts the command before the gamemode, and the creator's `/time` and `/settime` would otherwise hide the gamemode's. |
| `[creator] editor virtual world: 9000` printed on load | `tests/run.py --smoke` checks it |

Not changed: `/weather`, `/time` and `/gravity` inside the editor still change
these for the whole server (that is how upstream does it).

UI: two player textdraws per player (aim point and hold info), made on connect.
No global textdraws.
