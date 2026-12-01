/*
    !        neufox's OMP Test Bench: Files Playground API
    *        Created by itsneufox

    ?        Description:
             Every file a player makes lives in scriptfiles/playground/ and is
             called p<playerid>_<name>.<ext>, so players can't touch each
             other's files or anything else in scriptfiles. Each player can
             have FILES_MAX_ENTRIES files and folders; they're deleted on
             OnPlaygroundCleanup (/cleanup, /filecleanup and disconnect).
*/
// ==============================================================================================================================================================
// Data
// ==============================================================================================================================================================
#define FILES_DIR                   "playground"
#define FILES_MAX_ENTRIES           (6)
#define FILES_MAX_NAME              (16)
#define FILES_MAX_PATH              (48)
#define FILES_MAX_LINES             (8)     // lines /fread shows
#define FILES_MAX_CELLS             (8)     // cells /fblockwrite and /fblockread use

static Files_Path[MAX_PLAYERS][FILES_MAX_ENTRIES][FILES_MAX_PATH];

// ==============================================================================================================================================================
// Names and paths
// ==============================================================================================================================================================

// File names: 1-16 letters, digits or underscores (no dots, slashes or spaces).
stock bool:Files_IsValidName(const name[])
{
    new const length = strlen(name);
    if (!(1 <= length <= FILES_MAX_NAME))
    {
        return false;
    }
    for (new i; i < length; i++)
    {
        new const c = name[i];
        if (!(('a' <= c <= 'z') || ('A' <= c <= 'Z') || ('0' <= c <= '9') || c == '_'))
        {
            return false;
        }
    }
    return true;
}

// Writes "playground/p<playerid>_<name><extension>" (extension like ".txt",
// or "" for a folder). Returns false for a bad player or name.
stock bool:Files_MakePath(const playerid, const name[], const extension[], path[], const size = sizeof(path))
{
    path[0] = EOS;
    if (!(0 <= playerid < MAX_PLAYERS) || !Files_IsValidName(name))
    {
        return false;
    }
    format(path, size, FILES_DIR "/p%d_%s%s", playerid, name, extension);
    return true;
}

// The pattern that matches every file and folder of the player.
stock Files_MakePattern(const playerid, pattern[], const size = sizeof(pattern))
{
    return format(pattern, size, FILES_DIR "/p%d_*", playerid);
}

// ==============================================================================================================================================================
// Tracking
// ==============================================================================================================================================================
stock Files_Find(const playerid, const path[])
{
    if (!(0 <= playerid < MAX_PLAYERS) || !path[0]) return -1;
    for (new slot; slot < FILES_MAX_ENTRIES; slot++)
    {
        if (!strcmp(Files_Path[playerid][slot], path) && Files_Path[playerid][slot][0])
        {
            return slot;
        }
    }
    return -1;
}

stock bool:Files_IsTracked(const playerid, const path[])
{
    return Files_Find(playerid, path) != -1;
}

stock Files_Count(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS)) return 0;
    new count;
    for (new slot; slot < FILES_MAX_ENTRIES; slot++)
    {
        if (Files_Path[playerid][slot][0]) count++;
    }
    return count;
}

// Remembers a path the player is about to create. True if it's tracked (now or
// already), false when the player has FILES_MAX_ENTRIES already.
stock bool:Files_Track(const playerid, const path[])
{
    if (!(0 <= playerid < MAX_PLAYERS) || !path[0]) return false;
    if (Files_IsTracked(playerid, path)) return true;
    for (new slot; slot < FILES_MAX_ENTRIES; slot++)
    {
        if (!Files_Path[playerid][slot][0])
        {
            strcopy(Files_Path[playerid][slot], path, FILES_MAX_PATH);
            return true;
        }
    }
    return false;
}

stock bool:Files_Untrack(const playerid, const path[])
{
    new const slot = Files_Find(playerid, path);
    if (slot == -1) return false;
    Files_Path[playerid][slot][0] = EOS;
    return true;
}

// Deletes every file and folder the player made. Files go before folders, so
// the folders are empty when they're removed.
stock Files_RemoveAll(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS)) return 0;
    for (new pass; pass < 2; pass++)
    {
        for (new slot; slot < FILES_MAX_ENTRIES; slot++)
        {
            if (!Files_Path[playerid][slot][0]) continue;
            // Folders have no extension.
            new const bool:folder = strfind(Files_Path[playerid][slot], ".") == -1;
            if (folder != (pass == 1)) continue;
            fremove(Files_Path[playerid][slot]);
            Files_Path[playerid][slot][0] = EOS;
        }
    }
    return 1;
}

stock Files_ResetPlayer(const playerid)
{
    if (!(0 <= playerid < MAX_PLAYERS)) return 0;
    for (new slot; slot < FILES_MAX_ENTRIES; slot++)
    {
        Files_Path[playerid][slot][0] = EOS;
    }
    return 1;
}

// ==============================================================================================================================================================
// File operations used by the commands (each opens and closes its own handle)
// ==============================================================================================================================================================

// Writes `text` (io_write) or adds it (io_append). Returns what fwrite
// returned, or -1 if the file can't be opened.
stock Files_WriteText(const path[], const text[], const bool:append)
{
    new const File:handle = fopen(path, append ? io_append : io_write);
    if (!handle) return -1;
    new const written = fwrite(handle, text);
    fflush(handle);
    fclose(handle);
    return written;
}

// Reads a whole small file into `output` (at most size - 1 characters).
// Returns the length read, or -1 if it can't be opened.
stock Files_ReadText(const path[], output[], const size = sizeof(output))
{
    output[0] = EOS;
    new const File:handle = fopen(path, io_read);
    if (!handle) return -1;
    new line[128], length;
    while (fread(handle, line) && length < size - 1)
    {
        length += strcat(output, line, size);
    }
    fclose(handle);
    return length;
}

stock Files_Init()
{
    // Fails (harmlessly) when the folder is already there.
    fcreatedir(FILES_DIR);
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        Files_ResetPlayer(playerid);
    }
    return 1;
}
