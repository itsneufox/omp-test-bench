# Menus Playground

Every open.mp menu native, as commands (`/menuhelp`) and tests checked against the docs.

## Rules

- Menus are global (127 for the whole server), so a player owns at most `MENU_MAX_PER_PLAYER` (3) and the playground at most `MENU_MAX_TOTAL` (32).
- `/menucreate` makes a menu at 200, 150 and selects it; the other commands change the selected one. Titles and items are limited to 31 characters (docs) and never used as a format.
- Destroyed on `/menucleanup`, `/cleanup` and when the owner leaves.

## Commands (all level 0)

| Command | Natives |
|---------|---------|
| `/menuhelp` | |
| `/menucreate [1-2] [title]` | `CreateMenu` |
| `/menuadd [column] [text]` | `AddMenuItem`, `GetMenuColumns` |
| `/menuheader [column] [text]` | `SetMenuColumnHeader` |
| `/menushow`, `/menuhide` | `ShowMenuForPlayer`, `HideMenuForPlayer` |
| `/menudisable`, `/menudisablerow [row]` | `DisableMenu`, `DisableMenuRow` |
| `/menuinfo` | `IsValidMenu`, `IsMenuDisabled`, `IsMenuRowDisabled`, `GetMenuColumns`, `GetMenuItems`, `GetMenuPos`, `GetMenuColumnWidth`, `GetMenuColumnHeader`, `GetMenuItem`, `GetPlayerMenu` |
| `/menulist`, `/menuselect [id]` | |
| `/menudestroy`, `/menucleanup` | `DestroyMenu` |

Picking a row (`OnPlayerSelectedMenuRow`) or closing your menu (`OnPlayerExitedMenu`) tells you in chat.

## API (`api.inc`)

- `Menu_Create(playerid, columns, title[])`, `Menu_Destroy(playerid, menuid)`, `Menu_ReleaseAll(playerid)`.
- `Menu_GetOwner(menuid)`, `Menu_IsOwned`, `Menu_GetCount`, `Menu_GetTotal`, `Menu_GetSelected`, `Menu_Select`, `Menu_RequireSelected`.

## Docs vs open.mp 1.6.7.3235 (checked by tests.inc)

- `CreateMenu`: the pool holds **127** menus (IDs 1-127; menu 0 is never handed out); docs say 128. 0 columns is accepted, 3 gives -1.
- `GetPlayerMenu` returns **255** with no menu (as its docs say), but `INVALID_MENU` in the include is -1. After `DestroyMenu` on a shown menu it still returns that menu's ID.
- `AddMenuItem`: a 13th row is refused with -1 (docs: it goes next to the header). Column 2 returns 0, column -1 returns -1, a bad menu returns 0. On a one-column menu, column 1 still takes rows. Items longer than 31 characters are kept whole.
- `DisableMenuRow` docs: always 1. It returns 0 for a bad menu (1 for any row of a real menu).
- `IsMenuRowDisabled` is true for rows outside 0-11.
- `GetMenuPos`, `GetMenuColumnWidth`, `GetMenuColumnHeader`, `GetMenuItem` docs: always true. They return false for a bad menu (true for an empty row/header).
- `SetMenuColumnHeader` returns false for column 2 (docs: no specific values).
