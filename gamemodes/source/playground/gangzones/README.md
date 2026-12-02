# Gangzones Playground

Every open.mp gang zone native, as commands (`/gzhelp`) and tests checked against the docs.

## Rules

- `/gzcreate [size]` makes a global zone, `/pgzcreate [size]` a player zone: a square around you (10-2000, default 100), shown to you and selected. The other commands change the selected zone.
- A player owns at most `GZ_MAX_GLOBAL_PER_PLAYER` (10) global and `GZ_MAX_PLAYER_ZONES` (20) player zones; the playground holds at most `GZ_MAX_GLOBAL_TOTAL` (256) global zones (the server has 1024).
- The `...all` commands only take global zones and tell everyone who used them.
- Destroyed on `/gzcleanup`, `/cleanup` and when the owner leaves.

## Commands (all level 0)

| Command | Natives |
|---------|---------|
| `/gzhelp` | |
| `/gzcreate [size]`, `/pgzcreate [size]` | `GangZoneCreate`, `CreatePlayerGangZone`, `GangZoneShowForPlayer`, `PlayerGangZoneShow` |
| `/gzlist`, `/gzselect [g/p] [id]` | `IsGangZoneVisibleForPlayer`, `IsPlayerGangZoneVisible` |
| `/gzinfo` | `IsValid(Player)GangZone`, `(Player)GangZoneGetPos`, colour/flash getters, `IsPlayerIn(Player)GangZone` |
| `/gzshow [colour]`, `/gzhide` | `GangZoneShowForPlayer` / `HideForPlayer`, `PlayerGangZoneShow` / `Hide` |
| `/gzflash [colour]`, `/gzstopflash` | `GangZoneFlashForPlayer` / `StopFlashForPlayer`, `PlayerGangZoneFlash` / `StopFlash` |
| `/gzcheck [1/0]` | `UseGangZoneCheck`, `UsePlayerGangZoneCheck` |
| `/gzshowall`, `/gzhideall`, `/gzflashall`, `/gzstopflashall` | `GangZoneShowForAll`, `HideForAll`, `FlashForAll`, `StopFlashForAll` |
| `/gzdestroy`, `/gzcleanup` | `GangZoneDestroy`, `PlayerGangZoneDestroy` |

Entering/leaving a checked zone and clicking a zone on the map (`OnPlayerEnter/Leave(Player)GangZone`, `OnPlayerClick(Player)GangZone`) tell you in chat.

## API (`api.inc`)

- `Gz_Create(playerid, kind, minx, miny, maxx, maxy)` (`GZ_KIND_GLOBAL` / `GZ_KIND_PLAYER`), `Gz_Destroy(playerid, kind, zoneid)`, `Gz_ReleaseAll(playerid)`.
- `Gz_GetOwner(zoneid)` (global zones), `Gz_IsOwned`, `Gz_GetGlobalCount`, `Gz_GetGlobalTotal`, `Gz_GetPlayerZoneCount`, `Gz_GetPlayerZone`, `Gz_GetSelectedKind`, `Gz_GetSelectedId`, `Gz_Select`, `Gz_RequireSelected`.

## Docs vs open.mp 1.6.7.3235 (checked by tests.inc)

- `IsPlayerInGangZone` / `IsPlayerInPlayerGangZone` (and the enter/leave callbacks) only work for zones **shown** to the player, not just checked with `UseGangZoneCheck`. Turning the check off keeps the last answer instead of resetting it.
- `GangZoneCreate` sorts swapped corners (docs: wrong order is "glitchy").
- `CreatePlayerGangZone` returns **0**, not -1, for a player who isn't in the pool (nothing is created); check `IsValidPlayerGangZone`.
- `GangZoneGetPos` / `PlayerGangZoneGetPos` docs: always true. They return false for a bad zone.
- Hide/Flash/StopFlash natives (docs: no specific values) return false for a bad zone and true otherwise, even when the zone is hidden (a hidden zone can be set flashing).
- The `...Color` spellings are deprecated (warning 234, an error with `-E`); the tests call the `...Colour` names (see `tests/coverage_allow/textdraws.txt`).
