# Misc Module

Things every module needs.

## File Layout

- `constants.inc`: server name, colours, password rules, starting money and skin, admin levels.
- `api.inc`: chat message helpers, `ReturnPlayerName`, `KickWithDelay`, `BanWithDelay`.
- `main.inc`: general server settings on startup, and the `OnDialogResponse` stub that tdialogs needs.

## Public API

- `SendInfoMessage`, `SendSuccessMessage`, `SendErrorMessage`, `SendUsageMessage`, `SendAdminMessage` `(playerid, "text %d", ...)`: coloured chat messages with formatting. The text must start with a "string in quotes".
- `ReturnPlayerName(playerid)`: the player's name, usable directly inside other calls.
- `KickWithDelay(playerid, delay_ms = 250)` / `BanWithDelay(playerid, reason[], delay_ms = 250)`: kick or ban after a short delay, so the player can see the message you sent first.
