/*
    !        neufox's OMP Test Bench: Players Commands (classes, spawning, dialogs)
    *        Created by itsneufox

    ?        Description:
             Spawn info, spawning, class selection, the class list, and the
             plain (not tdialogs) dialog natives. /mydialog uses dialog ID
             PLAYERS_DIALOG_ID, outside tdialogs' IDs, so the gamemode's own
             dialogs keep working.
*/

CMD:myspawninfo(playerid, params[])
{
    if (!strcmp(params, "here", true))
    {
        new Float:x, Float:y, Float:z, Float:angle;
        GetPlayerPos(playerid, x, y, z);
        GetPlayerFacingAngle(playerid, angle);
        new const bool:result = SetSpawnInfo(playerid, GetPlayerTeam(playerid), GetPlayerSkin(playerid), x, y, z, angle);
        return SendSuccessMessage(playerid, "SetSpawnInfo (here, your team and skin) returned %d. /myspawn spawns you there.", _:result);
    }
    if (!isnull(params))
    {
        return SendUsageMessage(playerid, "/myspawninfo (show it) or /myspawninfo here (spawn here next time)");
    }
    new team, skin, Float:x, Float:y, Float:z, Float:angle, WEAPON:w1, a1, WEAPON:w2, a2, WEAPON:w3, a3;
    new const bool:result = GetSpawnInfo(playerid, team, skin, x, y, z, angle, w1, a1, w2, a2, w3, a3);
    SendInfoMessage(playerid, "GetSpawnInfo returned %d: team %d, skin %d, at %.1f, %.1f, %.1f (%.0f), weapons %d/%d %d/%d %d/%d.", _:result, team, skin, x, y, z, angle, _:w1, a1, _:w2, a2, _:w3, a3);
    return 1;
}

CMD:myspawn(playerid, params[])
{
    new const bool:result = SpawnPlayer(playerid);
    SendSuccessMessage(playerid, "SpawnPlayer returned %d.", _:result);
    return 1;
}

CMD:myclassselection(playerid, params[])
{
    new const bool:result = ForceClassSelection(playerid);
    SendSuccessMessage(playerid, "ForceClassSelection returned %d. You go back to class selection next time you die (/kill).", _:result);
    return 1;
}

CMD:myclass(playerid, params[])
{
    new classid;
    if (sscanf(params, "i", classid))
    {
        return SendUsageMessage(playerid, "/myclass [class ID] (GetAvailableClasses: %d)", GetAvailableClasses());
    }
    new team, skin, Float:x, Float:y, Float:z, Float:angle, WEAPON:w1, a1, WEAPON:w2, a2, WEAPON:w3, a3;
    if (!GetPlayerClass(classid, team, skin, x, y, z, angle, w1, a1, w2, a2, w3, a3))
    {
        return SendErrorMessage(playerid, "GetPlayerClass(%d) returned false: classes are 0 to %d.", classid, GetAvailableClasses() - 1);
    }
    SendInfoMessage(playerid, "Class %d: team %d, skin %d, at %.1f, %.1f, %.1f (%.0f), weapons %d/%d %d/%d %d/%d.", classid, team, skin, x, y, z, angle, _:w1, a1, _:w2, a2, _:w3, a3);
    return 1;
}

CMD:editclass(playerid, params[])
{
    if (!strcmp(params, "reset", true))
    {
        if (!Players_AreClassesEdited())
        {
            return SendInfoMessage(playerid, "No class was edited.");
        }
        Players_RestoreClasses();
        SendClientMessageToAll(COLOUR_WHITE, EMBED_BLUE "[INFO] " EMBED_WHITE "Player %d put every class back (/editclass reset).", playerid);
        return 1;
    }
    new classid, skin;
    if (sscanf(params, "ii", classid, skin) || !(0 <= skin <= 311))
    {
        return SendUsageMessage(playerid, "/editclass [class ID] [skin 0-311] or /editclass reset (changes the class for everyone)");
    }
    if (!Players_EditClassSkin(classid, skin))
    {
        return SendErrorMessage(playerid, "There's no class %d (classes are 0 to %d).", classid, GetAvailableClasses() - 1);
    }
    SendClientMessageToAll(COLOUR_WHITE, EMBED_BLUE "[INFO] " EMBED_WHITE "Player %d changed class %d's skin to %d (EditPlayerClass). /editclass reset undoes it.", playerid, classid, skin);
    return 1;
}

CMD:mydialog(playerid, params[])
{
    new style;
    if (sscanf(params, "i", style) || !(0 <= style <= 5))
    {
        return SendUsageMessage(playerid, "/mydialog [style 0 msgbox, 1 input, 2 list, 3 password, 4 tablist, 5 tablist with headers]");
    }
    static const bodies[][] =
    {
        "A message box (DIALOG_STYLE_MSGBOX).",
        "Type something:",
        "First item\nSecond item\nThird item",
        "Type a password (it isn't saved):",
        "First\tcolumn 2\nSecond\tcolumn 2",
        "Header 1\tHeader 2\nFirst\tcolumn 2\nSecond\tcolumn 2"
    };
    new const bool:result = ShowPlayerDialog(playerid, PLAYERS_DIALOG_ID, DIALOG_STYLE:style, "Players playground dialog", bodies[style], "OK", "Cancel");
    SendSuccessMessage(playerid, "ShowPlayerDialog(%d, style %d) returned %d. /mydialoginfo reads it, /myhidedialog hides it.", PLAYERS_DIALOG_ID, style, _:result);
    return 1;
}

CMD:mydialoginfo(playerid, params[])
{
    new DIALOG_STYLE:style, title[64], body[256], button1[32], button2[32];
    new const bool:result = GetPlayerDialogData(playerid, style, title, sizeof(title), body, sizeof(body), button1, sizeof(button1), button2, sizeof(button2));
    SendInfoMessage(playerid, "GetPlayerDialogID: %d. GetPlayerDialogData returned %d: style %d, \"%s\", buttons \"%s\" / \"%s\".", GetPlayerDialogID(playerid), _:result, _:style, title, button1, button2);
    return 1;
}

CMD:myhidedialog(playerid, params[])
{
    new const bool:result = HidePlayerDialog(playerid);
    SendSuccessMessage(playerid, "HidePlayerDialog returned %d.", _:result);
    return 1;
}

CMD:playerreset(playerid, params[])
{
    Players_ResetPlayer(playerid);
    SendSuccessMessage(playerid, "Map icons, recording, name, spectating, world bounds, camera, controls, widescreen, drunk level, gravity, audio and the dialog are back to normal.");
    return 1;
}
