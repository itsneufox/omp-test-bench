# Actors Playground

Every open.mp actor native (`omp_actor.inc`) as a command, and a test that checks it against its docs page. `/actorhelp [1-2]` lists the commands.

## Rules

- Each player can make up to 3 playground actors (`/actorcreate`, in their virtual world, 2 m east of them). They're destroyed by `/actorcleanup`, `/cleanup` and when the player leaves.
- Commands act on the selected actor: a new actor is selected automatically, `/actorselect [id]` picks another one of yours (playground actors or your `/createactor` actor). `/actordestroy` only destroys playground actors.
- A command without values shows the current state; with values it sets it, then shows it.
- Skins 0-311.

## Commands

All commands are level 0 (everyone).

| Command | Natives |
|---------|---------|
| `/actorcreate [skin]` | CreateActor |
| `/actorselect [id]`, `/actorlist` | picks / lists your actors, GetActors |
| `/actordestroy [id or all]`, `/actorcleanup` | DestroyActor |
| `/actorpos [x y z or here]` | Get/SetActorPos |
| `/actorangle [angle]` | Get/SetActorFacingAngle |
| `/actorhealth [hp]` | Get/SetActorHealth |
| `/actorinvulnerable [1/0]` | SetActorInvulnerable, IsActorInvulnerable |
| `/actorskin [skin]` | Get/SetActorSkin |
| `/actorvw [world]` | Get/SetActorVirtualWorld |
| `/actoranim [lib] [name] [delta] [loop] [lockx] [locky] [freeze] [time]` | ApplyActorAnimation, GetActorAnimation |
| `/actorclearanim` | ClearActorAnimations |
| `/actorinfo` | IsValidActor, IsActorStreamedIn, GetActorSpawnInfo, GetActorSkin |
| `/actorhelp [page]` | this list |

## File Layout

- `api.inc`: who owns which actor, the selected actor, creating and destroying.
- `main.inc`: hooks (cleanup on `/cleanup`, disconnect and gamemode exit).
- `commands_manage.inc`, `commands_state.inc`: the commands.
- `help.inc`: `/actorhelp`. Add a line there when you add a command.
- `tests.inc`: every native on real actors, invalid IDs, the commands, and an NPC for `IsActorStreamedIn` (waits for one streamer pass, at most 1.2 s).

## Public API

- `PgActor_Create(playerid, skin, x, y, z, angle)`, `PgActor_Destroy(playerid, actorid)`, `PgActor_DestroyAll(playerid)`.
- `PgActor_Get(playerid, index)`, `PgActor_GetCount(playerid)`, `PgActor_GetOwner(actorid)`, `PgActor_CanUse(playerid, actorid)`.
- `PgActor_Select(playerid, actorid)`, `PgActor_GetSelected(playerid)`, `PgActor_RequireSelected(playerid)`, `PgActor_IsValidSkin(skin)`.

## Docs vs open.mp 1.6.7

- `GetActors(array, size)` returns `size + 1` when there are more actors than fit (it only writes `size`); the docs say it returns the number stored.

Not on the docs pages:

- `SetActorFacingAngle` wraps the angle into 0-360 (400 becomes 40).
- `GetActorSpawnInfo` keeps the `CreateActor` values after `SetActorPos`/`SetActorSkin`.
- `CreateActor` and `SetActorSkin` accept any skin number (20000 works); the commands only take 0-311.
- `IsActorStreamedIn` only turns true after a streamer pass (`stream_rate`, 1000 ms here).
