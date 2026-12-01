# Commands Module

Every `/command`, using Pawn.CMD. Included last, so commands can use every module's API.

## File Layout

- `gate.inc`: `OnPlayerCommandReceived` (must be logged in, must have the admin level) and `OnPlayerCommandPerformed` (unknown command message).
- `player_commands.inc`: commands for everyone.
- `admin_commands.inc`: commands for staff.
- `main.inc`: includes the three files above.

## Writing a command

```pawn
CMD:give(playerid, params[])
{
    new targetid, amount;
    if (sscanf(params, "ui", targetid, amount))   // u = player name or ID, i = number
    {
        return SendUsageMessage(playerid, "/give [player] [amount]");
    }
    // ...
    return 1;
}
alias:give("pay")                                 // /pay does the same thing
```

For staff only, add `flags:give(ADMIN_LEVEL_ADMIN)` above it. The gate does the check.

Commands that wait (dialogs, MySQL) should hand off to a public with `pawn_call_public`. See `/changepassword`.
