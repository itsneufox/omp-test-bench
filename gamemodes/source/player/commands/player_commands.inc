/*
    !        neufox's Base Script: Player Commands
    *        Created by itsneufox

    ?        Description:
             Commands everyone can use.

             How a command works:
                 CMD:name(playerid, params[])
                 {
                     // params is everything typed after the command name.
                     // sscanf splits it into variables and returns 0 when it
                     // matched, so "if (sscanf(...))" means "wrong input".
                     return 1;
                 }
*/
// ==============================================================================================================================================================
// Help
// ==============================================================================================================================================================
CMD:help(playerid, params[])
{
    ShowAsyncDialog(playerid, DIALOG_STYLE_MSGBOX, "Help",
        EMBED_YELLOW "General\n" EMBED_WHITE "\
        /help /cmds  - this list\n\
        /stats  - your account stats\n\
        /pm [player] [message]  - private message\n\
        /time  - the in-game time\n\
        /kill  - respawn\n\
        /skin [id]  - change your skin (0-311)\n\
        /pos  - print your position (handy for adding spawn points)\n\
        /changepassword  - change your password\n\n" EMBED_YELLOW "Vehicles\n" EMBED_WHITE "\
        /v [model]  - spawn a vehicle (400-611)\n\
        /myvehicles  - list your vehicles\n\
        /dv  - remove all your vehicles\n\n" EMBED_YELLOW "Playground\n" EMBED_WHITE "\
        /pghelp  - every open.mp area you can test, one help command each\n\
        /npchelp  - make an NPC and test every NPC native on it\n\
        /worldhelp  - test vehicles, objects and actors, /cleanup\n\
        /table [0-7] (or /table0 ... /table7), /shell  - play the shell game (bets your money)\n\
        /left /centre /right  - pick a shell, /shellstop  - stop\n\
        /shellstatus  - your game, /togglelog  - show or hide the shell log\n\n" EMBED_YELLOW "Testing tools\n" EMBED_WHITE "\
        /goto [player]  /gethere [player]  /heal [player]\n\
        /givemoney [player] [amount]  /setmoney [player] [amount]\n\
        /settime [hour]  /runautotest",
        "Close"
    );

    if (Player_IsAdmin(playerid))
    {
        SendInfoMessage(playerid, "You're an admin: /acmds lists admin commands.");
    }
    return 1;
}
alias:help("cmds", "commands")

// Every playground area (gamemodes/source/playground) has its own help command.
CMD:pghelp(playerid, params[])
{
    ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST, "Playground",
        "/npchelp\tNPC natives\n\
        /worldhelp\ttracked vehicles, objects, actors, /cleanup\n\
        /playerhelp\tplayer natives (state, position, camera, weapons, ...)\n\
        /vehhelp\tvehicle natives\n\
        /actorhelp\tactor natives\n\
        /tdhelp\tglobal and player textdraw natives\n\
        /menuhelp\tmenu natives\n\
        /gzhelp\tgang zone natives\n\
        /objhelp\tglobal and player object natives\n\
        /pickuphelp\tpickup natives\n\
        /cphelp\tcheckpoint and race checkpoint natives\n\
        /labelhelp\t3D text label natives\n\
        /varhelp\tplayer and server variable natives\n\
        /dbhelp\tSQLite database natives\n\
        /nethelp\tnetwork, query and HTTP natives\n\
        /corehelp\tcore, float, string, time and server natives\n\
        /filehelp\tfile natives (scriptfiles/)",
        "Close"
    );
    return 1;
}

// ==============================================================================================================================================================
// Account
// ==============================================================================================================================================================
CMD:stats(playerid, params[])
{
    SendClientMessage(playerid, COLOUR_YELLOW, "-- %s --", ReturnPlayerName(playerid));
    SendClientMessage(playerid, COLOUR_WHITE, "Account ID: %d | Admin level: %d", Player_GetAccountID(playerid), Player_GetAdminLevel(playerid));
    SendClientMessage(playerid, COLOUR_WHITE, "Money: $%d | Score: %d", Player_GetMoney(playerid), Player_GetScore(playerid));
    SendClientMessage(playerid, COLOUR_WHITE, "Kills: %d | Deaths: %d", Player_GetKills(playerid), Player_GetDeaths(playerid));
    return 1;
}

CMD:changepassword(playerid, params[])
{
    // Like the login flow, this waits for the player, so it gets its own
    // "thread" with pawn_call_public (see accounts/api.inc).
    pawn_call_public("Account_ChangePassword", "d", playerid);
    return 1;
}
alias:changepassword("changepass")

// ==============================================================================================================================================================
// Chat
// ==============================================================================================================================================================
CMD:pm(playerid, params[])
{
    new targetid, message[128];
    if (sscanf(params, "us[128]", targetid, message))
    {
        return SendUsageMessage(playerid, "/pm [player] [message]");
    }

    if (!Player_IsLoggedIn(targetid))
    {
        return SendErrorMessage(playerid, "That player isn't online.");
    }

    if (targetid == playerid)
    {
        return SendErrorMessage(playerid, "You can't message yourself.");
    }

    SendClientMessage(targetid, COLOUR_YELLOW, "PM from %s (%d): %s", ReturnPlayerName(playerid), playerid, message);
    SendClientMessage(playerid, COLOUR_YELLOW, "PM to %s (%d): %s", ReturnPlayerName(targetid), targetid, message);
    return 1;
}

// ==============================================================================================================================================================
// Player
// ==============================================================================================================================================================
CMD:time(playerid, params[])
{
    SendInfoMessage(playerid, "It's %02d:%02d.", Clock_GetHour(), Clock_GetMinute());
    return 1;
}

CMD:kill(playerid, params[])
{
    SetPlayerHealth(playerid, 0.0);
    return 1;
}

CMD:skin(playerid, params[])
{
    new skinid;
    if (sscanf(params, "i", skinid))
    {
        return SendUsageMessage(playerid, "/skin [0-311]");
    }

    if (!(0 <= skinid <= 311) || skinid == 74)
    {
        return SendErrorMessage(playerid, "That isn't a valid skin.");
    }

    Player_SetSkin(playerid, skinid);
    SendSuccessMessage(playerid, "Skin changed to %d.", skinid);
    return 1;
}

CMD:pos(playerid, params[])
{
    new Float:x, Float:y, Float:z, Float:angle;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);

    SendInfoMessage(playerid, "%.4f, %.4f, %.4f, %.1f (interior %d)", x, y, z, angle, GetPlayerInterior(playerid));
    printf("[POS] %s: { %.4f, %.4f, %.4f, %.1f }", ReturnPlayerName(playerid), x, y, z, angle);
    return 1;
}

// ==============================================================================================================================================================
// Vehicles
// ==============================================================================================================================================================
CMD:v(playerid, params[])
{
    new modelid;
    if (sscanf(params, "i", modelid))
    {
        return SendUsageMessage(playerid, "/v [model id 400-611]");
    }

    if (!Vehicle_IsValidModel(modelid))
    {
        return SendErrorMessage(playerid, "Use models 400-611, except standalone train carriages (569/570).");
    }

    if (IsPlayerInAnyVehicle(playerid))
    {
        return SendErrorMessage(playerid, "Get out of your current vehicle first.");
    }

    new const vehicleid = Vehicle_SpawnForPlayer(playerid, modelid);
    if (vehicleid == INVALID_VEHICLE_ID)
    {
        return SendErrorMessage(playerid, "That vehicle couldn't be spawned.");
    }

    SendSuccessMessage(playerid, "Spawned vehicle %d (%d/%d).", modelid, Vehicle_GetCount(playerid), MAX_VEHICLES_PER_PLAYER);
    return 1;
}
alias:v("veh", "car")

CMD:myvehicles(playerid, params[])
{
    if (Vehicle_GetCount(playerid) == 0)
    {
        return SendInfoMessage(playerid, "You have no vehicles. Spawn one with /v [model].");
    }

    new list[144];
    Vehicle_FormatPlayerVehicles(playerid, list);
    SendInfoMessage(playerid, "Your vehicles: %s", list);
    return 1;
}

CMD:dv(playerid, params[])
{
    if (Vehicle_GetCount(playerid) == 0)
    {
        return SendErrorMessage(playerid, "You have no vehicles.");
    }

    Vehicle_DestroyAllForPlayer(playerid);
    SendSuccessMessage(playerid, "Your vehicles were removed.");
    return 1;
}

// ==============================================================================================================================================================
// Testing tools (open to everyone: this is a test server)
// ==============================================================================================================================================================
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

    SendInfoMessage(playerid, "You teleported to %s.", ReturnPlayerName(targetid));
    return 1;
}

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

    SendInfoMessage(playerid, "You brought %s to you.", ReturnPlayerName(targetid));
    SendInfoMessage(targetid, "%s teleported you.", ReturnPlayerName(playerid));
    return 1;
}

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
    SendInfoMessage(playerid, "You healed %s.", ReturnPlayerName(targetid));
    return 1;
}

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
    SendInfoMessage(playerid, "You gave $%d to %s. They now have $%d.", amount, ReturnPlayerName(targetid), Player_GetMoney(targetid));
    return 1;
}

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
    SendInfoMessage(playerid, "You set %s's money to $%d.", ReturnPlayerName(targetid), amount);
    return 1;
}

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
