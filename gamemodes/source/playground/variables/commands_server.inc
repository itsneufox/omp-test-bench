/*
    !        neufox's OMP Test Bench: Variables Commands (server variables)
    *        Created by itsneufox

    ?        Description:
             SVars are shared by the whole server: you can read any of them,
             but only set and delete your own pg_ ones.
*/

// "int", "float" or "string" for a variable type.
stock Vars_GetTypeName(const VARTYPE:type, output[], const size = sizeof(output))
{
    switch (type)
    {
        case VARTYPE_INT: strcopy(output, "int", size);
        case VARTYPE_FLOAT: strcopy(output, "float", size);
        case VARTYPE_STRING: strcopy(output, "string", size);
        default: strcopy(output, "none", size);
    }
    return 1;
}

CMD:svarset(playerid, params[])
{
    new type[8], name[32], value[VARS_MAX_STRING], full_name[VARS_MAX_FULL_NAME];
    if (sscanf(params, "s[8]s[32]s[128]", type, name, value) || !Vars_MakeName(name, full_name))
    {
        return SendUsageMessage(playerid, "/svarset [int, float or string] [name: up to %d letters, digits, _] [value]", VARS_MAX_NAME);
    }
    new int_value, Float:float_value;
    new const bool:is_int = !strcmp(type, "int", true), bool:is_float = !strcmp(type, "float", true), bool:is_string = !strcmp(type, "string", true);
    if ((!is_int && !is_float && !is_string) || (is_int && sscanf(value, "i", int_value)) || (is_float && sscanf(value, "f", float_value)))
    {
        return SendUsageMessage(playerid, "/svarset [int, float or string] [name] [value of that type]");
    }
    if (!Vars_ClaimSVar(playerid, full_name))
    {
        new const owner = Vars_GetSVarOwner(full_name);
        if (owner != INVALID_PLAYER_ID && owner != playerid)
        {
            return SendErrorMessage(playerid, "%s belongs to %s.", full_name, ReturnPlayerName(owner));
        }
        return SendErrorMessage(playerid, "You have %d of %d server variables (or the server has %d). /svardelete one.", Vars_CountSVars(playerid), VARS_MAX_SVARS_PER_PLAYER, VARS_MAX_SVARS);
    }

    new bool:set;
    if (is_int)
    {
        set = SetSVarInt(full_name, int_value);
    }
    else if (is_float)
    {
        set = SetSVarFloat(full_name, float_value);
    }
    else
    {
        // The value goes in as an argument: it's a format string otherwise.
        set = SetSVarString(full_name, "%s", value);
    }
    if (!set)
    {
        Vars_DeleteSVar(playerid, full_name);
        return SendErrorMessage(playerid, "Setting %s failed.", full_name);
    }
    SendClientMessageToAll(COLOUR_GREY, "%s set server variable %s (%s) to %s", ReturnPlayerName(playerid), full_name, type, value);
    return 1;
}

CMD:svarget(playerid, params[])
{
    new name[48];
    if (sscanf(params, "s[48]", name))
    {
        return SendUsageMessage(playerid, "/svarget [full name, like " VARS_PREFIX "score]");
    }
    new const VARTYPE:type = GetSVarType(name);
    switch (type)
    {
        case VARTYPE_INT: SendInfoMessage(playerid, "SVar %s (int) = %d", name, GetSVarInt(name));
        case VARTYPE_FLOAT: SendInfoMessage(playerid, "SVar %s (float) = %f", name, GetSVarFloat(name));
        case VARTYPE_STRING:
        {
            new value[VARS_MAX_STRING];
            new const length = GetSVarString(name, value);
            SendInfoMessage(playerid, "SVar %s (string, %d characters) = \"%s\"", name, length, value);
        }
        default: SendErrorMessage(playerid, "There's no server variable called %s (GetSVarType: %d).", name, _:type);
    }
    return 1;
}

CMD:svardelete(playerid, params[])
{
    new name[32], full_name[VARS_MAX_FULL_NAME];
    if (sscanf(params, "s[32]", name) || !Vars_MakeName(name, full_name))
    {
        return SendUsageMessage(playerid, "/svardelete [name, without " VARS_PREFIX "]");
    }
    if (!Vars_DeleteSVar(playerid, full_name))
    {
        return SendErrorMessage(playerid, "You have no server variable called %s.", full_name);
    }
    SendClientMessageToAll(COLOUR_GREY, "%s deleted server variable %s", ReturnPlayerName(playerid), full_name);
    return 1;
}

CMD:svarlist(playerid, params[])
{
    new const upper = GetSVarsUpperIndex();
    if (upper <= 0)
    {
        return SendInfoMessage(playerid, "The server has no server variables (GetSVarsUpperIndex: %d).", upper);
    }
    new list[1024] = "Index\tName\tType\n", name[48], type_name[8];
    for (new i; i < upper; i++)
    {
        name[0] = EOS;
        GetSVarNameAtIndex(i, name);
        Vars_GetTypeName(GetSVarType(name), type_name);
        format(list, sizeof(list), "%s%d\t%s\t%s\n", list, i, name, type_name);
    }
    ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST_HEADERS, "Server variables", list, "Close");
    return 1;
}
