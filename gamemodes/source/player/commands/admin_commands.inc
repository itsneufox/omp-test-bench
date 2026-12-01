/*
    !        neufox's Base Script: Admin Commands
    *        Created by itsneufox

    ?        Description:
             Commands for admins: only the ones that could ruin the server
             for everyone else. Everything else is open (player_commands.inc).
             The flags: line sets the level, checked in gate.inc.
*/
// ==============================================================================================================================================================
// Help
// ==============================================================================================================================================================
flags:acmds(ADMIN_LEVEL_ADMIN)
CMD:acmds(playerid, params[])
{
    ShowAsyncDialog(playerid, DIALOG_STYLE_MSGBOX, "Admin commands",
        EMBED_YELLOW "Moderation\n" EMBED_WHITE "\
        /kick [player] [reason]  /ban [player] [reason]\n\
        /announce [text]  /setadmin [player] [0-1]\n\
        /lockserver [reason]  /unlockserver\n\n" EMBED_YELLOW "Server-wide NPC commands\n" EMBED_WHITE "\
        /npcloadrecord  /npcunloadrecord  /npcunloadallrecords\n\
        /npcopennode  /npcclosenode  /npcsetnodepoint  /claimnpc (any NPC)",
        "Close"
    );
    return 1;
}

// ==============================================================================================================================================================
// Moderation
// ==============================================================================================================================================================
flags:kick(ADMIN_LEVEL_ADMIN)
CMD:kick(playerid, params[])
{
    new targetid, reason[64];
    if (sscanf(params, "us[64]", targetid, reason))
    {
        return SendUsageMessage(playerid, "/kick [player] [reason]");
    }

    if (!IsPlayerConnected(targetid) || targetid == playerid)
    {
        return SendErrorMessage(playerid, "Invalid player.");
    }

    if (Player_IsAdmin(targetid, Player_GetAdminLevel(playerid)) && !IsPlayerAdmin(playerid))
    {
        return SendErrorMessage(playerid, "You can't kick someone with the same or a higher admin level.");
    }

    SendClientMessageToAll(COLOUR_RED, "%s was kicked by %s. Reason: %s", ReturnPlayerName(targetid), ReturnPlayerName(playerid), reason);
    KickWithDelay(targetid);
    return 1;
}

flags:announce(ADMIN_LEVEL_ADMIN)
CMD:announce(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsageMessage(playerid, "/announce [text]");
    }

    GameTextForAll("~y~%s", 5000, 3, params);
    return 1;
}

flags:ban(ADMIN_LEVEL_ADMIN)
CMD:ban(playerid, params[])
{
    new targetid, reason[64];
    if (sscanf(params, "us[64]", targetid, reason))
    {
        return SendUsageMessage(playerid, "/ban [player] [reason]");
    }

    if (!IsPlayerConnected(targetid) || targetid == playerid)
    {
        return SendErrorMessage(playerid, "Invalid player.");
    }

    if (Player_IsAdmin(targetid, Player_GetAdminLevel(playerid)) && !IsPlayerAdmin(playerid))
    {
        return SendErrorMessage(playerid, "You can't ban someone with the same or a higher admin level.");
    }

    SendClientMessageToAll(COLOUR_RED, "%s was banned by %s. Reason: %s", ReturnPlayerName(targetid), ReturnPlayerName(playerid), reason);
    BanWithDelay(targetid, reason);
    return 1;
}

flags:setadmin(ADMIN_LEVEL_ADMIN)
CMD:setadmin(playerid, params[])
{
    new targetid, level;
    if (sscanf(params, "ui", targetid, level))
    {
        return SendUsageMessage(playerid, "/setadmin [player] [0-1]");
    }

    if (!Player_IsLoggedIn(targetid))
    {
        return SendErrorMessage(playerid, "Invalid player.");
    }

    if (!(ADMIN_LEVEL_NONE <= level <= ADMIN_LEVEL_ADMIN))
    {
        return SendErrorMessage(playerid, "Admin level is %d (player) or %d (admin).", ADMIN_LEVEL_NONE, ADMIN_LEVEL_ADMIN);
    }

    Player_SetAdminLevel(targetid, level);

    // Save it straight away instead of waiting for them to log out.
    new query[96];
    mysql_format(Database_GetHandle(), query, sizeof(query), "UPDATE `accounts` SET `admin` = %d WHERE `id` = %d", level, Player_GetAccountID(targetid));
    Database_Execute(query);

    SendAdminMessage(playerid, "You set %s's admin level to %d.", ReturnPlayerName(targetid), level);
    if (targetid != playerid)
    {
        SendAdminMessage(targetid, "%s set your admin level to %d.", ReturnPlayerName(playerid), level);
    }
    return 1;
}

flags:lockserver(ADMIN_LEVEL_ADMIN)
CMD:lockserver(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsageMessage(playerid, "/lockserver [reason]");
    }

    if (Server_IsLocked())
    {
        return SendErrorMessage(playerid, "The server is already locked. Use /unlockserver.");
    }

    // Keep the players who are online, only stop new ones from joining.
    Server_Lock(params, false);
    SendClientMessageToAll(COLOUR_RED, "The server has been locked by %s: %s", ReturnPlayerName(playerid), params);
    return 1;
}

flags:unlockserver(ADMIN_LEVEL_ADMIN)
CMD:unlockserver(playerid, params[])
{
    if (!Server_IsLocked())
    {
        return SendErrorMessage(playerid, "The server isn't locked.");
    }

    if (!Server_Unlock())
    {
        return SendErrorMessage(playerid, "The server cannot be unlocked until startup and the database are ready.");
    }
    SendClientMessageToAll(COLOUR_GREEN, "The server has been unlocked by %s.", ReturnPlayerName(playerid));
    return 1;
}
