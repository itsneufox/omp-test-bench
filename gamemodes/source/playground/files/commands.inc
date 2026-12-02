/*
    !        neufox's OMP Test Bench: Files Commands
    *        Created by itsneufox

    ?        Description:
             file.inc on your own files: [name] is 1-16 letters, digits or _,
             and becomes scriptfiles/playground/p<yourid>_<name>.txt (.ini for
             /cfg, no extension for /fdir).
*/

// Makes the path for `name`, or tells the player the name is bad.
static stock bool:Files_GetPath(const playerid, const name[], const extension[], path[], const size = sizeof(path))
{
    if (!Files_MakePath(playerid, name, extension, path, size))
    {
        SendErrorMessage(playerid, "File names are 1-%d letters, digits or _.", FILES_MAX_NAME);
        return false;
    }
    return true;
}

// Same, for a file the command is going to create.
static stock bool:Files_GetNewPath(const playerid, const name[], const extension[], path[], const size = sizeof(path))
{
    if (!Files_GetPath(playerid, name, extension, path, size))
    {
        return false;
    }
    if (!Files_Track(playerid, path))
    {
        SendErrorMessage(playerid, "You can have %d files and folders. /fremove one or /filecleanup.", FILES_MAX_ENTRIES);
        return false;
    }
    return true;
}

// Forgets a file if the command didn't manage to create it.
static stock Files_ForgetIfMissing(const playerid, const path[])
{
    if (!fexist(path))
    {
        Files_Untrack(playerid, path);
    }
    return 1;
}

CMD:fwrite(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], text[96], path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]s[96]", name, text))
    {
        return SendUsageMessage(playerid, "/fwrite [name] [text] (replaces the file; \\n starts a new line)");
    }
    if (!Files_GetNewPath(playerid, name, ".txt", path)) return 1;
    // "\n" typed in chat becomes a real line break.
    for (new i; text[i]; i++)
    {
        if (text[i] == '\\' && text[i + 1] == 'n')
        {
            text[i] = '\n';
            strdel(text, i + 1, i + 2);
        }
    }
    new const File:handle = fopen(path, io_write);
    if (!handle)
    {
        Files_ForgetIfMissing(playerid, path);
        return SendErrorMessage(playerid, "fopen(io_write) failed.");
    }
    new const written = fwrite(handle, text);
    fflush(handle);
    new const length = flength(handle);
    fclose(handle);
    SendSuccessMessage(playerid, "fwrite wrote %d characters, flength %d bytes (%s).", written, length, path);
    return 1;
}

CMD:fappend(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], text[96], path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]s[96]", name, text))
    {
        return SendUsageMessage(playerid, "/fappend [name] [text] (adds a line at the end)");
    }
    if (!Files_GetNewPath(playerid, name, ".txt", path)) return 1;
    strcat(text, "\n");
    new const written = Files_WriteText(path, text, true);
    Files_ForgetIfMissing(playerid, path);
    if (written == -1)
    {
        return SendErrorMessage(playerid, "fopen(io_append) failed.");
    }
    SendSuccessMessage(playerid, "fopen(io_append) + fwrite: %d characters added.", written);
    return 1;
}

CMD:fread(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]", name))
    {
        return SendUsageMessage(playerid, "/fread [name] (first %d lines)", FILES_MAX_LINES);
    }
    if (!Files_GetPath(playerid, name, ".txt", path)) return 1;
    new const File:handle = fopen(path, io_read);
    if (!handle)
    {
        return SendErrorMessage(playerid, "fopen(io_read) returned 0: there's no %s.", path);
    }
    new line[128], lines;
    while (lines < FILES_MAX_LINES && fread(handle, line))
    {
        // Don't show the line break itself.
        new length = strlen(line);
        while (length && (line[length - 1] == '\n' || line[length - 1] == '\r')) line[--length] = EOS;
        SendInfoMessage(playerid, "%d: %s", ++lines, line);
    }
    SendInfoMessage(playerid, "fread read %d lines; ftell %d of flength %d.", lines, ftell(handle), flength(handle));
    fclose(handle);
    return 1;
}

CMD:fputchar(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], character, utf8 = 1, path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]iI(1)", name, character, utf8) || !(0 <= character <= 0xFFFF))
    {
        return SendUsageMessage(playerid, "/fputchar [name] [character code 0-65535] [utf8 1 or 0] (adds it at the end)");
    }
    if (!Files_GetNewPath(playerid, name, ".txt", path)) return 1;
    new const File:handle = fopen(path, io_append);
    if (!handle)
    {
        Files_ForgetIfMissing(playerid, path);
        return SendErrorMessage(playerid, "fopen(io_append) failed.");
    }
    new const bool:ok = fputchar(handle, character, bool:utf8);
    fclose(handle);
    SendSuccessMessage(playerid, "fputchar(%d, %s) returned %s.", character, utf8 ? "UTF-8" : "extended ASCII", ok ? "true" : "false");
    return 1;
}

CMD:fgetchar(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], position, utf8 = 1, path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]iI(1)", name, position, utf8) || position < 0)
    {
        return SendUsageMessage(playerid, "/fgetchar [name] [byte position] [utf8 1 or 0]");
    }
    if (!Files_GetPath(playerid, name, ".txt", path)) return 1;
    new const File:handle = fopen(path, io_read);
    if (!handle)
    {
        return SendErrorMessage(playerid, "There's no %s.", path);
    }
    fseek(handle, position, seek_start);
    new const character = fgetchar(handle, bool:utf8);
    fclose(handle);
    if (character == EOF)
    {
        return SendInfoMessage(playerid, "fgetchar at %d returned EOF (-1).", position);
    }
    SendInfoMessage(playerid, "fgetchar at %d returned %d ('%c').", position, character, (32 <= character < 127) ? character : '?');
    return 1;
}

CMD:fblockwrite(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], numbers[64], values[FILES_MAX_CELLS], path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]s[64]", name, numbers))
    {
        return SendUsageMessage(playerid, "/fblockwrite [name] [up to %d numbers] (binary, .bin)", FILES_MAX_CELLS);
    }
    new count;
    // sscanf's "a<i>" needs an exact count, so read the numbers one by one.
    for (new i, start; count < FILES_MAX_CELLS; count++)
    {
        while (numbers[i] == ' ') i++;
        if (!numbers[i]) break;
        start = i;
        while (numbers[i] && numbers[i] != ' ') i++;
        new word[16];
        strmid(word, numbers, start, i);
        if (sscanf(word, "i", values[count]))
        {
            return SendUsageMessage(playerid, "/fblockwrite [name] [up to %d numbers]", FILES_MAX_CELLS);
        }
    }
    if (!count)
    {
        return SendUsageMessage(playerid, "/fblockwrite [name] [up to %d numbers]", FILES_MAX_CELLS);
    }
    if (!Files_GetNewPath(playerid, name, ".bin", path)) return 1;
    new const File:handle = fopen(path, io_write);
    if (!handle)
    {
        Files_ForgetIfMissing(playerid, path);
        return SendErrorMessage(playerid, "fopen(io_write) failed.");
    }
    new const written = fblockwrite(handle, values, count);
    new const length = flength(handle);
    fclose(handle);
    SendSuccessMessage(playerid, "fblockwrite wrote %d cells (%d bytes).", written, length);
    return 1;
}

CMD:fblockread(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], values[FILES_MAX_CELLS], path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]", name))
    {
        return SendUsageMessage(playerid, "/fblockread [name] (the .bin from /fblockwrite)");
    }
    if (!Files_GetPath(playerid, name, ".bin", path)) return 1;
    new const File:handle = fopen(path, io_read);
    if (!handle)
    {
        return SendErrorMessage(playerid, "There's no %s.", path);
    }
    new const count = fblockread(handle, values);
    fclose(handle);
    new text[128];
    for (new i; i < count; i++)
    {
        format(text, sizeof(text), "%s%d ", text, values[i]);
    }
    SendInfoMessage(playerid, "fblockread read %d cells: %s", count, text);
    return 1;
}

CMD:fseek(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], position, whence_name[8] = "start", path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]iS(start)[8]", name, position, whence_name))
    {
        return SendUsageMessage(playerid, "/fseek [name] [position] [start, current or end]");
    }
    new seek_whence:whence = seek_start;
    if (!strcmp(whence_name, "current", true)) whence = seek_current;
    else if (!strcmp(whence_name, "end", true)) whence = seek_end;
    else if (strcmp(whence_name, "start", true)) return SendUsageMessage(playerid, "/fseek [name] [position] [start, current or end]");
    if (!Files_GetPath(playerid, name, ".txt", path)) return 1;
    new const File:handle = fopen(path, io_read);
    if (!handle)
    {
        return SendErrorMessage(playerid, "There's no %s.", path);
    }
    new const result = fseek(handle, position, whence);
    new const where = ftell(handle);
    new rest[96];
    fread(handle, rest);
    new const length = flength(handle);
    fclose(handle);
    SendInfoMessage(playerid, "fseek returned %d, ftell %d of flength %d. From there: %s", result, where, length, rest);
    return 1;
}

CMD:finfo(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]", name))
    {
        return SendUsageMessage(playerid, "/finfo [name]");
    }
    if (!Files_GetPath(playerid, name, ".txt", path)) return 1;
    new size, timestamp, attributes, inode;
    if (!fstat(path, size, timestamp, attributes, inode))
    {
        return SendInfoMessage(playerid, "fexist %d, fstat false: there's no %s.", fexist(path), path);
    }
    SendInfoMessage(playerid, "%s: fexist %d, %d bytes, modified %d, attributes 0x%x, inode %d, filecrc 0x%08x", path, fexist(path), size, timestamp, attributes, inode, filecrc(path));
    return 1;
}

CMD:fcopy(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], target[FILES_MAX_NAME + 1], from[FILES_MAX_PATH], to[FILES_MAX_PATH];
    if (sscanf(params, "s[17]s[17]", name, target))
    {
        return SendUsageMessage(playerid, "/fcopy [name] [new name]");
    }
    if (!Files_GetPath(playerid, name, ".txt", from)) return 1;
    if (!fexist(from))
    {
        // fcopy returns true for a missing file too, so check first.
        return SendErrorMessage(playerid, "There's no %s.", from);
    }
    if (!Files_GetNewPath(playerid, target, ".txt", to)) return 1;
    new const bool:ok = fcopy(from, to);
    Files_ForgetIfMissing(playerid, to);
    SendInfoMessage(playerid, "fcopy returned %s; filecrc 0x%08x and 0x%08x.", ok ? "true" : "false", filecrc(from), filecrc(to));
    return 1;
}

CMD:frename(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], target[FILES_MAX_NAME + 1], from[FILES_MAX_PATH], to[FILES_MAX_PATH];
    if (sscanf(params, "s[17]s[17]", name, target))
    {
        return SendUsageMessage(playerid, "/frename [name] [new name]");
    }
    if (!Files_GetPath(playerid, name, ".txt", from)) return 1;
    if (!Files_GetNewPath(playerid, target, ".txt", to)) return 1;
    new const bool:ok = frename(from, to);
    if (ok)
    {
        Files_Untrack(playerid, from);
    }
    Files_ForgetIfMissing(playerid, to);
    SendInfoMessage(playerid, "frename returned %s.", ok ? "true" : "false");
    return 1;
}

CMD:fremove(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], extension[8] = "txt", path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]S(txt)[8]", name, extension))
    {
        return SendUsageMessage(playerid, "/fremove [name] [txt, bin or ini]");
    }
    if (strcmp(extension, "txt") && strcmp(extension, "bin") && strcmp(extension, "ini"))
    {
        return SendUsageMessage(playerid, "/fremove [name] [txt, bin or ini] (/fdir remove for folders)");
    }
    new dot_extension[8] = ".";
    strcat(dot_extension, extension);
    if (!Files_GetPath(playerid, name, dot_extension, path)) return 1;
    new const bool:ok = fremove(path);
    if (ok)
    {
        Files_Untrack(playerid, path);
    }
    SendInfoMessage(playerid, "fremove(\"%s\") returned %s.", path, ok ? "true" : "false");
    return 1;
}

CMD:ftouch(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]", name))
    {
        return SendUsageMessage(playerid, "/ftouch [name] (creates it, or updates its time)");
    }
    if (!Files_GetNewPath(playerid, name, ".txt", path)) return 1;
    new const bool:ok = ftouch(path);
    Files_ForgetIfMissing(playerid, path);
    SendInfoMessage(playerid, "ftouch returned %s, fexist %d.", ok ? "true" : "false", fexist(path));
    return 1;
}

CMD:fattrib(playerid, params[])
{
    new name[FILES_MAX_NAME + 1], timestamp, attributes = 0x0F, path[FILES_MAX_PATH];
    if (sscanf(params, "s[17]iI(15)", name, timestamp, attributes) || timestamp < 0)
    {
        return SendUsageMessage(playerid, "/fattrib [name] [timestamp, 0 keeps it] [attributes, 15 keeps them]");
    }
    if (!Files_GetPath(playerid, name, ".txt", path)) return 1;
    new const bool:ok = fattrib(path, timestamp, attributes);
    new size, modified;
    fstat(path, size, modified);
    SendInfoMessage(playerid, "fattrib returned %s; fstat timestamp %d.", ok ? "true" : "false", modified);
    return 1;
}

CMD:fdir(playerid, params[])
{
    new action[8], name[FILES_MAX_NAME + 1], target[FILES_MAX_NAME + 1], path[FILES_MAX_PATH], to[FILES_MAX_PATH];
    if (sscanf(params, "s[8]s[17]S()[17]", action, name, target))
    {
        return SendUsageMessage(playerid, "/fdir [create, rename or remove] [name] [new name]");
    }
    if (!strcmp(action, "create", true))
    {
        if (!Files_GetNewPath(playerid, name, "", path)) return 1;
        // fcreatedir and dcreate are the same native.
        new const bool:ok = dcreate(path);
        Files_ForgetIfMissing(playerid, path);
        SendInfoMessage(playerid, "fcreatedir(\"%s\") returned %s.", path, ok ? "true" : "false");
    }
    else if (!strcmp(action, "rename", true))
    {
        if (!Files_GetPath(playerid, name, "", path)) return 1;
        if (!Files_GetNewPath(playerid, target, "", to)) return 1;
        // drename and frename are the same native.
        new const bool:ok = drename(path, to);
        if (ok) Files_Untrack(playerid, path);
        Files_ForgetIfMissing(playerid, to);
        SendInfoMessage(playerid, "drename returned %s.", ok ? "true" : "false");
    }
    else if (!strcmp(action, "remove", true))
    {
        if (!Files_GetPath(playerid, name, "", path)) return 1;
        new const bool:ok = fremove(path);
        if (ok) Files_Untrack(playerid, path);
        SendInfoMessage(playerid, "fremove(\"%s\") returned %s (folders must be empty).", path, ok ? "true" : "false");
    }
    else
    {
        return SendUsageMessage(playerid, "/fdir [create, rename or remove] [name] [new name]");
    }
    return 1;
}

CMD:flist(playerid, params[])
{
    new pattern[32], found[FILES_MAX_PATH], name[FILES_MAX_PATH], index, count;
    Files_MakePattern(playerid, pattern);
    // fmatch: everything (files and folders), by index; the name comes back packed.
    while (count < FILES_MAX_ENTRIES + 2 && fmatch(found, pattern, count))
    {
        strunpack(name, found);
        SendInfoMessage(playerid, "fmatch %d: %s", count, name);
        count++;
    }
    new files, folders;
    while (files < FILES_MAX_ENTRIES + 2 && ffind(pattern, found, sizeof(found), index)) files++;
    index = 0;
    while (folders < FILES_MAX_ENTRIES + 2 && dfind(pattern, found, sizeof(found), index)) folders++;
    SendInfoMessage(playerid, "%d entries (fmatch), %d files (ffind), %d folders (dfind) in " FILES_DIR "/.", count, files, folders);
    return 1;
}

CMD:ftemp(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsageMessage(playerid, "/ftemp [text] (a temporary file, deleted when closed)");
    }
    new const File:handle = ftemp();
    if (!handle)
    {
        return SendErrorMessage(playerid, "ftemp returned 0.");
    }
    fwrite(handle, params);
    new const length = flength(handle);
    fseek(handle, 0, seek_start);
    new back[128];
    fread(handle, back);
    fclose(handle);
    SendInfoMessage(playerid, "ftemp: wrote %d bytes and read back \"%s\"; fclose deleted it.", length, back);
    return 1;
}

CMD:cfg(playerid, params[])
{
    new action[12], name[FILES_MAX_NAME + 1], section[24], key[24], value[64], path[FILES_MAX_PATH];
    if (sscanf(params, "s[12]s[17]s[24]S()[24]S()[64]", action, name, section, key, value))
    {
        return SendUsageMessage(playerid, "/cfg [write, writevalue, read, readvalue or delete] [file] [section or -] [key] [value]");
    }
    // "-" means no section (the keys outside any section).
    if (!strcmp(section, "-")) section[0] = EOS;
    if (!strcmp(action, "write", true) || !strcmp(action, "writevalue", true))
    {
        if (!key[0]) return SendUsageMessage(playerid, "/cfg %s [file] [section or -] [key] [value]", action);
        if (!Files_GetNewPath(playerid, name, ".ini", path)) return 1;
        new bool:ok;
        if (!strcmp(action, "write", true))
        {
            ok = writecfg(path, section, key, value);
        }
        else
        {
            new number;
            if (sscanf(value, "i", number))
            {
                Files_ForgetIfMissing(playerid, path);
                return SendUsageMessage(playerid, "/cfg writevalue [file] [section or -] [key] [number]");
            }
            ok = writecfgvalue(path, section, key, number);
        }
        Files_ForgetIfMissing(playerid, path);
        SendInfoMessage(playerid, "%s returned %s.", action, ok ? "true" : "false");
    }
    else if (!strcmp(action, "read", true))
    {
        if (!key[0]) return SendUsageMessage(playerid, "/cfg read [file] [section or -] [key]");
        if (!Files_GetPath(playerid, name, ".ini", path)) return 1;
        new text[64];
        new const length = readcfg(path, section, key, text, sizeof(text), "(not found)");
        SendInfoMessage(playerid, "readcfg returned %d: %s", length, text);
    }
    else if (!strcmp(action, "readvalue", true))
    {
        if (!key[0]) return SendUsageMessage(playerid, "/cfg readvalue [file] [section or -] [key]");
        if (!Files_GetPath(playerid, name, ".ini", path)) return 1;
        SendInfoMessage(playerid, "readcfgvalue = %d (-1 if not found)", readcfgvalue(path, section, key, -1));
    }
    else if (!strcmp(action, "delete", true))
    {
        if (!Files_GetPath(playerid, name, ".ini", path)) return 1;
        // No key deletes the whole section.
        SendInfoMessage(playerid, "deletecfg returned %s.", deletecfg(path, section, key) ? "true" : "false");
    }
    else
    {
        return SendUsageMessage(playerid, "/cfg [write, writevalue, read, readvalue or delete] [file] [section or -] [key] [value]");
    }
    return 1;
}

CMD:filecleanup(playerid, params[])
{
    Files_RemoveAll(playerid);
    SendSuccessMessage(playerid, "Your files and folders are deleted.");
    return 1;
}
