# open.mp findings

What the playground tests found by calling every native and comparing it with its page in the open.mp docs (open.mp 1.6.7.3218 / 1.6.7.3235, bundled includes). The tests assert the real behaviour with a `// docs: ...` comment, so a fix upstream makes them fail and shows up here.

## Server crashes

| Call | Result | Found in |
|------|--------|----------|
| `GetSVarNameAtIndex` / `GetPVarNameAtIndex` with an index outside `0 .. upper - 1` | "Unexpected index", then SIGSEGV | `playground/variables` |
| `SetVehicleSpawnInfo(vehicleid, 9999, ...)` (invalid model), then `DestroyVehicle(vehicleid)` | SIGSEGV in `Vehicles.so` | `playground/vehicles` |
| `argcount`, `argindex`, `argstr`, `argvalue` (args.inc) | SIGSEGV in `Pawn.so` | `playground/core` |
| `GetConsoleVarAsString` with a SA-MP name of a non-string variable (`maxplayers`, `lanmode`) | crash (docs: fixed in open.mp) | `playground/core` |

## Declared in the includes but not registered by the server

Calling any of these stops the script from loading ("Function not registered"):
`SetObjectMoveSpeed`, `SetPlayerObjectMoveSpeed`, `SetPlayerObjectNoCameraCollision`, `GetPlayerCameraTargetPlayerObject` (omp_object.inc).

## Server bugs

- `NPC_SetWeaponSkillLevel`: the range check is inverted, skills 0-10 never change (stay 999); a bad skill returns true.
- `NPC_GetVelocity` returns the NPC's position.
- `NPC_IsMovingToPlayer` ignores `playerid`; `NPC_IsEnteringVehicle` is false while walking to the door.
- `GetPlayers`, `GetVehicles`, `GetActors`, `NPC_GetAll`: return `size + 1` when more exist than fit (only `size` written).
- `GetModeRestartTime` is declared `Float:` but returns an integer (12 comes back as `0xC`).
- `GetNetworkStats` without the network component returns uninitialised memory; so do `GetPlayerCameraAspectRatio`, `GetPlayerCameraZoom`, `GetPlayerZAim` on NPCs.
- `VehicleColourIndexToColour` ignores the alpha argument (alpha byte always 0).
- `GetPlayerTrainSpeed` / `GetVehicleTrainSpeed` in a Hydra return the thruster angle as float bits.
- `uuencode` returns 0 and writes nothing.
- `cvttimestamp` (include stock) skips 29 February and reads past its month table on 31 December of leap years.
- `NPC_OpenNode` with a missing node file makes a blocking HTTP download from assets.open.mp (10 s connect / 30 s read).
- `SetMenuColumnHeader` / `AddMenuItem`: the column check is `column > columnCount` instead of `>=`, so column 2 gets past it (then fails, nothing set). Column -1 wraps to 255 and returns true without setting anything.
- `MoveObject` with speed 0 returns `cellmin`; negative speed returns a negative time; both leave the object "moving".

## Docs that don't match the server

Fixed in the docs on branch `docs/omp-1.6.7-mismatches` (itsneufox/web). About 150 smaller mismatches (wrong failure values, getters returning 0 for invalid IDs where 0 is a valid ID, "always returns true" natives that return false, undocumented limits). Each module's README lists its own:

[players](gamemodes/source/playground/players/README.md) ·
[vehicles](gamemodes/source/playground/vehicles/README.md) ·
[actors](gamemodes/source/playground/actors/README.md) ·
[textdraws](gamemodes/source/playground/textdraws/README.md) ·
[menus](gamemodes/source/playground/menus/README.md) ·
[gang zones](gamemodes/source/playground/gangzones/README.md) ·
[objects](gamemodes/source/playground/objects/README.md) ·
[pickups](gamemodes/source/playground/pickups/README.md) ·
[checkpoints](gamemodes/source/playground/checkpoints/README.md) ·
[labels](gamemodes/source/playground/labels/README.md) ·
[variables](gamemodes/source/playground/variables/README.md) ·
[database](gamemodes/source/playground/database/README.md) ·
[network](gamemodes/source/playground/network/README.md) ·
[core](gamemodes/source/playground/core/README.md) ·
[files](gamemodes/source/playground/files/README.md) ·
[NPCs](gamemodes/source/server/npcs/README.md)

Missing docs pages: `SetPlayer3DTextLabelDrawDist(ance)`, `SetPlayer3DTextLabelLOS`, `GetPlayer3DTextLabelVirtualW`, `SendRconCommandf`, `GPCI`, `GetPlayerConnectMode`; `DB_Open`/`DB_Close` are documented as `_Modern`.
