# Objects Playground

Every open.mp global object, player object, attached object and custom model native from `omp_object.inc`, as commands (`/objhelp`) and tests checked against the docs. These are open.mp's own objects, not the Streamer plugin's.

Each player has up to 5 global objects, 5 player objects and the attached slots they set with `/attobj`. Commands only act on those (never on the shell game tables, the world box or another module's attached slots). Everything is removed on `/objcleanup`, `/cleanup` and when the player leaves.

## File Layout

- `api.inc`: per-player objects, player objects and attached slots, the caps, the default camera collision setting, the custom model limit, and local names for the three deprecated natives.
- `main.inc`: hooks (connect/disconnect/cleanup, editing and selecting callbacks, moved callbacks).
- `commands_global.inc`, `commands_player.inc`, `commands_attached.inc`, `commands_models.inc`: the commands.
- `help.inc`: `/objhelp`, one page per commands file.
- `tests.inc`: checks every native against its docs page, the caps, ownership and cleanup (CI).

## Commands

All commands are level 0 (everyone).

| Command | Natives |
|---------|---------|
| `/objhelp [page]` | Help (4 pages) |
| `/objcreate [model] [draw distance]`, `/objdestroy [id]`, `/objlist` | CreateObject, DestroyObject, IsValidObject, GetObjectModel |
| `/objinfo [id]` | GetObjectType, GetObjectPos/Rot, GetObjectDrawDistance, IsObjectNoCameraCol, IsObjectMoving |
| `/objpos [id] [x y z]`, `/objrot [id] [rx ry rz]` | Get/SetObjectPos, Get/SetObjectRot |
| `/objmove [id] [dx dy dz] [speed] [rx ry rz]`, `/objstop [id]`, `/objmoveinfo [id]` | MoveObject, StopObject, IsObjectMoving, GetObjectMoveSpeed, GetObjectMovingTargetPos/Rot |
| `/objmaterial [id] [slot] [model] [txd] [texture] [colour]`, `/objtext [id] [slot] [text]`, `/objslot [id] [slot]` | SetObjectMaterial(Text), GetObjectMaterial(Text), IsObjectMaterialSlotUsed |
| `/objnocamcol [id]` | SetObjectNoCameraCollision |
| `/objdefaultcamcol [1/0]` | SetObjectsDefaultCameraCollision (server-wide, announced) |
| `/objattach [id] [vehicle/object/player] [target] [x y z] [rx ry rz] [sync]`, `/objattachinfo [id]` | AttachObjectTo*, GetObjectAttachedData/Offset, GetObjectSyncRotation |
| `/objedit [id]`, `/objselect`, `/objendedit` | BeginObjectEditing, BeginObjectSelecting, EndObjectEditing |
| `/pobjcreate` ... `/pobjedit` | The same for player objects (CreatePlayerObject ...) |
| `/pobjsurfing` | GetPlayerSurfingPlayerObjectID, GetPlayerCameraTargetPlayerObj |
| `/attobj [slot] [model] [bone] ...`, `/attobjremove [slot]`, `/attobjinfo [slot]`, `/attobjedit [slot]` | SetPlayerAttachedObject, RemovePlayerAttachedObject, IsPlayerAttachedObjectSlotUsed, GetPlayerAttachedObject, EditAttachedObject |
| `/custommodel [id]` | IsValidCustomModel, GetCustomModelPath |
| `/addcharmodel ...`, `/addsimplemodel ... [on] [off]` | AddCharModel, AddSimpleModel(Timed): server-wide, announced, at most 5, file names without folders |
| `/findmodelcrc [crc]`, `/findtexturecrc [crc]` | Find(Model/Texture)FileNameFromCRC |
| `/redirectdownload [url]` | RedirectDownload |
| `/objcleanup` | Removes everything you made here |

`/objedit`, `/pobjedit` and `/attobjedit` apply the final position in `OnPlayerEditObject` / `OnPlayerEditAttachedObject`; `/objselect` starts editing when you click one of your own objects.

## API

`ObjPg_CreateObject`, `ObjPg_DestroyObject`, `ObjPg_OwnsObject`, `ObjPg_GetObject`, `ObjPg_CountObjects`, `ObjPg_GetObjectOwner`; the same with `PlayerObject` for player objects; `ObjPg_SetAttached`, `ObjPg_RemoveAttached`, `ObjPg_OwnsAttached`; `ObjPg_SetDefaultCameraCol` / `ObjPg_GetDefaultCameraCol`; `ObjPg_ReleaseAll`, `ObjPg_ResetPlayer`.

## open.mp 1.6.7 vs the docs

- Not registered by the server, although `omp_object.inc` declares them (a script calling them doesn't load): `SetObjectMoveSpeed`, `SetPlayerObjectMoveSpeed`, `SetPlayerObjectNoCameraCollision`, `GetPlayerCameraTargetPlayerObject`. The old names `SetPlayerObjectNoCameraCol` and `GetPlayerCameraTargetPlayerObj` work but are deprecated, so `api.inc` declares local names for them.
- `SetObjectPos` / `SetObjectRot` return false for an invalid object (docs: always true).
- `AttachObjectToPlayer` returns true and attaches (docs: always false).
- `BeginObjectEditing` returns false for an object that doesn't exist (docs: true).
- `IsObjectMaterialSlotUsed` / `IsPlayerObjectMaterialSlotUsed` return 1 for a text slot too (docs: 2). The material getters read either kind.
- `SetObjectMaterial` returns true for material index 16 or -1 and sets nothing.
- `SetPlayerAttachedObject` returns true for slot 10 or -1 and attaches nothing; `RemovePlayerAttachedObject` returns true for an empty slot; `GetPlayerAttachedObject` returns false for a player open.mp doesn't have (docs: always true) and keeps an emptied slot's old data.
- `MoveObject` with speed 0 returns -2147483648 and with a negative speed a negative time; both leave the object "moving" until `StopObject`.
- Global and player objects share one ID pool: player objects never get a global object's ID, and a full pool stops both.
