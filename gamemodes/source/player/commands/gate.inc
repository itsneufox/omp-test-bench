/*
    !        neufox's Base Script: Command Gate
    *        Created by itsneufox

    ?        Description:
             Every command passes through here before and after it runs.

             Before: the player must be logged in, and must have the admin
             level a command asks for. A command asks for a level with flags:

                 flags:kick(ADMIN_LEVEL_ADMIN)
                 CMD:kick(playerid, params[]) { ... }

             (No semicolon after the flags: line, or it won't compile.)

             After: if the command doesn't exist, say so.

             These are real publics (not hooks) because Pawn.CMD reads what
             they return: 0 blocks the command, 1 lets it run.
*/
// ==============================================================================================================================================================
//
//
// ==============================================================================================================================================================
public OnPlayerCommandReceived(playerid, cmd[], params[], flags)
{
    if (!Player_IsLoggedIn(playerid))
    {
        SendErrorMessage(playerid, "You need to log in first.");
        return 0;
    }

    if (flags > ADMIN_LEVEL_NONE && !Player_IsAdmin(playerid, flags))
    {
        // Pretend it doesn't exist, so players can't go hunting for admin commands.
        SendErrorMessage(playerid, "Unknown command. Type /help for a list.");
        return 0;
    }

    return 1;
}

public OnPlayerCommandPerformed(playerid, cmd[], params[], result, flags)
{
    // -1 means there is no command with that name.
    if (result == -1)
    {
        SendErrorMessage(playerid, "Unknown command. Type /help for a list.");
        return 0;
    }
    return 1;
}

// Filterscripts can't call Player_IsLoggedIn directly; they ask with
// CallRemoteFunction("Gate_IsPlayerLoggedIn", "i", playerid) (filterscripts/tdstudio.pwn).
forward Gate_IsPlayerLoggedIn(playerid);
public Gate_IsPlayerLoggedIn(playerid)
{
    return Player_IsLoggedIn(playerid) ? 1 : 0;
}
