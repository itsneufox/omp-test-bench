/*
    !        neufox's OMP Test Bench: Core Commands (core and float)
    *        Created by itsneufox

    ?        Description:
             core.inc (heap, variable arguments, characters, random, min/max,
             properties, public variables) and float.inc / the open.mp maths
             natives. Nothing here changes the server.
*/

// Splits up to `max_values` whole numbers from `text`. Returns how many, or
// -1 if a word isn't a number or there are too many.
static stock Core_ParseInts(const text[], values[], const max_values = sizeof(values))
{
    new count, word[16], length, i;
    for (;;)
    {
        while (text[i] == ' ') i++;
        if (!text[i]) break;
        length = 0;
        while (text[i] && text[i] != ' ')
        {
            if (length < sizeof(word) - 1) word[length++] = text[i];
            i++;
        }
        word[length] = EOS;
        if (count >= max_values || sscanf(word, "i", values[count])) return -1;
        count++;
    }
    return count;
}

// Variable arguments are passed by reference, so setarg changes them here.
static stock Core_VarArgs(const playerid, ...)
{
    new const count = numargs() - 1;
    new before[64], after[64];
    for (new i = 1; i <= count; i++)
    {
        format(before, sizeof(before), "%s%d ", before, getarg(i));
        setarg(i, 0, getarg(i) * 2);
        format(after, sizeof(after), "%s%d ", after, getarg(i));
    }
    SendInfoMessage(playerid, "numargs() = %d (playerid + %d values)", numargs(), count);
    if (count)
    {
        SendInfoMessage(playerid, "getarg: %s| after setarg(x * 2): %s", before, after);
    }
    return count;
}

// False for infinity and NaN (the exponent bits are all set).
stock bool:Core_IsFinite(const Float:value)
{
    return (_:value & 0x7F800000) != 0x7F800000;
}

// Format prints infinity as 0.000000, so say it.
stock Core_FormatFloat(const Float:value, output[], const size = sizeof(output))
{
    if (_:value == 0x7F800000) return strcopy(output, "inf", size);
    if (_:value == 0xFF800000) return strcopy(output, "-inf", size);
    return format(output, size, "%.6f", value);
}

// ==============================================================================================================================================================
// core.inc
// ==============================================================================================================================================================
CMD:heapspace(playerid, params[])
{
    SendInfoMessage(playerid, "heapspace() = %d bytes free for the heap and stack.", heapspace());
    return 1;
}

CMD:varargs(playerid, params[])
{
    new values[5];
    new const count = Core_ParseInts(params, values);
    if (count == -1)
    {
        return SendUsageMessage(playerid, "/varargs [up to 5 whole numbers]");
    }
    switch (count)
    {
        case 0: Core_VarArgs(playerid);
        case 1: Core_VarArgs(playerid, values[0]);
        case 2: Core_VarArgs(playerid, values[0], values[1]);
        case 3: Core_VarArgs(playerid, values[0], values[1], values[2]);
        case 4: Core_VarArgs(playerid, values[0], values[1], values[2], values[3]);
        default: Core_VarArgs(playerid, values[0], values[1], values[2], values[3], values[4]);
    }
    return 1;
}

CMD:charcase(playerid, params[])
{
    new mode[8], text[96];
    if (sscanf(params, "s[8]s[96]", mode, text))
    {
        return SendUsageMessage(playerid, "/charcase [upper or lower] [text]");
    }
    new const bool:upper = !strcmp(mode, "upper", true);
    if (!upper && strcmp(mode, "lower", true))
    {
        return SendUsageMessage(playerid, "/charcase [upper or lower] [text]");
    }
    for (new i; text[i]; i++)
    {
        text[i] = upper ? toupper(text[i]) : tolower(text[i]);
    }
    SendInfoMessage(playerid, "%s: %s", upper ? "toupper" : "tolower", text);
    return 1;
}

CMD:swapchars(playerid, params[])
{
    new value;
    if (sscanf(params, "i", value))
    {
        return SendUsageMessage(playerid, "/swapchars [value]");
    }
    new const swapped = swapchars(value);
    SendInfoMessage(playerid, "swapchars(0x%08x) = 0x%08x (%d)", value, swapped, swapped);
    return 1;
}

CMD:random(playerid, params[])
{
    new max_value;
    if (sscanf(params, "i", max_value))
    {
        return SendUsageMessage(playerid, "/random [max] (gives 0 to max - 1)");
    }
    if (max_value < 1)
    {
        // The docs: "Using a value smaller than 1 gives weird values."
        return SendErrorMessage(playerid, "max must be 1 or more.");
    }
    SendInfoMessage(playerid, "random(%d) = %d", max_value, random(max_value));
    return 1;
}

CMD:minmax(playerid, params[])
{
    new a, b;
    if (sscanf(params, "ii", a, b))
    {
        return SendUsageMessage(playerid, "/minmax [a] [b]");
    }
    SendInfoMessage(playerid, "min(%d, %d) = %d, max(%d, %d) = %d", a, b, min(a, b), a, b, max(a, b));
    return 1;
}

CMD:clamp(playerid, params[])
{
    new value, low, high;
    if (sscanf(params, "iii", value, low, high))
    {
        return SendUsageMessage(playerid, "/clamp [value] [min] [max]");
    }
    if (low > high)
    {
        // clamp() raises a runtime error when min is bigger than max.
        return SendErrorMessage(playerid, "min can't be bigger than max.");
    }
    SendInfoMessage(playerid, "clamp(%d, %d, %d) = %d", value, low, high, clamp(value, low, high));
    return 1;
}

CMD:property(playerid, params[])
{
    new action[8], name[CORE_MAX_NAME + 1], value;
    if (sscanf(params, "s[8]s[25]I(0)", action, name, value) || !Core_IsValidName(name))
    {
        return SendUsageMessage(playerid, "/property [set, get, delete or exists] [name] [value] (name: letters, digits, _)");
    }
    if (!strcmp(action, "set", true))
    {
        if (!Core_SetProperty(playerid, name, value))
        {
            return SendErrorMessage(playerid, "You can have %d properties. /property delete one first.", CORE_MAX_PROPERTIES);
        }
        SendSuccessMessage(playerid, "setproperty: %s = %d", name, value);
    }
    else if (!strcmp(action, "get", true))
    {
        SendInfoMessage(playerid, "getproperty: %s = %d (exists: %s)", name, Core_GetProperty(playerid, name), Core_PropertyExists(playerid, name) ? "yes" : "no");
    }
    else if (!strcmp(action, "delete", true))
    {
        SendInfoMessage(playerid, "deleteproperty returned %d.", Core_DeleteProperty(playerid, name));
    }
    else if (!strcmp(action, "exists", true))
    {
        SendInfoMessage(playerid, "existproperty: %s", Core_PropertyExists(playerid, name) ? "true" : "false");
    }
    else
    {
        return SendUsageMessage(playerid, "/property [set, get, delete or exists] [name] [value]");
    }
    return 1;
}

CMD:propertystr(playerid, params[])
{
    new action[8], id, text[96];
    if (sscanf(params, "s[8]iS()[96]", action, id, text) || !(0 <= id < 1000))
    {
        return SendUsageMessage(playerid, "/propertystr [set, get or delete] [id 0-999] [text]");
    }
    if (!strcmp(action, "set", true))
    {
        if (!Core_SetStringProperty(playerid, id, text))
        {
            return SendErrorMessage(playerid, "You can have %d properties. /propertystr delete one first.", CORE_MAX_PROPERTIES);
        }
        SendSuccessMessage(playerid, "setproperty: string property %d = \"%s\"", id, text);
    }
    else if (!strcmp(action, "get", true))
    {
        if (!Core_GetStringProperty(playerid, id, text))
        {
            return SendErrorMessage(playerid, "No string property %d.", id);
        }
        SendInfoMessage(playerid, "getproperty (packed, unpacked here): %d = \"%s\"", id, text);
    }
    else if (!strcmp(action, "delete", true))
    {
        SendInfoMessage(playerid, "deleteproperty: %s", Core_DeleteStringProperty(playerid, id) ? "deleted" : "there was none");
    }
    else
    {
        return SendUsageMessage(playerid, "/propertystr [set, get or delete] [id 0-999] [text]");
    }
    return 1;
}

CMD:pubvar(playerid, params[])
{
    new action[8], value;
    if (sscanf(params, "s[8]I(0)", action, value))
    {
        return SendUsageMessage(playerid, "/pubvar [get, set or count] [value] (the public variable Core_PublicValue)");
    }
    if (!strcmp(action, "get", true))
    {
        SendInfoMessage(playerid, "getpubvar(\"Core_PublicValue\") = %d (existpubvar: %s)", getpubvar("Core_PublicValue"), existpubvar("Core_PublicValue") ? "true" : "false");
    }
    else if (!strcmp(action, "set", true))
    {
        new const old = setpubvar("Core_PublicValue", value);
        SendSuccessMessage(playerid, "setpubvar: Core_PublicValue = %d (was %d)", Core_PublicValue, old);
    }
    else if (!strcmp(action, "count", true))
    {
        SendInfoMessage(playerid, "numpubvars() = %d public variables in this script.", numpubvars());
    }
    else
    {
        return SendUsageMessage(playerid, "/pubvar [get, set or count] [value]");
    }
    return 1;
}

CMD:funcidx(playerid, params[])
{
    new name[32];
    if (sscanf(params, "s[32]", name))
    {
        return SendUsageMessage(playerid, "/funcidx [public function name]");
    }
    new const index = funcidx(name);
    if (index == -1)
    {
        return SendInfoMessage(playerid, "funcidx(\"%s\") = -1 (no such public function)", name);
    }
    SendInfoMessage(playerid, "funcidx(\"%s\") = %d", name, index);
    return 1;
}

// ==============================================================================================================================================================
// float.inc and the open.mp maths natives
// ==============================================================================================================================================================
CMD:float(playerid, params[])
{
    new value;
    if (sscanf(params, "i", value))
    {
        return SendUsageMessage(playerid, "/float [whole number]");
    }
    SendInfoMessage(playerid, "float(%d) = %f", value, float(value));
    return 1;
}

CMD:floatstr(playerid, params[])
{
    new text[32];
    if (sscanf(params, "s[32]", text))
    {
        return SendUsageMessage(playerid, "/floatstr [text]");
    }
    SendInfoMessage(playerid, "floatstr(\"%s\") = %f, strfloat = %f", text, floatstr(text), strfloat(text));
    return 1;
}

CMD:floatmath(playerid, params[])
{
    new Float:a, op[4], Float:b, result[24];
    if (sscanf(params, "fs[4]f", a, op, b))
    {
        return SendUsageMessage(playerid, "/floatmath [a] [+ - * / ^ or cmp] [b]");
    }
    new const bool:compare = !strcmp(op, "cmp", true);
    if (!compare && (strlen(op) != 1 || strfind("+-*/^", op) == -1))
    {
        return SendUsageMessage(playerid, "/floatmath [a] [+ - * / ^ or cmp] [b]");
    }
    if (compare)
    {
        format(result, sizeof(result), "%d", floatcmp(a, b));
    }
    else switch (op[0])
    {
        case '+': Core_FormatFloat(floatadd(a, b), result);
        case '-': Core_FormatFloat(floatsub(a, b), result);
        case '*': Core_FormatFloat(floatmul(a, b), result);
        case '/': Core_FormatFloat(floatdiv(a, b), result);
        default:
        {
            // A negative base needs a whole exponent and 0 can't take a negative one.
            if (!Core_IsFinite(a) || !Core_IsFinite(b) || (a < 0.0 && floatfract(b) != 0.0) || (a == 0.0 && b < 0.0))
            {
                return SendErrorMessage(playerid, "That power has no real result.");
            }
            Core_FormatFloat(floatpower(a, b), result);
        }
    }
    SendInfoMessage(playerid, "%f %s %f = %s", a, op, b, result);
    return 1;
}

CMD:floatround(playerid, params[])
{
    new Float:value;
    if (sscanf(params, "f", value))
    {
        return SendUsageMessage(playerid, "/floatround [value]");
    }
    SendInfoMessage(playerid, "floatround(%f): round %d, floor %d, ceil %d, tozero %d", value, floatround(value), floatround(value, floatround_floor), floatround(value, floatround_ceil), floatround(value, floatround_tozero));
    SendInfoMessage(playerid, "floatfract = %f, floatabs = %f", floatfract(value), floatabs(value));
    return 1;
}

CMD:floatsqroot(playerid, params[])
{
    new Float:value;
    if (sscanf(params, "f", value))
    {
        return SendUsageMessage(playerid, "/floatsqroot [value]");
    }
    if (value < 0.0 || !Core_IsFinite(value))
    {
        // The docs: a negative value raises a "domain" error.
        return SendErrorMessage(playerid, "The value can't be negative (floatsqroot raises a domain error).");
    }
    SendInfoMessage(playerid, "floatsqroot(%f) = %f", value, floatsqroot(value));
    return 1;
}

CMD:floatlog(playerid, params[])
{
    new Float:value, Float:base;
    if (sscanf(params, "fF(10.0)", value, base))
    {
        return SendUsageMessage(playerid, "/floatlog [value] [base] (base 10 by default)");
    }
    if (!Core_IsFinite(value) || !Core_IsFinite(base) || value <= 0.0 || base <= 0.0 || base == 1.0)
    {
        return SendErrorMessage(playerid, "The value and base must be above 0 and the base can't be 1.");
    }
    SendInfoMessage(playerid, "floatlog(%f, %f) = %f", value, base, floatlog(value, base));
    return 1;
}

CMD:trig(playerid, params[])
{
    new func[4], Float:angle, mode_name[8] = "radian", anglemode:mode = radian;
    if (sscanf(params, "s[4]fS(radian)[8]", func, angle, mode_name))
    {
        return SendUsageMessage(playerid, "/trig [sin, cos or tan] [angle] [radian, degrees or grades]");
    }
    if (!strcmp(mode_name, "degrees", true)) mode = degrees;
    else if (!strcmp(mode_name, "grades", true)) mode = grades;
    else if (strcmp(mode_name, "radian", true)) return SendUsageMessage(playerid, "/trig [sin, cos or tan] [angle] [radian, degrees or grades]");

    new Float:result;
    if (!strcmp(func, "sin", true)) result = floatsin(angle, mode);
    else if (!strcmp(func, "cos", true)) result = floatcos(angle, mode);
    else if (!strcmp(func, "tan", true)) result = floattan(angle, mode);
    else return SendUsageMessage(playerid, "/trig [sin, cos or tan] [angle] [radian, degrees or grades]");

    SendInfoMessage(playerid, "float%s(%f, %s) = %f", func, angle, mode_name, result);
    return 1;
}

CMD:arc(playerid, params[])
{
    new func[5], Float:value;
    if (sscanf(params, "s[5]f", func, value))
    {
        return SendUsageMessage(playerid, "/arc [asin, acos or atan] [value] (gives degrees)");
    }
    new Float:result;
    if (!strcmp(func, "asin", true)) result = asin(value);
    else if (!strcmp(func, "acos", true)) result = acos(value);
    else if (!strcmp(func, "atan", true)) result = atan(value);
    else return SendUsageMessage(playerid, "/arc [asin, acos or atan] [value]");
    SendInfoMessage(playerid, "%s(%f) = %f degrees (NaN outside -1 to 1 for asin/acos)", func, value, result);
    return 1;
}

CMD:atan2(playerid, params[])
{
    new Float:y, Float:x;
    if (sscanf(params, "ff", y, x))
    {
        return SendUsageMessage(playerid, "/atan2 [y] [x]");
    }
    SendInfoMessage(playerid, "atan2(%f, %f) = %f degrees", y, x, atan2(y, x));
    return 1;
}

CMD:vectorsize(playerid, params[])
{
    new Float:x, Float:y, Float:z;
    if (sscanf(params, "fff", x, y, z))
    {
        return SendUsageMessage(playerid, "/vectorsize [x] [y] [z]");
    }
    SendInfoMessage(playerid, "VectorSize(%f, %f, %f) = %f", x, y, z, VectorSize(x, y, z));
    return 1;
}
