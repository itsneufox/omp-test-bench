/*
    !        neufox's Base Script: Admin Commands
    *        Created by itsneufox

    ?        Description:
             Commands for staff. The flags: line above each one sets the
             minimum admin level (checked in gate.inc).

             Levels: 1 moderator, 2 admin, 3 owner (misc/constants.inc).
*/
// ==============================================================================================================================================================
// Help
// ==============================================================================================================================================================
flags:acmds(ADMIN_LEVEL_MODERATOR)
CMD:acmds(playerid, params[])
{
    ShowAsyncDialog(playerid, DIALOG_STYLE_MSGBOX, "Admin commands",
        EMBED_YELLOW "Moderator (1)\n" EMBED_WHITE "\
        /goto [player]  /gethere [player]  /heal [player]\n\
        /kick [player] [reason]  /announce [text]\n\n" EMBED_YELLOW "Admin (2)\n" EMBED_WHITE "\
        /ban [player] [reason]  /givemoney [player] [amount]\n\
        /setmoney [player] [amount]  /settime [hour]\n\n" EMBED_YELLOW "Owner (3)\n" EMBED_WHITE "\
        /setadmin [player] [level]\n\
        /lockserver [reason]  /unlockserver",
        "Close"
    );
    return 1;
}

// ==============================================================================================================================================================
// Moderator
// ==============================================================================================================================================================
flags:goto(ADMIN_LEVEL_MODERATOR)
CMD:goto(playerid, params[])
{
    new targetid;
    if (sscanf(params, "u", targetid))
    {
        return SendUsageMessage(playerid, "/goto [player]");
    }

    if (!Player_IsLoggedIn(targetid) || targetid == playerid)
    {
        return SendErrorMessage(playerid, "Invalid player.");
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(targetid, x, y, z);
    SetPlayerInterior(playerid, GetPlayerInterior(targetid));
    SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetid));
    SetPlayerPos(playerid, x + 1.0, y, z);

    SendAdminMessage(playerid, "You teleported to %s.", ReturnPlayerName(targetid));
    return 1;
}

flags:gethere(ADMIN_LEVEL_MODERATOR)
CMD:gethere(playerid, params[])
{
    new targetid;
    if (sscanf(params, "u", targetid))
    {
        return SendUsageMessage(playerid, "/gethere [player]");
    }

    if (!Player_IsLoggedIn(targetid) || targetid == playerid)
    {
        return SendErrorMessage(playerid, "Invalid player.");
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    SetPlayerInterior(targetid, GetPlayerInterior(playerid));
    SetPlayerVirtualWorld(targetid, GetPlayerVirtualWorld(playerid));
    SetPlayerPos(targetid, x + 1.0, y, z);

    SendAdminMessage(playerid, "You brought %s to you.", ReturnPlayerName(targetid));
    SendAdminMessage(targetid, "%s teleported you.", ReturnPlayerName(playerid));
    return 1;
}

flags:heal(ADMIN_LEVEL_MODERATOR)
CMD:heal(playerid, params[])
{
    new targetid;
    if (sscanf(params, "u", targetid))
    {
        return SendUsageMessage(playerid, "/heal [player]");
    }

    if (!Player_IsLoggedIn(targetid))
    {
        return SendErrorMessage(playerid, "Invalid player.");
    }

    SetPlayerHealth(targetid, 100.0);
    SendAdminMessage(playerid, "You healed %s.", ReturnPlayerName(targetid));
    return 1;
}

flags:kick(ADMIN_LEVEL_MODERATOR)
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

flags:announce(ADMIN_LEVEL_MODERATOR)
CMD:announce(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsageMessage(playerid, "/announce [text]");
    }

    GameTextForAll("~y~%s", 5000, 3, params);
    return 1;
}

// ==============================================================================================================================================================
// Admin
// ==============================================================================================================================================================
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

flags:givemoney(ADMIN_LEVEL_ADMIN)
CMD:givemoney(playerid, params[])
{
    new targetid, amount;
    if (sscanf(params, "ui", targetid, amount))
    {
        return SendUsageMessage(playerid, "/givemoney [player] [amount]");
    }

    if (!Player_IsLoggedIn(targetid))
    {
        return SendErrorMessage(playerid, "Invalid player.");
    }

    if (!Player_GiveMoney(targetid, amount))
    {
        return SendErrorMessage(playerid, "That amount would exceed the money limit.");
    }
    SendAdminMessage(playerid, "You gave $%d to %s. They now have $%d.", amount, ReturnPlayerName(targetid), Player_GetMoney(targetid));
    return 1;
}

flags:setmoney(ADMIN_LEVEL_ADMIN)
CMD:setmoney(playerid, params[])
{
    new targetid, amount;
    if (sscanf(params, "ui", targetid, amount))
    {
        return SendUsageMessage(playerid, "/setmoney [player] [amount]");
    }

    if (!Player_IsLoggedIn(targetid))
    {
        return SendErrorMessage(playerid, "Invalid player.");
    }

    Player_SetMoney(targetid, amount);
    SendAdminMessage(playerid, "You set %s's money to $%d.", ReturnPlayerName(targetid), amount);
    return 1;
}

flags:settime(ADMIN_LEVEL_ADMIN)
CMD:settime(playerid, params[])
{
    new hour;
    if (sscanf(params, "i", hour) || !Clock_SetTime(hour))
    {
        return SendUsageMessage(playerid, "/settime [hour 0-23]");
    }

    SendClientMessageToAll(COLOUR_YELLOW, "%s set the time to %02d:00.", ReturnPlayerName(playerid), hour);
    return 1;
}

// ==============================================================================================================================================================
// Owner
// ==============================================================================================================================================================
flags:setadmin(ADMIN_LEVEL_OWNER)
CMD:setadmin(playerid, params[])
{
    new targetid, level;
    if (sscanf(params, "ui", targetid, level))
    {
        return SendUsageMessage(playerid, "/setadmin [player] [level 0-3]");
    }

    if (!Player_IsLoggedIn(targetid))
    {
        return SendErrorMessage(playerid, "Invalid player.");
    }

    if (!(ADMIN_LEVEL_NONE <= level <= ADMIN_LEVEL_OWNER))
    {
        return SendErrorMessage(playerid, "Admin levels go from %d to %d.", ADMIN_LEVEL_NONE, ADMIN_LEVEL_OWNER);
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

flags:lockserver(ADMIN_LEVEL_OWNER)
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

flags:unlockserver(ADMIN_LEVEL_OWNER)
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
