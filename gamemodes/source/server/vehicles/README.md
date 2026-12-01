# Vehicles Module

Personal vehicles. Each player can have up to `MAX_VEHICLES_PER_PLAYER` (3); spawning another removes their oldest. They disappear when the player leaves or the vehicle is destroyed.

It's also the example of **PawnPlus lists**: each player's vehicles are a `List:` that grows and shrinks by itself.

Models 569 and 570 are excluded: open.mp cannot destroy a standalone train
carriage through `DestroyVehicle`, which would leave it in the vehicle pool.

## File Layout

- `api.inc`: the per-player lists, the owner of each vehicle, spawning and destroying.
- `main.inc`: creates a player's list on connect and cleans it up on disconnect.

## Public API

- `Vehicle_SpawnForPlayer(playerid, modelid, colour1 = -1, colour2 = -1)`: returns the vehicle ID or `INVALID_VEHICLE_ID`.
- `Vehicle_Destroy(vehicleid)`, `Vehicle_DestroyAllForPlayer(playerid)`.
- `Vehicle_GetOwner(vehicleid)`, `Vehicle_GetCount(playerid)`, `Vehicle_GetPlayerVehicle(playerid, index)`.
- `Vehicle_IsValidModel(modelid)`, `Vehicle_FormatPlayerVehicles(playerid, output[])`.
