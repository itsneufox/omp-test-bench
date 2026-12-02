# Pickups Playground

Every open.mp pickup native from `omp_pickup.inc`, as commands (`/pickuphelp`) and tests checked against the docs.

Each player has up to 5 global pickups (`CreatePickup` or `AddStaticPickup`) and 5 player pickups. Commands only act on those. Everything is destroyed on `/pickupcleanup`, `/cleanup` and when the player leaves. Picking one up tells the player which pickup it was.

`AddStaticPickup` returns no ID, so `PickupPg_AddStatic` reserves the lowest free ID with `CreatePickup`, frees it, and checks `AddStaticPickup` took it (open.mp gives a new pickup the lowest free ID; the tests check this).

## File Layout

- `api.inc`: per-player pickups and player pickups, caps, input checks, cleanup.
- `main.inc`: hooks (connect/disconnect/cleanup, pick-up callbacks).
- `commands.inc`, `help.inc`: the commands and `/pickuphelp` (2 pages).
- `tests.inc`: checks every native against its docs page, caps, ownership and cleanup (CI).

## Commands

All commands are level 0 (everyone).

| Command | Natives |
|---------|---------|
| `/pickuphelp [page]` | Help |
| `/pickupcreate [model] [type] [world]`, `/pickupstatic [model] [type] [world]` | CreatePickup, AddStaticPickup |
| `/pickupdestroy [id]`, `/pickuplist` | DestroyPickup, IsValidPickup |
| `/pickupinfo [id]` | GetPickupModel/Type/VirtualWorld/Pos, IsPickupStreamedIn, IsPickupHiddenForPlayer |
| `/pickuppos [id] [x y z]`, `/pickupmodel`, `/pickuptype`, `/pickupworld` | SetPickupPos/Model/Type/VirtualWorld |
| `/pickuphide [id]`, `/pickupshow [id]` | HidePickupForPlayer, ShowPickupForPlayer (for you only) |
| `/ppickupcreate`, `/ppickupdestroy`, `/ppickuplist`, `/ppickupinfo`, `/ppickuppos`, `/ppickupmodel`, `/ppickuptype`, `/ppickupworld` | The player pickup natives |
| `/pickupcleanup` | Destroys all your pickups |

## API

`PickupPg_Create`, `PickupPg_AddStatic`, `PickupPg_Destroy`, `PickupPg_OwnsPickup`, `PickupPg_GetPickup`, `PickupPg_CountPickups`, `PickupPg_GetPickupOwner`; `PickupPg_CreatePlayer`, `PickupPg_DestroyPlayer`, `PickupPg_OwnsPlayerPickup`, `PickupPg_GetPlayerPickup`, `PickupPg_CountPlayerPickups`; `PickupPg_ReleaseAll`, `PickupPg_ResetPlayer`.

## open.mp 1.6.7 vs the docs

- `SetPickupPos/Model/Type/VirtualWorld`, `SetPlayerPickup*`, `HidePickupForPlayer` and `ShowPickupForPlayer` return false for an invalid pickup or player (docs: always true).
- `CreatePlayerPickup` returns 0 (also a valid ID) for a player open.mp doesn't have (docs: -1), so the module checks `IsValidPlayerPickup` instead.
- `AddStaticPickup` returns 1 even when the pool is full and nothing was added (docs: 0 on failure).
- `GetPickupModel` / `GetPickupVirtualWorld` (and the player versions) return 0 for an invalid pickup; the docs name no failure value.
