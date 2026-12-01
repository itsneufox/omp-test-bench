# Accounts Module

Registration, login, password changes and saving.

## File Layout

- `api.inc`: sessions, bcrypt helpers, `OnPlayerLogin`, `/changepassword` flow, `Account_LoadData`, `Account_Save`.
- `player_login.inc`: password dialog, attempts, `Account_FinishLogin`.
- `player_register.inc`: choose a password, create the account, make the first account admin.
- `main.inc`: `accounts` table, connect, disconnect and welcome hooks, autosave, saving on shutdown, the chat block, `Account_OnPlayerJoin`.

## Runtime Flow

1. **Connect**: `Account_OnPlayerJoin` runs in its own "thread" (`pawn_call_public`) and looks the name up.
2. **Existing name**: up to `MAX_LOGIN_ATTEMPTS` password dialogs, each checked with bcrypt.
3. **New name**: the player chooses a password, it's hashed with bcrypt and the row is inserted. Account ID 1 becomes `ADMIN_LEVEL_ADMIN`.
4. **Both**: `Account_FinishLogin` loads the row into player data and calls `OnPlayerLogin(playerid, is_new_account)`.
5. **Saving**: `Account_Save` writes everything back when the player leaves, every 5 minutes (`ACCOUNT_AUTOSAVE_MS`), and when the server stops.

Players who haven't logged in can't chat (the real `public OnPlayerText` in `main.inc`) or use commands (the command gate).

After every wait, the flow checks `Account_IsSessionValid(playerid, session)`, so a player who left (or a new player who got the same ID) is never treated as the one who was logging in.

Only one password change can run per connection. Help and password commands
cannot replace its dialog while it is active. A success message is sent only
after MySQL confirms that the password update affected the account.

## Public API

- `hook OnPlayerLogin(playerid, bool:is_new_account)`: runs when a player has logged in or registered.
- `Account_HashPassword(playerid, password[], hash[])` / `Account_CheckPassword(playerid, password[], hash[])`: bcrypt, waiting.
- `Account_Save(playerid)`.
- `Account_StartSession`, `Account_EndSession`, `Account_IsSessionValid`.
