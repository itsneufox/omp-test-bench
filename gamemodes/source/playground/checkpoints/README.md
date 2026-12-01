# Checkpoints Playground

Every open.mp checkpoint and race checkpoint native from `omp_checkpoint.inc`, as commands (`/cphelp`) and tests checked against the docs.

A player has at most one checkpoint and one race checkpoint. The module remembers whether it set them, so `/cpdisable`, `/cpcleanup`, `/cleanup` and leaving only disable its own, never another module's. Entering and leaving them tells the player.

## File Layout

- `api.inc`: which checkpoints the playground set, input checks, cleanup.
- `main.inc`: hooks (connect/disconnect/cleanup, enter/leave callbacks).
- `commands.inc`, `help.inc`: the commands and `/cphelp`.
- `tests.inc`: checks every native against its docs page on a real NPC (CI).

## Commands

All commands are level 0 (everyone).

| Command | Natives |
|---------|---------|
| `/cphelp` | Help |
| `/cpset [radius] [x y z]` | SetPlayerCheckpoint (default: 10 m east of you, radius 3) |
| `/cpdisable` | DisablePlayerCheckpoint |
| `/cpinfo` | IsPlayerCheckpointActive, IsPlayerInCheckpoint, GetPlayerCheckpoint |
| `/racecpset [type 0-8] [radius]` | SetPlayerRaceCheckpoint (10 m east, next 30 m east) |
| `/racecpdisable` | DisablePlayerRaceCheckpoint |
| `/racecpinfo` | IsPlayerRaceCheckpointActive, IsPlayerInRaceCheckpoint, GetPlayerRaceCheckpoint |
| `/cpcleanup` | Disables both |

## API

`CpPg_Set`, `CpPg_Disable`, `CpPg_OwnsCheckpoint`, `CpPg_SetRace`, `CpPg_DisableRace`, `CpPg_OwnsRaceCheckpoint`, `CpPg_ReleaseAll`, `CpPg_ResetPlayer`.

## open.mp 1.6.7 vs the docs

- `SetPlayerRaceCheckpoint` returns false for a type outside 0-8 (not in the docs).
- `SetPlayerCheckpoint` accepts a negative radius.
- `GetPlayerCheckpoint` keeps returning the last checkpoint after it's disabled.
- `GetPlayerCheckpoint`, `GetPlayerRaceCheckpoint` and `DisablePlayerRaceCheckpoint` return true on success and false for a player open.mp doesn't have (docs: no specific value).
