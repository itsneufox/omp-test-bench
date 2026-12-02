/*
    !        neufox's OMP Test Bench: Core Playground Tests (string.inc)
    *        Created by itsneufox

    ?        Description:
             Called from tests.inc.
*/
stock Core_TestString()
{
    Test_Check(strlen("") == 0 && strlen("hello") == 5 && strlen(!"hello") == 5, "string: strlen of unpacked and packed strings");

    // docs example: new string[32 char]; strpack(string, "Hi, how are you?");
    new packed[32 char], unpacked[32];
    Test_Check(strpack(packed, "Hi, how are you?") == 16, "string: strpack returns the characters packed (docs)");
    Test_Check(ispacked(packed), "string: ispacked is true for a packed string (docs)");
    Test_Check(strunpack(unpacked, packed) == 16 && !strcmp(unpacked, "Hi, how are you?"), "string: strunpack gives the text back");
    Test_Check(!ispacked(unpacked), "string: ispacked is false for an unpacked string (docs)");
    new small[8 char];
    Test_Check(strpack(small, "abcdefgh") == 7, "string: strpack stops at the buffer size (8 char = 7 characters)");
    Test_Check(!ispacked(""), "string: ispacked is false for an empty string");

    new text[40] = "Hello";
    // docs: "The length of the new destination string" (12); open.mp 1.6.7 returns
    // how many characters it appended (7).
    Test_Check(strcat(text, " World!") == 7, "string: strcat returns the characters appended");
    Test_Check(!strcmp(text, "Hello World!"), "string: strcat joins the strings (docs example)");
    new short[8] = "abc";
    Test_Check(strcat(short, "defghijk") == 4 && !strcmp(short, "abcdefg"), "string: strcat stops at maxlength");

    // docs example: strmid(string, "Extract 'HELLO' without the !!!!: HELLO!!!!", 34, 39) -> "HELLO".
    // (The docs call `end` the last character, but the example and the server
    // treat it as one past the last.)
    new part[6];
    Test_Check(strmid(part, "Extract 'HELLO' without the !!!!: HELLO!!!!", 34, 39) == 5 && !strcmp(part, "HELLO"), "string: strmid (docs example)");
    Test_Check(strmid(part, "abc", 5, 10) == 0 && part[0] == EOS, "string: strmid past the end gives nothing");
    Test_Check(strmid(part, "abcdef", 4, 2) == 0, "string: strmid with end before start gives nothing");
    Test_Check(strmid(part, "abcdefgh", 0, 8) == 5 && !strcmp(part, "abcde"), "string: strmid stops at the destination size");

    new name[24] = "player";
    Test_Check(strins(name, "[AFK]", 0) && !strcmp(name, "[AFK]player"), "string: strins at the start (docs example)");
    Test_Check(strins(name, "!", strlen(name)) && !strcmp(name, "[AFK]player!"), "string: strins at the end");
    new tight[8] = "abc";
    Test_Check(strins(tight, "123456789", 1) && !strcmp(tight, "a123456"), "string: strins cuts the result to maxlength");

    // docs example
    new sentence[42] = "We will delete everything apart from this";
    Test_Check(strdel(sentence, 0, 37) && !strcmp(sentence, "this"), "string: strdel (docs example)");
    Test_Check(!strdel(sentence, 10, 20) && !strcmp(sentence, "this"), "string: strdel past the end returns false and changes nothing");
    Test_Check(strdel(sentence, 2, 100) && !strcmp(sentence, "th"), "string: strdel with end past the end deletes to the end");

    // docs: the integer value; 0 if the string isn't numeric.
    Test_Check(strval("250") == 250 && strval("-7x") == -7 && strval("  12") == 12, "string: strval (docs example: \"250\")");
    Test_Check(strval("abc") == 0 && strval("") == 0, "string: strval is 0 for text that isn't a number (docs)");
    Test_Check(strval("2147483648") == cellmin, "string: strval wraps past cellmax");

    // docs example; open.mp includes the cellmin fix the docs mention.
    new number[16], packed_number[16 char];
    valstr(number, 250);
    Test_Check(!strcmp(number, "250"), "string: valstr (docs example)");
    valstr(number, cellmin);
    Test_Check(!strcmp(number, "-2147483648"), "string: valstr handles cellmin (docs: fixed in open.mp)");
    valstr(packed_number, -15, true);
    strunpack(number, packed_number);
    Test_Check(ispacked(packed_number) && !strcmp(number, "-15"), "string: valstr can pack the result");

    // strcmp docs: 0 when they match, 1 or -1 when a character differs, the
    // difference in length when one is part of the other. open.mp 1.6.7 only
    // returns -1, 0 or 1.
    Test_Check(strcmp("Hello World", "Hello World") == 0, "string: strcmp is 0 for equal strings (docs)");
    Test_Check(strcmp("Hello", "Hell No", false, 4) == 0, "string: strcmp compares only `length` characters (docs)");
    Test_Check(strcmp("a", "b") == -1 && strcmp("b", "a") == 1, "string: strcmp gives -1 or 1 for a different character (docs)");
    Test_Check(strcmp("a", "c") == -1, "string: strcmp gives -1, not the difference 'a' - 'c' (docs: string1[i] - string2[i])");
    Test_Check(strcmp("abc", "abcde") == -1 && strcmp("abcde", "abc") == 1, "string: strcmp gives -1 or 1, not the length difference, for a prefix (docs: the difference)");
    Test_Check(strcmp("ABC", "abc", true) == 0 && strcmp("ABC", "abc") != 0, "string: strcmp ignorecase (docs)");
    // The include says strcmp returns 0 if either string is empty; open.mp 1.6.7 doesn't.
    Test_Check(strcmp("", "abc") == -1 && strcmp("abc", "") == 1 && strcmp("", "") == 0, "string: strcmp with an empty string isn't 0");

    Test_Check(strequal("Hello World", "Hello World") && !strequal("Hello", "World"), "string: strequal (docs example)");
    Test_Check(strequal("HeLLo", "Hello", true) && !strequal("HeLLo", "Hello"), "string: strequal ignorecase (docs)");
    Test_Check(strequal("Hello", "Hell No", false, 4), "string: strequal with a length (docs)");
    Test_Check(strequal("", "") && !strequal("", "a") && !strequal("a", ""), "string: strequal with empty strings");

    // docs example: strfind("Are you in here?", "you", true) is 4.
    Test_Check(strfind("Are you in here?", "you", true) == 4, "string: strfind (docs example)");
    Test_Check(strfind("Are YOU in here?", "you") == -1 && strfind("Are YOU in here?", "you", true) == 4, "string: strfind is case sensitive unless ignorecase");
    Test_Check(strfind("abc", "x") == -1, "string: strfind is -1 when not found (docs)");
    Test_Check(strfind("abcabc", "abc", false, 1) == 3, "string: strfind starts at pos (docs)");
    Test_Check(strfind("abc", "") == -1, "string: strfind of an empty string is -1");

    // uuencode writes nothing and returns 0 in open.mp 1.6.7, whatever the input.
    new encoded[32];
    Test_Check(uuencode(encoded, !"Cat", 3) == 0 && encoded[0] == EOS, "string: uuencode produces nothing (docs: the encoded string)");
    // uudecode works: "#0V%T" is "Cat". It returns the byte count and stores
    // the bytes in memory order.
    new decoded[8];
    Test_Check(uudecode(decoded, "#0V%T") == 3, "string: uudecode returns the number of bytes");
    Test_Check(decoded[0] == ('C' | 'a' << 8 | 't' << 16), "string: uudecode decodes \"#0V%T\" to Cat");

    // docs example
    new destination[64] = "This is ", source[] = "a string in a 32 Bit Array";
    Test_Check(memcpy(destination, source, strlen(destination) * 4, sizeof(source) * 4, sizeof(destination)), "string: memcpy returns true (docs)");
    Test_Check(!strcmp(destination, "This is a string in a 32 Bit Array"), "string: memcpy joins the strings (docs example)");
    new cells[4] = {1, 2, 3, 4}, from[2] = {0x41424344, 0x45464748};
    Test_Check(memcpy(cells, from, 4, 4, sizeof(cells)) && cells[0] == 1 && cells[1] == 0x41424344 && cells[2] == 3, "string: memcpy copies whole cells");
    Test_Check(memcpy(cells, from, 1, 2, sizeof(cells)) && cells[0] == 0x00434401, "string: memcpy copies single bytes");
    Test_Check(!memcpy(cells, from, 12, 8, sizeof(cells)), "string: memcpy past the end returns false (docs)");
    Test_Check(!memcpy(cells, from, -4, 4, sizeof(cells)), "string: memcpy with a negative index returns false");
    return 1;
}
