/*
    Textdraw Studio port: variadic formatting without YSI.

    Upstream used y_va (va_return, ___(n)) to pass "..." arguments on to
    format(). TdsVa_Format does the same without YSI: it reads the caller's
    arguments from position `start` onwards out of the caller's stack frame,
    copies each into its own buffer (the string for %s/%q, the raw cell for
    anything else) and calls format() with those buffers. format() takes its
    variadic arguments by reference, so a cell buffer reads back as the value
    and a string buffer as the string.

    Limits: TDS_VA_MAX_ARGS arguments, TDS_VA_ARG_SIZE characters per string.
*/

#define TDS_VA_MAX_ARGS     (12)
#define TDS_VA_ARG_SIZE     (1024 + 1)

static stock
    TdsVa_Buf[TDS_VA_MAX_ARGS][TDS_VA_ARG_SIZE],
    bool:TdsVa_IsString[TDS_VA_MAX_ARGS]
;

// Reads the conversion specifiers in fmt so the caller knows which
// arguments are strings. Returns how many arguments fmt consumes.
stock TdsVa_Parse(const fmt[])
{
    new count = 0;
    for (new s = 0; s < TDS_VA_MAX_ARGS; s++)
        TdsVa_IsString[s] = false;

    for (new i = 0; fmt[i] != EOS; i++)
    {
        if (fmt[i] != '%')
            continue;

        i++;
        if (fmt[i] == '%')
            continue;

        // flags, width and precision
        while (fmt[i] != EOS && (fmt[i] == '-' || fmt[i] == '+' || fmt[i] == ' ' || fmt[i] == '#' || fmt[i] == '.' || ('0' <= fmt[i] <= '9')))
            i++;

        if (fmt[i] == EOS)
            break;

        if (count < TDS_VA_MAX_ARGS)
            TdsVa_IsString[count] = (fmt[i] == 's' || fmt[i] == 'q');

        count++;
    }
    return count;
}

static stock TdsVa_Peek(address)
{
    new value;
    #emit LOAD.S.pri address
    #emit LOAD.I
    #emit STOR.S.pri value
    return value;
}

// Formats into dest using the CALLER's arguments from index `start` on:
//     stock Say(const fmt[], {Float, _}:...) { new o[144]; TdsVa_Format(o, sizeof o, fmt, 1); ... }
// The caller's frame holds its argument count at +8 and the arguments
// from +12; variadic arguments are passed by address.
stock TdsVa_Format(dest[], size, const fmt[], start)
{
    new frame;
    #emit LOAD.S.pri 0
    #emit STOR.S.pri frame

    new count = TdsVa_Peek(frame + 8) / 4;

    // Nothing to format: copy as is, so a '%' in user text is left alone.
    if (count <= start)
    {
        dest[0] = EOS;
        strcat(dest, fmt, size);
        return;
    }

    TdsVa_Parse(fmt);

    for (new i = start, slot = 0; i < count && slot < TDS_VA_MAX_ARGS; i++, slot++)
    {
        new address = TdsVa_Peek(frame + 12 + i * 4);
        if (!TdsVa_IsString[slot])
        {
            TdsVa_Buf[slot][0] = TdsVa_Peek(address);
            TdsVa_Buf[slot][1] = EOS;
            continue;
        }

        new j = 0;
        for (; j < TDS_VA_ARG_SIZE - 1; j++)
        {
            new c = TdsVa_Peek(address + j * 4);
            if (c == EOS)
                break;
            TdsVa_Buf[slot][j] = c;
        }
        TdsVa_Buf[slot][j] = EOS;
    }

    // open.mp warns when format() gets more arguments than specifiers.
    new used = TdsVa_Parse(fmt);
    if (used > count - start)
        used = count - start;

    switch (used)
    {
        case 1: format(dest, size, fmt, TdsVa_Buf[0]);
        case 2: format(dest, size, fmt, TdsVa_Buf[0], TdsVa_Buf[1]);
        case 3: format(dest, size, fmt, TdsVa_Buf[0], TdsVa_Buf[1], TdsVa_Buf[2]);
        case 4: format(dest, size, fmt, TdsVa_Buf[0], TdsVa_Buf[1], TdsVa_Buf[2], TdsVa_Buf[3]);
        case 5: format(dest, size, fmt, TdsVa_Buf[0], TdsVa_Buf[1], TdsVa_Buf[2], TdsVa_Buf[3], TdsVa_Buf[4]);
        case 6: format(dest, size, fmt, TdsVa_Buf[0], TdsVa_Buf[1], TdsVa_Buf[2], TdsVa_Buf[3], TdsVa_Buf[4], TdsVa_Buf[5]);
        case 7: format(dest, size, fmt, TdsVa_Buf[0], TdsVa_Buf[1], TdsVa_Buf[2], TdsVa_Buf[3], TdsVa_Buf[4], TdsVa_Buf[5], TdsVa_Buf[6]);
        case 8: format(dest, size, fmt, TdsVa_Buf[0], TdsVa_Buf[1], TdsVa_Buf[2], TdsVa_Buf[3], TdsVa_Buf[4], TdsVa_Buf[5], TdsVa_Buf[6], TdsVa_Buf[7]);
        case 9: format(dest, size, fmt, TdsVa_Buf[0], TdsVa_Buf[1], TdsVa_Buf[2], TdsVa_Buf[3], TdsVa_Buf[4], TdsVa_Buf[5], TdsVa_Buf[6], TdsVa_Buf[7], TdsVa_Buf[8]);
        case 10: format(dest, size, fmt, TdsVa_Buf[0], TdsVa_Buf[1], TdsVa_Buf[2], TdsVa_Buf[3], TdsVa_Buf[4], TdsVa_Buf[5], TdsVa_Buf[6], TdsVa_Buf[7], TdsVa_Buf[8], TdsVa_Buf[9]);
        case 11: format(dest, size, fmt, TdsVa_Buf[0], TdsVa_Buf[1], TdsVa_Buf[2], TdsVa_Buf[3], TdsVa_Buf[4], TdsVa_Buf[5], TdsVa_Buf[6], TdsVa_Buf[7], TdsVa_Buf[8], TdsVa_Buf[9], TdsVa_Buf[10]);
        case 12: format(dest, size, fmt, TdsVa_Buf[0], TdsVa_Buf[1], TdsVa_Buf[2], TdsVa_Buf[3], TdsVa_Buf[4], TdsVa_Buf[5], TdsVa_Buf[6], TdsVa_Buf[7], TdsVa_Buf[8], TdsVa_Buf[9], TdsVa_Buf[10], TdsVa_Buf[11]);
        default: format(dest, size, fmt);
    }
}

stock va_return(const fmt[], {Float, _}:...)
{
    new out[TDS_VA_ARG_SIZE];
    TdsVa_Format(out, sizeof out, fmt, 1);
    return out;
}
