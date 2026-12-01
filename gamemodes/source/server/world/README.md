# World Playground Module

Test things each player can make for themselves: four vehicles (an NRG-500, an Infernus, a Brown Streak train and a Hydra, parked by the shell game tables), one object (a box) and one actor. A player has at most one of each; making a new one replaces the old one.

Players get their four vehicles when they log in. Everything is destroyed when they leave or type `/cleanup`.

Trains can't be made with `CreateVehicle` (it returns 0 for models 537 and 538), so the train is made with `AddStaticVehicleEx`. Destroying it also removes its carriages.

## File Layout

- `api.inc`: the vehicle spots, the per-player vehicles/object/actor, creating and destroying them.
- `main.inc`: the `OnPlaygroundCleanup` callback, the hooks and the commands.
- `tests.inc`: checks creating, replacing and cleaning up everything (run by CI).

## Commands

| Command | What it does |
|---------|--------------|
| `/worldhelp` | This list |
| `/spawnvehicles`, `/destroyvehicles` | Respawn or remove your four test vehicles |
| `/createobject`, `/destroyobject` | A box 5 m east of you |
| `/createactor`, `/destroyactor` | An actor 8 m east of you |
| `/cleanup` | Destroy everything you own in the playground (NPC, path, vehicles, object, actor, shell game) |

`/playgroundstatus` (in the NPC module) shows the IDs of everything you own.

## OnPlaygroundCleanup

`OnPlaygroundCleanup(playerid)` is called by `/cleanup` and when a player leaves. Every playground module hooks it to destroy what that player owns:

```pawn
hook OnPlaygroundCleanup(playerid)
{
    MyThing_DestroyFor(playerid);
    return 0;
}
```

## Public API

- `World_CreateVehicles(playerid)` (returns how many were made), `World_DestroyVehicles(playerid)`, `World_GetVehicle(playerid, slot)`, `World_GetVehicleModel(slot)`, `World_GetVehicleOwner(vehicleid)`, `World_IsTrainModel(model)`.
- Slots: `WORLD_VEHICLE_BIKE`, `WORLD_VEHICLE_CAR`, `WORLD_VEHICLE_TRAIN`, `WORLD_VEHICLE_HYDRA`.
- `World_CreateObject(playerid)`, `World_DestroyObject(playerid)`, `World_GetObject(playerid)`.
- `World_CreateActor(playerid)`, `World_DestroyActor(playerid)`, `World_GetActor(playerid)`.
- `World_ReleaseAll(playerid)`, `World_CleanupPlayer(playerid)` (calls `OnPlaygroundCleanup`).

Change where the vehicles park in `World_VehicleSpots` in `api.inc`.
