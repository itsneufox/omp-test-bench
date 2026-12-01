/*
    !        neufox's OMP Test Bench: Variables Commands (player variables)
    *        Created by itsneufox

    ?        Description:
             PVars on yourself. You can read any of yours, but only set and
             delete pg_ ones (other scripts may keep their own PVars on you).
*/

CMD:pvarset(playerid, params[])
{
    new type[8], name[32], value[VARS_MAX_STRING], full_name[VARS_MAX_FULL_NAME];
    if (sscanf(params, "s[8]s[32]s[128]", type, name, value) || !Vars_MakeName(name, full_name))
    {
        return SendUsageMessage(playerid, "/pvarset [int, float or string] [name: up to %d letters, digits, _] [value]", VARS_MAX_NAME);
    }
    new int_value, Float:float_value;
    new const bool:is_int = !strcmp(type, "int", true), bool:is_float = !strcmp(type, "float", true), bool:is_string = !strcmp(type, "string", true);
    if ((!is_int && !is_float && !is_string) || (is_int && sscanf(value, "i", int_value)) || (is_float && sscanf(value, "f", float_value)))
    {
        return SendUsageMessage(playerid, "/pvarset [int, float or string] [name] [value of that type]");
    }
    if (!Vars_CanSetPVar(playerid, full_name))
    {
        return SendErrorMessage(playerid, "You have %d of %d playground player variables. /pvardelete one.", Vars_CountPVars(playerid), VARS_MAX_PVARS);
    }

    new bool:set;
    if (is_int)
    {
        set = SetPVarInt(playerid, full_name, int_value);
    }
    else if (is_float)
    {
        set = SetPVarFloat(playerid, full_name, float_value);
    }
    else
    {
        set = SetPVarString(playerid, full_name, "%s", value);
    }
    if (!set)
    {
        return SendErrorMessage(playerid, "Setting %s failed.", full_name);
    }
    SendSuccessMessage(playerid, "Your player variable %s (%s) is now %s.", full_name, type, value);
    return 1;
}

CMD:pvarget(playerid, params[])
{
    new name[48];
    if (sscanf(params, "s[48]", name))
    {
        return SendUsageMessage(playerid, "/pvarget [full name, like " VARS_PREFIX "score]");
    }
    new const VARTYPE:type = GetPVarType(playerid, name);
    switch (type)
    {
        case VARTYPE_INT: SendInfoMessage(playerid, "PVar %s (int) = %d", name, GetPVarInt(playerid, name));
        case VARTYPE_FLOAT: SendInfoMessage(playerid, "PVar %s (float) = %f", name, GetPVarFloat(playerid, name));
        case VARTYPE_STRING:
        {
            new value[VARS_MAX_STRING];
            new const length = GetPVarString(playerid, name, value);
            SendInfoMessage(playerid, "PVar %s (string, %d characters) = \"%s\"", name, length, value);
        }
        default: SendErrorMessage(playerid, "You have no player variable called %s (GetPVarType: %d).", name, _:type);
    }
    return 1;
}

CMD:pvardelete(playerid, params[])
{
    new name[32], full_name[VARS_MAX_FULL_NAME];
    if (sscanf(params, "s[32]", name) || !Vars_MakeName(name, full_name))
    {
        return SendUsageMessage(playerid, "/pvardelete [name, without " VARS_PREFIX "]");
    }
    if (!DeletePVar(playerid, full_name))
    {
        return SendErrorMessage(playerid, "You have no player variable called %s.", full_name);
    }
    SendSuccessMessage(playerid, "Player variable %s deleted.", full_name);
    return 1;
}

CMD:pvarlist(playerid, params[])
{
    new const upper = GetPVarsUpperIndex(playerid);
    if (upper <= 0)
    {
        return SendInfoMessage(playerid, "You have no player variables (GetPVarsUpperIndex: %d).", upper);
    }
    new list[1024] = "Index\tName\tType\n", name[48], type_name[8];
    for (new i; i < upper; i++)
    {
        name[0] = EOS;
        GetPVarNameAtIndex(playerid, i, name);
        Vars_GetTypeName(GetPVarType(playerid, name), type_name);
        format(list, sizeof(list), "%s%d\t%s\t%s\n", list, i, name, type_name);
    }
    ShowAsyncDialog(playerid, DIALOG_STYLE_TABLIST_HEADERS, "Your player variables", list, "Close");
    return 1;
}

CMD:varcleanup(playerid, params[])
{
    SendSuccessMessage(playerid, "Deleted %d of your server and player variables.", Vars_ReleaseAll(playerid));
    return 1;
}
