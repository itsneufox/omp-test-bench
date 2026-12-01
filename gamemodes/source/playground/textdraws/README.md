# Textdraws Playground

Every open.mp textdraw native, as commands (`/tdhelp [1-2]`) and tests checked against the docs.

The server has no global textdraws (`config.json`: `"textdraw": {"global_limit": 0, "player_limit": 2304}`), so the commands only make **player textdraws**. The global `TextDraw*` natives are only called by `tests.inc`, on their failure path.

## Rules

- A player owns up to `TD_MAX_PER_PLAYER` (100) textdraws. `/tdcreate` makes one in the middle of the screen, shows it and selects it; the other commands change the selected one and show it again if it's on screen.
- Values are limited to what the docs allow (font 0-5, alignment 1-3, shadow/outline 0-10, ...); the natives themselves store anything.
- Text is never used as a format: `%` is shown as it is.
- Destroyed on `/tdcleanup`, `/cleanup` and when the player leaves. Textdraws made by other modules (NPC debug panel, shell game log) are never touched.

## Commands (all level 0)

| Command | Natives |
|---------|---------|
| `/tdhelp [page]` | |
| `/tdcreate [text]` | `CreatePlayerTextDraw`, `PlayerTextDrawShow` |
| `/tdlist`, `/tdselect [id]` | `PlayerTextDrawGetString`, `IsPlayerTextDrawVisible` |
| `/tdinfo` | every `PlayerTextDrawGet*` / `Is*` |
| `/tdshow`, `/tdhide` | `PlayerTextDrawShow`, `PlayerTextDrawHide` |
| `/tddestroy`, `/tdcleanup` | `PlayerTextDrawDestroy` |
| `/tdmouse [colour]`, `/tdmouseoff` | `SelectTextDraw`, `CancelSelectTextDraw` |
| `/tdtext`, `/tdpos`, `/tdlettersize`, `/tdtextsize`, `/tdalign`, `/tdfont` | `PlayerTextDrawSetString`, `SetPos`, `LetterSize`, `TextSize`, `Alignment`, `Font` |
| `/tdcolour`, `/tdbgcolour`, `/tdbox`, `/tdboxcolour`, `/tdshadow`, `/tdoutline` | `PlayerTextDrawColour`, `BackgroundColour`, `UseBox`, `BoxColour`, `SetShadow`, `SetOutline` |
| `/tdproportional`, `/tdselectable` | `PlayerTextDrawSetProportional`, `SetSelectable` |
| `/tdmodel`, `/tdrot`, `/tdvehcol` | `PlayerTextDrawSetPreviewModel`, `SetPreviewRot`, `SetPreviewVehicleColours` |

Clicking one of your selectable textdraws (`OnPlayerClickPlayerTextDraw`) and ESC (`OnPlayerClickTextDraw` with `INVALID_TEXT_DRAW`) tell you in chat.

## API (`api.inc`)

- `Td_Create(playerid, x, y, text[])`, `Td_Destroy(playerid, textid)`, `Td_ReleaseAll(playerid)`.
- `Td_GetCount`, `Td_GetByIndex`, `Td_FindIndex`, `Td_IsOwned`, `Td_GetSelected`, `Td_Select`, `Td_RequireSelected` (tells the player if they have none).
- `Td_Refresh(playerid, textid)` (re-show if shown), `Td_IsMouseOn`, `Td_SetMouse`, `Td_GetFontName`.

## Docs vs open.mp 1.6.7.3235 (checked by tests.inc)

- `TextDrawCreate`: with `global_limit` 0 it returns `INVALID_TEXT_DRAW`, and every global native returns false/0 (getters leave their output arguments alone). Most of those docs pages say "no specific values".
- `CreatePlayerTextDraw` returns **0**, not `INVALID_PLAYER_TEXT_DRAW`, for a player who isn't in the pool (nothing is created); check `IsValidPlayerTextDraw`. A full pool gives `INVALID_PLAYER_TEXT_DRAW`.
- `MAX_PLAYER_TEXT_DRAWS` in the include is 256; this server's per-player pool is 2304 (IDs 0-2303).
- Textdraw text is cut at 799 characters (limits page: 1024).
- A new textdraw's alignment reads 0 until it's set; out-of-range alignments and fonts are stored as they are.
- `SelectTextDraw` / `CancelSelectTextDraw` return true for a real player and false otherwise (docs: no specific values).
- Defaults: colour `0xE1E1E1FF`, box colour `0x80808080`, background `0x000000FF`, shadow 2, outline 0, font 1, proportional, letter size 0.48 x 1.12, text size 1280 x 1280, preview zoom 1, preview vehicle colours -1/-1.
- The `...Color` / `...VehCol` spellings are deprecated (warning 234, an error with `-E`); the tests call the `...Colour` / `...VehicleColours` names, which are the same natives (see `tests/coverage_allow/textdraws.txt`).
