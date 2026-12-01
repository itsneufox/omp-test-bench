/*
    !        neufox's OMP Test Bench: Core Commands (strings)
    *        Created by itsneufox

    ?        Description:
             string.inc: run each string native on your own text.
*/

#define CORE_TEXT_SIZE              (96)

CMD:strlen(playerid, params[])
{
    SendInfoMessage(playerid, "strlen(\"%s\") = %d", params, strlen(params));
    return 1;
}

CMD:strpack(playerid, params[])
{
    new packed[CORE_TEXT_SIZE char], unpacked[CORE_TEXT_SIZE];
    if (isnull(params))
    {
        return SendUsageMessage(playerid, "/strpack [text]");
    }
    new const packed_count = strpack(packed, params);
    new const unpacked_count = strunpack(unpacked, packed);
    SendInfoMessage(playerid, "strpack: %d characters in %d cells, ispacked = %s", packed_count, sizeof(packed), ispacked(packed) ? "true" : "false");
    SendInfoMessage(playerid, "strunpack: %d characters back: \"%s\" (ispacked = %s)", unpacked_count, unpacked, ispacked(unpacked) ? "true" : "false");
    return 1;
}

CMD:strcat(playerid, params[])
{
    new first[32], second[64];
    if (sscanf(params, "s[32]s[64]", first, second))
    {
        return SendUsageMessage(playerid, "/strcat [first] [second] (into a 32-cell string)");
    }
    new const added = strcat(first, second);
    SendInfoMessage(playerid, "strcat returned %d, result \"%s\" (%d characters)", added, first, strlen(first));
    return 1;
}

CMD:strmid(playerid, params[])
{
    new start, finish, text[CORE_TEXT_SIZE], part[CORE_TEXT_SIZE];
    if (sscanf(params, "iis[96]", start, finish, text))
    {
        return SendUsageMessage(playerid, "/strmid [start] [end] [text] (end not included)");
    }
    new const count = strmid(part, text, start, finish);
    SendInfoMessage(playerid, "strmid(%d, %d) returned %d: \"%s\"", start, finish, count, part);
    return 1;
}

CMD:strins(playerid, params[])
{
    new position, insert[32], text[CORE_TEXT_SIZE];
    if (sscanf(params, "is[32]s[96]", position, insert, text))
    {
        return SendUsageMessage(playerid, "/strins [position] [insert] [text]");
    }
    if (!(0 <= position <= strlen(text)))
    {
        // strins raises a runtime error past the end of the string.
        return SendErrorMessage(playerid, "The position must be 0 to %d.", strlen(text));
    }
    new const bool:ok = strins(text, insert, position);
    SendInfoMessage(playerid, "strins returned %s: \"%s\"", ok ? "true" : "false", text);
    return 1;
}

CMD:strdel(playerid, params[])
{
    new start, finish, text[CORE_TEXT_SIZE];
    if (sscanf(params, "iis[96]", start, finish, text))
    {
        return SendUsageMessage(playerid, "/strdel [start] [end] [text] (end not included)");
    }
    if (start < 0 || finish < 0)
    {
        return SendErrorMessage(playerid, "start and end can't be negative.");
    }
    new const bool:ok = strdel(text, start, finish);
    SendInfoMessage(playerid, "strdel returned %s: \"%s\"", ok ? "true" : "false", text);
    return 1;
}

CMD:strval(playerid, params[])
{
    SendInfoMessage(playerid, "strval(\"%s\") = %d", params, strval(params));
    return 1;
}

CMD:valstr(playerid, params[])
{
    new value, text[16], packed[16 char], unpacked[16];
    if (sscanf(params, "i", value))
    {
        return SendUsageMessage(playerid, "/valstr [whole number]");
    }
    valstr(text, value);
    valstr(packed, value, true);
    strunpack(unpacked, packed);
    SendInfoMessage(playerid, "valstr: \"%s\", packed: \"%s\" (ispacked = %s)", text, unpacked, ispacked(packed) ? "true" : "false");
    return 1;
}

CMD:strcmp(playerid, params[])
{
    new first[48], second[48], ignorecase, length;
    if (sscanf(params, "s[48]s[48]I(0)I(-1)", first, second, ignorecase, length))
    {
        return SendUsageMessage(playerid, "/strcmp [first] [second] [ignore case 1 or 0] [length]");
    }
    if (length == -1)
    {
        length = cellmax;
    }
    else if (length < 0)
    {
        return SendErrorMessage(playerid, "The length can't be negative.");
    }
    SendInfoMessage(playerid, "strcmp = %d, strequal = %s", strcmp(first, second, bool:ignorecase, length), strequal(first, second, bool:ignorecase, length) ? "true" : "false");
    return 1;
}

CMD:strfind(playerid, params[])
{
    new needle[32], text[CORE_TEXT_SIZE];
    if (sscanf(params, "s[32]s[96]", needle, text))
    {
        return SendUsageMessage(playerid, "/strfind [what] [text]");
    }
    SendInfoMessage(playerid, "strfind = %d, ignoring case = %d (-1: not found)", strfind(text, needle), strfind(text, needle, true));
    return 1;
}

CMD:uucode(playerid, params[])
{
    new action[8], text[64];
    if (sscanf(params, "s[8]s[64]", action, text))
    {
        return SendUsageMessage(playerid, "/uucode [encode or decode] [text]");
    }
    if (!strcmp(action, "encode", true))
    {
        new packed[64 char], encoded[128];
        strpack(packed, text);
        new length = strlen(text);
        if (length > 45) length = 45;
        new const result = uuencode(encoded, packed, length);
        SendInfoMessage(playerid, "uuencode returned %d: \"%s\"", result, encoded);
    }
    else if (!strcmp(action, "decode", true))
    {
        new decoded[64], shown[64];
        new const bytes = uudecode(decoded, text);
        // The bytes come back in memory order, 4 to a cell.
        new count;
        for (new i; i < bytes && i < sizeof(decoded) * 4 && count < sizeof(shown) - 1; i++)
        {
            new const c = (decoded[i / 4] >> ((i % 4) * 8)) & 0xFF;
            shown[count++] = (32 <= c < 127) ? c : '?';
        }
        shown[count] = EOS;
        SendInfoMessage(playerid, "uudecode returned %d bytes: \"%s\"", bytes, shown);
    }
    else
    {
        return SendUsageMessage(playerid, "/uucode [encode or decode] [text]");
    }
    return 1;
}

CMD:memcpy(playerid, params[])
{
    new index, bytes, text[32], destination[32] = "...............................";
    if (sscanf(params, "iis[32]", index, bytes, text))
    {
        return SendUsageMessage(playerid, "/memcpy [byte index] [bytes] [text] (into 31 dots, 4 bytes per character)");
    }
    new const bool:ok = memcpy(destination, text, index, bytes, sizeof(destination) - 1);
    SendInfoMessage(playerid, "memcpy returned %s: \"%s\"", ok ? "true" : "false", destination);
    return 1;
}
