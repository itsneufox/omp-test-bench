# Vehicles Playground

Every open.mp vehicle native (`omp_vehicle.inc`) as a command, and a test that checks it against its docs page. `/vehhelp [1-4]` lists the commands, one page per `commands_` file.

## Rules

- Each player can make up to 3 playground vehicles (`/vehcreate`, `/vehstatic`, `/vehstaticex`). Trains always go through `AddStaticVehicleEx`. They're destroyed by `/vehcleanup`, `/cleanup` and when the player leaves.
- Commands act on the player's target: the vehicle they're in, or else the one picked with `/vehselect` (a new vehicle is picked automatically). Players can pick their playground vehicles, their `/spawnvehicles` vehicles and their `/v` vehicles. `/vehdestroy` only destroys playground vehicles.
- A command without values shows the current state; with values it sets it, then shows it.
- `/vehmanualengine confirm` and `/vehfriendlyfire confirm` are global and stay on until the server restarts; they're announced to everyone.
- `/vehspawninfo` only takes models 400-611 (no carriages) and never swaps a train's model (see below).

## Commands

All commands are level 0 (everyone).

| Command | Natives |
|---------|---------|
| `/vehcreate [model] [c1] [c2] [delay] [siren]` | CreateVehicle (trains: AddStaticVehicleEx) |
| `/vehstatic [model] [c1] [c2]` | AddStaticVehicle |
| `/vehstaticex [model] [c1] [c2] [delay] [siren]` | AddStaticVehicleEx |
| `/vehselect [id]`, `/vehlist` | picks / lists your vehicles |
| `/vehdestroy [id or all]`, `/vehcleanup` | DestroyVehicle |
| `/vehrespawn` | SetVehicleToRespawn |
| `/vehpool [model]` | GetVehicles, GetVehicleModelsUsed, GetVehicleModelCount |
| `/vehmanualengine confirm` | ManualVehicleEngineAndLights |
| `/vehfriendlyfire confirm` | EnableVehicleFriendlyFire |
| `/vehpos [x y z or here]` | Get/SetVehiclePos |
| `/vehangle [angle]` | Get/SetVehicleZAngle |
| `/vehrot` | GetVehicleRotationQuat, GetVehicleRotation, GetVehicleMatrix |
| `/vehdist [x y z]` | GetVehicleDistanceFromPoint |
| `/vehvel [x y z]`, `/vehangvel x y z` | Get/SetVehicleVelocity, SetVehicleAngularVelocity |
| `/vehhealth [hp]`, `/vehrepair` | Get/SetVehicleHealth, IsVehicleDead, RepairVehicle |
| `/vehdamage [panels doors lights tyres]` | Get/UpdateVehicleDamageStatus |
| `/vehvw [world]`, `/vehint [interior]` | Get/SetVehicleVirtualWorld, LinkVehicleToInterior, GetVehicleInterior |
| `/vehparams [engine ... objective]` | Get/SetVehicleParamsEx (-1 keeps the current value) |
| `/vehdoors [fl fr rl rr]`, `/vehwindows [fl fr rl rr]` | Get/SetVehicleParamsCarDoors, Get/SetVehicleParamsCarWindows |
| `/vehsiren [1/0]` | Set/GetVehicleParamsSirenState, GetVehicleSirenState |
| `/vehsirenfit [1/0]` | ToggleVehicleSirenEnabled, IsVehicleSirenEnabled |
| `/vehobjective [objective] [doors]` | SetVehicleParamsForPlayer |
| `/vehtrailer [attach id or detach]` | AttachTrailerToVehicle, DetachTrailerFromVehicle, IsTrailerAttachedToVehicle, GetVehicleTrailer, GetVehicleCab |
| `/vehcolour [c1 c2]` (`/vehcolor`) | ChangeVehicleColours, GetVehicleColours |
| `/vehpaintjob [0-3]` | ChangeVehiclePaintjob, GetVehiclePaintjob |
| `/vehcomp [add or remove] [id]` | Add/RemoveVehicleComponent, GetVehicleComponentInSlot, GetVehicleComponentType |
| `/vehcancomp [component] [model]` | VehicleCanHaveComponent |
| `/vehplate [text]` | Set/GetVehicleNumberPlate |
| `/vehrandcolour [model]` (`/vehrandcolor`) | GetRandomVehicleColourPair |
| `/vehcolourhex [index] [alpha]` (`/vehcolorhex`) | VehicleColourIndexToColour |
| `/vehinfo` | GetVehicleModel, GetVehicleSeats, IsValidVehicle, IsVehicleDead, IsVehicleStreamedIn, ... |
| `/vehmodelinfo [model] [type]` | GetVehicleModelInfo, GetVehicleMaxPassengers |
| `/vehspawninfo [model c1 c2 delay interior]` | Get/SetVehicleSpawnInfo |
| `/vehrespawndelay [s]` | Get/SetVehicleRespawnDelay, GetVehicleRespawnTick |
| `/vehoccupants` | GetVehicleDriver, GetVehicleLastDriver, GetVehicleOccupant, CountVehicleOccupants, IsVehicleOccupied, HasVehicleBeenOccupied, GetVehicleOccupiedTick |
| `/vehaircraft` | GetVehicleLandingGearState, GetVehicleHydraReactorAngle, GetVehicleTrainSpeed |
| `/vehplayerstate [player]` | IsPlayerInModShop, GetPlayerSirenState, GetPlayerLandingGearState, GetPlayerHydraReactorAngle, GetPlayerTrainSpeed |
| `/vehhelp [page]` | this list |

## File Layout

- `api.inc`: who owns which playground vehicle, the target vehicle, creating and destroying.
- `main.inc`: hooks (cleanup on `/cleanup`, disconnect and gamemode exit).
- `commands_manage.inc`, `commands_state.inc`, `commands_look.inc`, `commands_info.inc`: the commands.
- `help.inc`: `/vehhelp`. Add a line there when you add a command.
- `tests.inc`: every native on real vehicles, invalid IDs, the commands, and an NPC driving a Hydra for the driver natives.

## Public API

- `PgVehicle_Create(playerid, modelid, x, y, z, angle, colour1 = -1, colour2 = -1, respawn_delay = -1, siren = false, how = PGVEH_CREATE_VEHICLE)` (`PGVEH_CREATE_STATIC`, `PGVEH_CREATE_STATIC_EX`), `PgVehicle_Destroy(playerid, vehicleid)`, `PgVehicle_DestroyAll(playerid)`.
- `PgVehicle_Get(playerid, index)`, `PgVehicle_GetCount(playerid)`, `PgVehicle_GetOwner(vehicleid)`, `PgVehicle_CanUse(playerid, vehicleid)`.
- `PgVehicle_Select(playerid, vehicleid)`, `PgVehicle_GetSelected(playerid)`, `PgVehicle_GetTarget(playerid)`, `PgVehicle_RequireTarget(playerid)`.
- `PgVehicle_IsValidModel(modelid)`.

## Docs vs open.mp 1.6.7

The tests check what the server really does:

- `CreateVehicle` returns `INVALID_VEHICLE_ID` for trains (537, 538); the docs say 0.
- `ChangeVehiclePaintjob` returns false for an invalid vehicle; the docs say it always returns true.
- `AttachTrailerToVehicle` returns false for invalid vehicles; the docs say it always returns true.
- `GetVehicleCab` returns `INVALID_VEHICLE_ID` without a cab; the docs say 0.
- `GetVehicleSeats` / `GetVehicleMaxPassengers` count passenger seats (Infernus: 1); the docs say "number of seats".
- `VehicleColourIndexToColour` ignores `alpha`: the alpha byte is always 0 (colour 1 gives `0xF5F5F500`).
- `GetVehicles(array, size)` returns `size + 1` when there are more vehicles than fit (it only writes `size`); the docs say it returns the number stored.
- `GetPlayerTrainSpeed` / `GetVehicleTrainSpeed` in a Hydra give the reactor angle's bits (5000 comes back as the float with bits `0x1388`).
- `GetVehicleLandingGearState` is `LANDING_GEAR_STATE_UP` for a vehicle that never had a driver.

Not on the docs pages:

- `SetVehicleSpawnInfo` accepts any model ID (it returns true for 9999); after that, `DestroyVehicle` on that vehicle crashes the server. `/vehspawninfo` only takes valid models.
- `RepairVehicle` sets the bonnet and boot params to 0 (closed).
- `SetVehicleParamsEx` and the door/window setters store -1 as "unset"; it doesn't mean "unchanged". The commands keep the current value for -1 themselves.
- `GetVehicleSirenState` follows the driver's sync, not `SetVehicleParamsSirenState`.
- `AddVehicleComponent` returns true for a component the model can't have, but doesn't install it.
- `GetRandomVehicleColourPair` returns true for an invalid model.
- `GetVehicleOccupiedTick` / `GetVehicleRespawnTick` are milliseconds since the vehicle was occupied / spawned.
