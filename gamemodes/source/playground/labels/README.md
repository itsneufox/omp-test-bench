# Labels Playground

Every open.mp 3D text label native (`omp_textlabel.inc`) as a command, and tests that check each one against its docs page. `/labelhelp [1-2]` lists the commands.

## Rules

- Each player has up to `LABELS_MAX_PER_PLAYER` (5) global labels and 5 player labels. Commands take the slot (1-5), never a raw label ID, so nobody can change someone else's label.
- Labels are deleted on `/labelcleanup`, `/cleanup` and when the player leaves (`OnPlaygroundCleanup`).
- Label text is always passed as a `%s` argument (the natives format their text), so `%` in a label is safe.
- `/labelattach ... npc` and `/plabelcreate npc ...` use your NPC from `/createnpc` (NPC module).

## Commands

All commands are level 0 (everyone).

| Command | Natives |
|---------|---------|
| `/labelhelp [page]` | |
| `/labelcreate [text]` | `Create3DTextLabel` (at your position and world) |
| `/labeldelete [slot]` | `Delete3DTextLabel`, `IsValid3DTextLabel` |
| `/labeltext [slot] [RRGGBBAA] [text]` | `Update3DTextLabelText`, `Get3DTextLabelColour` |
| `/labelinfo [slot]` | `Get3DTextLabelText/Colour/Pos/DrawDistance/LOS/VirtualWorld/AttachedData`, `IsValid3DTextLabel`, `Is3DTextLabelStreamedIn` |
| `/labeldrawdist [slot] [0-300]` | `Set3DTextLabelDrawDistance` |
| `/labellos [slot] [1 or 0]` | `Set3DTextLabelLOS` |
| `/labelworld [slot] [world]` | `Set3DTextLabelVirtualWorld` |
| `/labelattach [slot] [me/npc/vehicle] [z]` | `Attach3DTextLabelToPlayer`, `Attach3DTextLabelToVehicle` (your current vehicle) |
| `/labellist` | your labels and their text |
| `/labelcleanup` | deletes all of yours |
| `/plabelcreate [here/me/npc/vehicle] [text]` | `CreatePlayer3DTextLabel` (attached at creation, or where you stand) |
| `/plabeldelete [slot]` | `DeletePlayer3DTextLabel`, `IsValidPlayer3DTextLabel` |
| `/plabeltext [slot] [RRGGBBAA] [text]` | `UpdatePlayer3DTextLabelText` |
| `/plabelinfo [slot]` | `GetPlayer3DTextLabel...` (text, colour, pos, draw distance, LOS, world, attached data) |
| `/plabeldrawdist [slot] [0-300]` | `SetPlayer3DTextLabelDrawDistance` |
| `/plabellos [slot] [1 or 0]` | `SetPlayer3DTextLabelLOS` |

The deprecated spellings (`Get3DTextLabelColor`, `GetPlayer3DTextLabelColor`, `GetPlayer3DTextLabelDrawDist`, `SetPlayer3DTextLabelDrawDist`, `GetPlayer3DTextLabelVirtualW`, `GetPlayer3DTextLabelAttached`) are the same natives: the new names are `= old name` aliases in the include. Calling them by name is warning 234 (an error with `-E`), so `tests.inc` calls them through `__emit(sysreq.c ...)`.

## Public API

- `Labels_CreateGlobal(playerid, text[], colour, x, y, z, draw_distance, world, test_los)` returns the slot (0-based) or -1; `Labels_GetGlobal(playerid, slot)`, `Labels_DestroyGlobal(playerid, slot)`, `Labels_CountGlobal(playerid)`.
- `Labels_CreatePlayer(playerid, text[], colour, x, y, z, draw_distance, attached_player, attached_vehicle, test_los)`, `Labels_GetPlayer`, `Labels_DestroyPlayer`, `Labels_CountPlayer`.
- `Labels_ReleaseAll(playerid)` (returns how many were deleted), `Labels_ResetPlayer(playerid)`.

## Docs vs open.mp 1.6.7

- `GetPlayer3DTextLabelVirtualWorld`: docs say it gives the label's world. Player labels have no world: it returns the player's world (and there's no setter).
- `Attach3DTextLabelToVehicle` / `Update3DTextLabelText` / `UpdatePlayer3DTextLabelText`: docs say no specific return value; they return true, false for an invalid label/vehicle.
- Attaching a label to a vehicle after a player keeps the player in `Get3DTextLabelAttachedData` (docs don't say).
- The global pool holds exactly `MAX_3DTEXT_GLOBAL` (1024) labels; the next `Create3DTextLabel` gives `INVALID_3DTEXT_ID` as documented.
- `Set3DTextLabelVirtualWorld` is declared `bool:` but the server registers it returning `int` (it returns 1).
- No docs pages for `SetPlayer3DTextLabelDrawDist`, `SetPlayer3DTextLabelDrawDistance`, `SetPlayer3DTextLabelLOS`, `GetPlayer3DTextLabelVirtualW`.
