/*
    !        neufox's OMP Test Bench: Files Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every file.inc native against its open.mp docs page (the
             include's comments where there is no page), inside
             scriptfiles/pgtest/, then every /filehelp command. Everything
             made here is deleted again.
*/
#define FILES_TEST_DIR "pgtest"

static stock Files_TestReadWrite()
{
    new File:handle, line[64];

    handle = fopen(FILES_TEST_DIR "/a.txt", io_write);
    Test_Check(handle != File:0, "files: fopen(io_write) creates a file (docs)");
    // docs: fwrite returns the length of the written string.
    Test_Check(fwrite(handle, "line one\r\nline two\n") == 19, "files: fwrite returns the length written (docs)");
    // docs: no specific return value. It returns true.
    Test_Check(fputchar(handle, 'Z', false), "files: fputchar returns true");
    Test_Check(fputchar(handle, 0xE9), "files: fputchar in UTF-8 (two bytes)");
    Test_Check(ftell(handle) == 22, "files: ftell is the position (docs)");
    Test_Check(flength(handle) == 22, "files: flength is the length in bytes (docs)");
    Test_Check(fflush(handle), "files: fflush returns true for a valid handle (docs)");
    Test_Check(fclose(handle), "files: fclose returns true (docs)");
    Test_Check(!fclose(handle), "files: fclose returns false for a closed file (docs: it may already be closed)");

    Test_Check(fexist(FILES_TEST_DIR "/a.txt") == 1 && fexist(FILES_TEST_DIR "/missing.txt") == 0, "files: fexist (include: 1 if it exists, 0 otherwise)");
    // docs: "The number of files that match the pattern". open.mp 1.6.7 has
    // no patterns here: a wildcard is just part of the name.
    Test_Check(fexist(FILES_TEST_DIR "/*.txt") == 0 && fexist(FILES_TEST_DIR "/?.txt") == 0, "files: fexist doesn't match wildcards (docs: number of matching files)");
    Test_Check(fexist(FILES_TEST_DIR) == 1, "files: fexist is 1 for a folder");

    handle = fopen(FILES_TEST_DIR "/a.txt", io_read);
    Test_Check(handle != File:0, "files: fopen(io_read) opens an existing file");
    // docs: returns the length of the text read; the line break is included (strcmp docs warning).
    Test_Check(fread(handle, line) == 10 && !strcmp(line, "line one\r\n"), "files: fread reads one line with its \\r\\n (docs)");
    Test_Check(fread(handle, line) == 9 && !strcmp(line, "line two\n"), "files: fread reads the next line");
    Test_Check(fgetchar(handle, false) == 'Z', "files: fgetchar reads one character (docs)");
    Test_Check(fgetchar(handle) == 0xE9, "files: fgetchar decodes UTF-8 (docs)");
    Test_Check(fgetchar(handle) == EOF, "files: fgetchar returns EOF at the end (docs)");
    Test_Check(fread(handle, line) == 0, "files: fread returns 0 at the end");

    // docs: fseek returns the new position. open.mp 1.6.7 returns 0 on
    // success and -1 on failure; ftell has the position.
    Test_Check(fseek(handle, 5, seek_start) == 0 && ftell(handle) == 5, "files: fseek from the start returns 0 (docs: the new position)");
    Test_Check(fread(handle, line, 4) == 3 && !strcmp(line, "one"), "files: fread stops at size - 1 characters");
    Test_Check(fseek(handle, -2, seek_current) == 0 && ftell(handle) == 6, "files: fseek from the current position");
    Test_Check(fseek(handle, -3, seek_end) == 0 && ftell(handle) == 19, "files: fseek from the end");
    Test_Check(fseek(handle, -100, seek_start) == -1 && ftell(handle) == 19, "files: fseek before the start returns -1 and doesn't move");
    Test_Check(fseek(handle, 1000, seek_start) == 0 && ftell(handle) == 1000 && fread(handle, line) == 0, "files: fseek past the end works, nothing to read there");
    fseek(handle);
    new packed[16 char];
    Test_Check(fread(handle, packed, sizeof(packed), true) == 10 && ispacked(packed), "files: fread can pack the line (docs)");
    // docs: io_read files can't be written.
    Test_Check(fwrite(handle, "x") == 0 && !fputchar(handle, 'x'), "files: fwrite and fputchar do nothing on an io_read file");
    fclose(handle);

    handle = fopen(FILES_TEST_DIR "/a.txt", io_append);
    Test_Check(fwrite(handle, "more") == 4, "files: fopen(io_append) adds to the file (docs)");
    Test_Check(fgetchar(handle) == EOF, "files: io_append is write-only (docs)");
    fclose(handle);
    handle = fopen(FILES_TEST_DIR "/a.txt", io_readwrite);
    Test_Check(flength(handle) == 26, "files: io_readwrite opens the existing file (docs)");
    fclose(handle);
    handle = fopen(FILES_TEST_DIR "/a.txt", io_write);
    Test_Check(flength(handle) == 0, "files: io_write erases the old contents (docs)");
    fwrite(handle, "hello");
    fclose(handle);

    Test_Check(fopen(FILES_TEST_DIR "/missing.txt", io_read) == File:0, "files: fopen(io_read) of a missing file is 0 (docs)");
    Test_Check(fopen("../core_escape.txt", io_write) == File:0 && fopen("/tmp/core_escape.txt", io_write) == File:0, "files: fopen can't leave scriptfiles (docs)");
    Test_Check(fopen("pg_no_folder/x.txt", io_write) == File:0, "files: fopen can't create a file in a missing folder");
    // Not in the docs: an empty name opens the scriptfiles folder itself.
    handle = fopen("", io_read);
    // Its flength depends on the filesystem (-1 on btrfs, the folder size on ext4).
    Test_Check(handle != File:0, "files: fopen(\"\") opens the folder");
    fclose(handle);

    // Binary
    new data[4] = {0x11223344, -1, 0, 7}, back[4];
    handle = fopen(FILES_TEST_DIR "/b.bin", io_write);
    // docs: no specific return value. It returns the cells written.
    Test_Check(fblockwrite(handle, data) == 4 && fblockwrite(handle, data, 2) == 2, "files: fblockwrite returns the cells written");
    Test_Check(flength(handle) == 24, "files: fblockwrite writes 4 bytes per cell");
    fclose(handle);
    handle = fopen(FILES_TEST_DIR "/b.bin", io_read);
    Test_Check(fblockread(handle, back) == 4 && back[0] == 0x11223344 && back[1] == -1 && back[3] == 7, "files: fblockread returns the cells read (docs)");
    Test_Check(fblockread(handle, back) == 2 && back[0] == 0x11223344, "files: fblockread reads what's left");
    Test_Check(fblockread(handle, back) == 0, "files: fblockread is 0 at the end (docs)");
    fclose(handle);

    // ftemp: docs: 0 if it fails, deleted on fclose.
    handle = ftemp();
    Test_Check(handle != File:0, "files: ftemp gives a handle (docs)");
    Test_Check(fwrite(handle, "temp") == 4 && flength(handle) == 4, "files: ftemp is readable and writable");
    fseek(handle);
    Test_Check(fread(handle, line) == 4 && !strcmp(line, "temp"), "files: ftemp reads back");
    Test_Check(fclose(handle), "files: fclose on ftemp");
    return 1;
}

static stock Files_TestInvalidHandles()
{
    // docs: invalid handles crash the server (fixed in open.mp). They fail instead.
    new buf[8];
    Test_Check(!fclose(File:0) && !fflush(File:0), "files: fclose and fflush are false for handle 0 (docs)");
    Test_Check(fwrite(File:0, "x") == 0 && fread(File:0, buf) == 0, "files: fwrite and fread are 0 for handle 0");
    Test_Check(flength(File:0) == 0 && ftell(File:0) == 0 && fseek(File:0, 1) == 0, "files: flength, ftell, fseek are 0 for handle 0");
    // docs: fgetchar returns EOF when it fails; for a bad handle it is 0.
    Test_Check(fgetchar(File:0) == 0 && !fputchar(File:0, 'a'), "files: fgetchar is 0 and fputchar false for handle 0");
    Test_Check(fblockwrite(File:0, buf, 2) == 0 && fblockread(File:0, buf, 2) == 0, "files: fblockwrite and fblockread are 0 for handle 0");
    Test_Check(!fclose(File:12345) && flength(File:12345) == 0, "files: a made-up handle is refused too");
    return 1;
}

static stock Files_TestManage()
{
    new size, timestamp, attributes, inode;
    // docs: true and the size/timestamp; false for a missing file.
    Test_Check(fstat(FILES_TEST_DIR "/a.txt", size, timestamp, attributes, inode) && size == 5, "files: fstat gives the size (docs)");
    Test_Check(timestamp > 1767225600 && inode != 0, "files: fstat gives the timestamp and inode (docs)");
    Test_Check(!fstat(FILES_TEST_DIR "/missing.txt", size), "files: fstat is false for a missing file (docs)");
    // docs: the CRC used in ZIP files; 0 if the file can't be opened.
    Test_Check(filecrc(FILES_TEST_DIR "/a.txt") == 907060870, "files: filecrc of \"hello\" is the zip CRC-32 0x3610A686 (docs)");
    Test_Check(filecrc(FILES_TEST_DIR "/missing.txt") == 0, "files: filecrc is 0 for a missing file (docs)");

    Test_Check(fcopy(FILES_TEST_DIR "/a.txt", FILES_TEST_DIR "/c.txt"), "files: fcopy returns true (docs)");
    Test_Check(filecrc(FILES_TEST_DIR "/c.txt") == filecrc(FILES_TEST_DIR "/a.txt"), "files: the copy has the same CRC");
    // docs: false on failure. open.mp 1.6.7 returns true and copies nothing.
    Test_Check(fcopy(FILES_TEST_DIR "/missing.txt", FILES_TEST_DIR "/d.txt") && !fexist(FILES_TEST_DIR "/d.txt"), "files: fcopy of a missing file returns true and makes nothing (docs: false)");
    Test_Check(frename(FILES_TEST_DIR "/c.txt", FILES_TEST_DIR "/e.txt"), "files: frename returns true (docs)");
    Test_Check(!fexist(FILES_TEST_DIR "/c.txt") && fexist(FILES_TEST_DIR "/e.txt"), "files: frename moves the file");
    Test_Check(!frename(FILES_TEST_DIR "/missing.txt", FILES_TEST_DIR "/f.txt"), "files: frename is false for a missing file (docs)");
    Test_Check(!frename(FILES_TEST_DIR "/e.txt", "pg_no_folder/e.txt") && fexist(FILES_TEST_DIR "/e.txt"), "files: frename into a missing folder fails");
    Test_Check(drename(FILES_TEST_DIR "/e.txt", FILES_TEST_DIR "/g.txt") && fexist(FILES_TEST_DIR "/g.txt"), "files: drename is frename");

    // docs: fattrib true on success. On Linux setting a timestamp fails and
    // changes nothing; with the defaults (keep both) it is true.
    fstat(FILES_TEST_DIR "/a.txt", size, timestamp);
    new after;
    Test_Check(!fattrib(FILES_TEST_DIR "/a.txt", 1709792895), "files: fattrib with a timestamp returns false here (docs example: true)");
    fstat(FILES_TEST_DIR "/a.txt", size, after);
    Test_Check(after == timestamp, "files: the timestamp didn't change");
    Test_Check(fattrib(FILES_TEST_DIR "/a.txt"), "files: fattrib with the defaults returns true");
    Test_Check(!fattrib(FILES_TEST_DIR "/missing.txt", 1709792895), "files: fattrib is false for a missing file (docs)");
    Test_Check(fattrib(FILES_TEST_DIR "/missing.txt") && !fexist(FILES_TEST_DIR "/missing.txt"), "files: fattrib with nothing to change is true even for a missing file");

    Test_Check(ftouch(FILES_TEST_DIR "/t.txt") && fexist(FILES_TEST_DIR "/t.txt"), "files: ftouch creates a missing file");
    Test_Check(ftouch(FILES_TEST_DIR "/a.txt") && filecrc(FILES_TEST_DIR "/a.txt") == 907060870, "files: ftouch keeps an existing file's contents");

    // Folders. docs: fcreatedir true on success; fremove deletes empty folders.
    Test_Check(fcreatedir(FILES_TEST_DIR "/sub"), "files: fcreatedir returns true (docs)");
    Test_Check(!fcreatedir(FILES_TEST_DIR "/sub"), "files: fcreatedir is false when it exists");
    Test_Check(dcreate(FILES_TEST_DIR "/sub2") && fexist(FILES_TEST_DIR "/sub2"), "files: dcreate is fcreatedir");
    Test_Check(fcopy(FILES_TEST_DIR "/a.txt", FILES_TEST_DIR "/sub/inner.txt") && fexist(FILES_TEST_DIR "/sub/inner.txt"), "files: fcopy into a folder");
    Test_Check(!fremove(FILES_TEST_DIR "/sub"), "files: fremove is false for a folder that isn't empty (fcreatedir docs)");
    Test_Check(fremove(FILES_TEST_DIR "/sub/inner.txt") && fremove(FILES_TEST_DIR "/sub"), "files: fremove deletes the file and then the empty folder (docs)");
    Test_Check(!fexist(FILES_TEST_DIR "/sub"), "files: the folder is gone");
    Test_Check(fstat(FILES_TEST_DIR "/sub2", size, timestamp, attributes) && attributes & 0x4000, "files: fstat of a folder has the directory bit");

    // fmatch: name comes back packed, without the folder; index picks the match.
    new found[32], unpacked[32], count, bool:saw_a, bool:saw_sub2;
    while (count < 20 && fmatch(found, FILES_TEST_DIR "/*", count))
    {
        strunpack(unpacked, found);
        if (!strcmp(unpacked, "a.txt")) saw_a = true;
        if (!strcmp(unpacked, "sub2")) saw_sub2 = true;
        count++;
    }
    // a.txt, b.bin, g.txt, t.txt, sub2, and "*" also matches . and ..
    Test_Check(count == 7 && saw_a && saw_sub2, "files: fmatch lists files and folders, . and .. too (docs)");
    Test_Check(fmatch(found, FILES_TEST_DIR "/*.bin", 0) && !fmatch(unpacked, FILES_TEST_DIR "/*.bin", 1), "files: fmatch with a pattern, past the last match it's false (docs)");
    strunpack(unpacked, found);
    Test_Check(!strcmp(unpacked, "b.bin") && ispacked(found), "files: fmatch gives a packed name (docs)");
    Test_Check(!fmatch(found, FILES_TEST_DIR "/*.nothing", 0), "files: fmatch is false when nothing matches (docs)");

    // ffind / dfind (no docs page): files only / folders only (with . and ..), packed.
    new index, files, folders;
    while (files < 20 && ffind(FILES_TEST_DIR "/*", found, sizeof(found), index)) files++;
    Test_Check(files == 4 && index == 4, "files: ffind finds the 4 files and counts idx up");
    index = 0;
    while (folders < 20 && dfind(FILES_TEST_DIR "/*", found, sizeof(found), index)) folders++;
    Test_Check(folders == 3, "files: dfind finds the folder plus . and ..");
    index = 0;
    Test_Check(dfind(FILES_TEST_DIR "/sub*", found, sizeof(found), index) && ispacked(found), "files: dfind gives a packed name");
    strunpack(unpacked, found);
    Test_Check(!strcmp(unpacked, "sub2"), "files: dfind finds sub2");
    Test_Check(fremove(FILES_TEST_DIR "/sub2"), "files: fremove of the empty folder");
    return 1;
}

static stock Files_TestConfig()
{
    new const file[] = FILES_TEST_DIR "/c.ini";
    new value[32];
    Test_Check(writecfg(file, "sec", "key", "value one"), "files: writecfg returns true (include)");
    Test_Check(writecfgvalue(file, "sec", "num", -42), "files: writecfgvalue returns true (include)");
    Test_Check(writecfg(file, "", "top", "t"), "files: writecfg outside any section");
    // include: readcfg returns the number of characters stored.
    Test_Check(readcfg(file, "sec", "key", value) == 9 && !strcmp(value, "value one"), "files: readcfg reads the text");
    Test_Check(readcfg(file, "sec", "missing", value, sizeof(value), "def") == 3 && !strcmp(value, "def"), "files: readcfg gives defvalue for a missing key (include)");
    Test_Check(readcfg(file, "", "top", value) == 1 && !strcmp(value, "t"), "files: readcfg outside any section");
    new packed[8 char];
    Test_Check(readcfg(file, "sec", "key", packed, sizeof(packed), "", true) && ispacked(packed), "files: readcfg can pack the text (include)");
    Test_Check(readcfgvalue(file, "sec", "num") == -42, "files: readcfgvalue reads the number");
    Test_Check(readcfgvalue(file, "sec", "nope", 99) == 99, "files: readcfgvalue gives defvalue for a missing key (include)");
    Test_Check(readcfgvalue(file, "sec", "key", 5) == 0, "files: readcfgvalue of text that isn't a number is 0, not defvalue");
    Test_Check(writecfg(file, "sec", "key", "two"), "files: writecfg replaces a key");
    readcfg(file, "sec", "key", value);
    Test_Check(!strcmp(value, "two"), "files: the key has the new value");
    Test_Check(deletecfg(file, "sec", "num") && readcfgvalue(file, "sec", "num", 7) == 7, "files: deletecfg deletes a key (include)");
    // include: false on failure. A missing key or file still gives true.
    Test_Check(deletecfg(file, "sec", "nope"), "files: deletecfg of a missing key returns true");
    Test_Check(deletecfg(FILES_TEST_DIR "/none.ini", "sec", "x") && !fexist(FILES_TEST_DIR "/none.ini"), "files: deletecfg of a missing file returns true and makes nothing");
    Test_Check(deletecfg(file, "sec"), "files: deletecfg without a key deletes the section (include)");
    readcfg(file, "sec", "key", value, sizeof(value), "gone");
    Test_Check(!strcmp(value, "gone"), "files: the section is gone");
    readcfg(file, "", "top", value);
    Test_Check(!strcmp(value, "t"), "files: keys outside the section stay");
    Test_Check(fremove(file), "files: remove the INI file");
    return 1;
}

static stock Files_TestModule()
{
    new path[FILES_MAX_PATH];
    Test_Check(Files_MakePath(3, "notes", ".txt", path) && !strcmp(path, "playground/p3_notes.txt"), "files: player paths are playground/p<id>_<name>.txt");
    Test_Check(!Files_MakePath(3, "../x", ".txt", path) && !Files_MakePath(3, "a.b", ".txt", path) && !Files_MakePath(3, "", ".txt", path) && path[0] == EOS, "files: names with dots, slashes or nothing are refused");
    Test_Check(!Files_MakePath(3, "abcdefghijklmnopq", ".txt", path) && !Files_MakePath(-1, "a", ".txt", path) && !Files_MakePath(MAX_PLAYERS, "a", ".txt", path), "files: long names and bad players are refused");

    // Commands with known input, as player 3.
    new const playerid = 3;
    Test_ResetPlayer(playerid);
    Files_RemoveAll(playerid);
    Test_Command("fwrite", "notes hello\\nworld", playerid);
    Test_Check(filecrc("playground/p3_notes.txt") == -1417857067 && Files_Count(playerid) == 1, "files: /fwrite writes \\n as a line break");
    Test_Command("fappend", "notes more", playerid);
    new text[64];
    Files_ReadText("playground/p3_notes.txt", text);
    Test_Check(!strcmp(text, "hello\nworldmore\n"), "files: /fappend adds a line to the end");
    Test_Command("fputchar", "chars 90 0", playerid);
    Test_Command("fputchar", "chars 233", playerid);
    Test_Check(filecrc("playground/p3_chars.txt") == -776475211, "files: /fputchar writes ASCII and UTF-8");
    Test_Command("fblockwrite", "nums 1 2 3", playerid);
    new size;
    Test_Check(fstat("playground/p3_nums.bin", size) && size == 12, "files: /fblockwrite writes 3 cells");
    Test_Command("fcopy", "notes copy", playerid);
    Test_Check(filecrc("playground/p3_copy.txt") == filecrc("playground/p3_notes.txt"), "files: /fcopy");
    Test_Command("frename", "copy moved", playerid);
    Test_Check(!fexist("playground/p3_copy.txt") && fexist("playground/p3_moved.txt") && !Files_IsTracked(playerid, "playground/p3_copy.txt"), "files: /frename moves the file and its tracking");
    Test_Command("fdir", "create box", playerid);
    Test_Check(fexist("playground/p3_box") && Files_Count(playerid) == 5, "files: /fdir create");
    Test_Command("cfg", "write conf main name hello", playerid);
    Test_Check(Files_Count(playerid) == 6, "files: 6 files and folders");
    Test_Command("ftouch", "seventh", playerid);
    Test_Check(!fexist("playground/p3_seventh.txt") && Files_Count(playerid) == 6, "files: a 7th file is refused");
    Test_Command("fremove", "moved", playerid);
    Test_Check(!fexist("playground/p3_moved.txt") && Files_Count(playerid) == 5, "files: /fremove");
    Test_Command("fcopy", "nothing_here copy2", playerid);
    Test_Check(!fexist("playground/p3_copy2.txt") && Files_Count(playerid) == 5, "files: /fcopy of a missing file makes nothing (fcopy says true)");
    Test_Command("fwrite", "../escape x", playerid);
    Test_Check(!fexist("escape.txt") && !fexist("playground/escape.txt") && Files_Count(playerid) == 5, "files: /fwrite refuses paths");

    // Other players can't reach them; cleanup deletes them all.
    Test_Command("fremove", "notes", 4);
    Test_Check(fexist("playground/p3_notes.txt") == 1, "files: another player's /fremove doesn't reach your files");
    Files_RemoveAll(playerid);
    Test_Check(!fexist("playground/p3_notes.txt") && !fexist("playground/p3_box") && !fexist("playground/p3_conf.ini") && !fexist("playground/p3_nums.bin") && Files_Count(playerid) == 0, "files: Files_RemoveAll deletes the files and folders");
    new found[32];
    Test_Check(!fmatch(found, "playground/p3_*", 0), "files: nothing of the player is left");
    Test_Check(!Files_RemoveAll(-1) && !Files_Track(MAX_PLAYERS, "x") && Files_Count(-1) == 0, "files: bad player IDs never index out of bounds");
    return 1;
}

static const Files_TestCommands[][] =
{
    "fwrite", "fappend", "fread", "fputchar", "fgetchar", "fblockwrite", "fblockread", "fseek", "finfo",
    "fcopy", "frename", "fremove", "ftouch", "fattrib", "fdir", "flist", "ftemp", "cfg", "filecleanup", "filehelp"
};

#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(fcreatedir(FILES_TEST_DIR), "files: fcreatedir makes the test folder");
    Files_TestReadWrite();
    Files_TestInvalidHandles();
    Files_TestManage();
    Files_TestConfig();
    Test_Check(fremove(FILES_TEST_DIR "/a.txt") && fremove(FILES_TEST_DIR "/b.bin") && fremove(FILES_TEST_DIR "/g.txt") && fremove(FILES_TEST_DIR "/t.txt"), "files: fremove returns true (docs)");
    Test_Check(!fremove(FILES_TEST_DIR "/a.txt"), "files: fremove is false for a missing file (docs)");
    Test_Check(fremove(FILES_TEST_DIR) && !fexist(FILES_TEST_DIR), "files: the test folder is deleted");

    Files_TestModule();

    // Seed player 0 with files so the random input reaches past "no such file".
    Test_Command("fwrite", "a 1 2 3", 0);
    Test_Command("fblockwrite", "a 1 2", 0);
    for (new i; i < sizeof(Files_TestCommands); i++)
    {
        Test_CheckCommand(Files_TestCommands[i], ADMIN_LEVEL_NONE);
        Test_FuzzCommand(Files_TestCommands[i]);
    }
    Files_RemoveAll(0);
    new found[32];
    Test_Check(!fmatch(found, "playground/p0_*", 0) && Files_Count(0) == 0, "files: nothing left over after the command tests");
    return 0;
}
