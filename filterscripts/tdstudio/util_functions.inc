// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/utils/functions.inc
            // Macros
#if !defined stringclear
    #define stringclear(%0) \
        %0[0] = EOS
#endif



/*

                    .oooooo..o ooooooooooooo   .oooooo.     .oooooo.   oooo    oooo  .oooooo..o
                    d8P'    `Y8 8'   888   `8  d8P'  `Y8b   d8P'  `Y8b  `888   .8P'  d8P'    `Y8
                    Y88bo.           888      888      888 888           888  d8'    Y88bo.
                    `"Y8888o.       888      888      888 888           88888[       `"Y8888o.
                        `"Y88b      888      888      888 888           888`88b.         `"Y88b
                    oo     .d8P      888      `88b    d88' `88b    ooo   888  `88b.  oo     .d8P
                    8""88888P'      o888o      `Y8bood8P'   `Y8bood8P'  o888o  o888o 8""88888P'

*/

// Port: colour packing, as in upstream's rgb.inc (RGB::RGBAToHex etc.).
#define RGB_RGBAToHex(%1,%2,%3,%4)      (((%4) & 0xFF) | (((%3) & 0xFF) << 8) | (((%2) & 0xFF) << 16) | ((%1) << 24))
#define RGB_HexToRGBA(%0,%1,%2,%3,%4)   (((%1) = ((%0) >>> 24)),((%2) = (((%0) >>> 16) & 0xFF)),((%3) = (((%0) >>> 8) & 0xFF)),((%4) = ((%0) & 0xFF)))

stock RGB_GetColorRGBA(color) {
    new rgb_string[10];
    format(rgb_string, sizeof rgb_string, "{%06x}", color >>> 8);
    return rgb_string;
}

stock Auth_GetName(playerid) {
    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof name);
    return name;
}

stock Util_GetPages(count, maxPerPage)
    return ((count / maxPerPage) + (count % maxPerPage > 0 ? (1) : (0)));

/*
    Port: small parsers standing in for the sscanf calls upstream made.
    Like sscanf they return 0 on success and 1 on failure.
*/

stock bool:Util_IsSpace(c)
    return c == ' ' || c == '\t';

stock Util_ScanInt(const input[], &value) {
    new i = 0, sign = 1, digits = 0, result = 0;
    while(Util_IsSpace(input[i])) i++;
    if(input[i] == '-' || input[i] == '+') {
        if(input[i] == '-') sign = -1;
        i++;
    }
    while('0' <= input[i] <= '9') {
        result = result * 10 + (input[i] - '0');
        digits++;
        i++;
    }
    if(!digits || digits > 10)
        return 1;
    value = result * sign;
    return 0;
}

// Reads one float starting at input[pos]; pos ends after it. Returns 0 on success.
stock Util_ScanFloatAt(const input[], &pos, &Float:value) {
    new i = pos, digits = 0;
    while(Util_IsSpace(input[i])) i++;
    new start = i;
    if(input[i] == '-' || input[i] == '+') i++;
    while('0' <= input[i] <= '9') { i++; digits++; }
    if(input[i] == '.') {
        i++;
        while('0' <= input[i] <= '9') { i++; digits++; }
    }
    if(!digits || i - start > 30)
        return 1;

    new number[32];
    strmid(number, input, start, i);
    value = floatstr(number);
    pos = i;
    return 0;
}

stock Util_ScanFloat(const input[], &Float:value) {
    new pos = 0;
    return Util_ScanFloatAt(input, pos, value);
}

// "ff": two floats separated by spaces.
stock Util_ScanFloat2(const input[], &Float:x, &Float:y) {
    new pos = 0;
    if(Util_ScanFloatAt(input, pos, x)) return 1;
    return Util_ScanFloatAt(input, pos, y);
}

// "p<,>a<f>[n]": n floats separated by commas (database columns).
stock Util_ScanFloatList(const input[], Float:values[], count) {
    new pos = 0;
    for(new i = 0; i < count; i++) {
        values[i] = 0.0;
        if(Util_ScanFloatAt(input, pos, values[i]))
            return 1;
        while(Util_IsSpace(input[pos]) || input[pos] == ',') pos++;
    }
    return 0;
}

// "p<,>a<i>[n]"
stock Util_ScanIntList(const input[], values[], count) {
    new pos = 0, number[16];
    for(new i = 0; i < count; i++) {
        values[i] = 0;
        while(Util_IsSpace(input[pos]) || input[pos] == ',') pos++;
        new start = pos;
        if(input[pos] == '-') pos++;
        while('0' <= input[pos] <= '9') pos++;
        if(pos == start || pos - start > 11)
            return 1;
        strmid(number, input, start, pos);
        values[i] = strval(number);
    }
    return 0;
}

static stock Util_HexDigit(c) {
    if('0' <= c <= '9') return c - '0';
    if('a' <= c <= 'f') return c - 'a' + 10;
    if('A' <= c <= 'F') return c - 'A' + 10;
    return -1;
}

stock Util_ScanHex(const input[], &value) {
    new i = 0, digits = 0, result = 0;
    while(Util_IsSpace(input[i])) i++;
    for(new d; (d = Util_HexDigit(input[i])) != -1; i++) {
        result = (result << 4) | d;
        digits++;
    }
    while(Util_IsSpace(input[i])) i++;
    if(!digits || digits > 8 || (input[i] != EOS && input[i] != '}'))
        return 1;
    value = result;
    return 0;
}

// Integers separated by spaces, commas or parentheses ("rgb(1, 2, 3)" after the prefix).
static stock Util_ScanNumbers(const input[], values[], max) {
    new count = 0, pos = 0;
    for(;;) {
        while(Util_IsSpace(input[pos]) || input[pos] == ',' || input[pos] == '(' || input[pos] == ')') pos++;
        if(input[pos] == EOS)
            break;
        new start = pos;
        while('0' <= input[pos] <= '9') pos++;
        if(pos == start || count >= max)
            return -1;
        new number[12];
        strmid(number, input, start, (pos - start > 10) ? start + 10 : pos);
        values[count++] = strval(number);
    }
    return count;
}

stock Util_ParseColor(const input[]) {

    new
        values[4],
        count,
        hex
    ;

    if(!strcmp(input, "rgba", true, 4) || !strcmp(input, "rgb", true, 3)) {                         // Format: rgba(r,g,b,a) / rgb(r,g,b)
        count = Util_ScanNumbers(input[(input[3] == 'a' || input[3] == 'A') ? 4 : 3], values, 4);
        if(count == 3) return RGB_RGBAToHex(values[0], values[1], values[2], 255);
        if(count == 4) return RGB_RGBAToHex(values[0], values[1], values[2], values[3]);
    }
    else if((input[0] == '#' && !Util_ScanHex(input[1], hex)) || (input[0] == '{' && !Util_ScanHex(input[1], hex)) || (input[0] == '0' && (input[1] == 'x' || input[1] == 'X') && !Util_ScanHex(input[2], hex))) {
        if (hex >= 0 && hex <= 0xFFFFFF)                                                             // Format: 0xFFFFFFFF or #FFFFFF or {FFFFFF}
            return (hex << 8 | 0xFF);

        return hex;
    }
    else {
        count = Util_ScanNumbers(input, values, 4);                                                 // Format: [r,g,b,a] or [r g b] or a single number
        if(count == 1) return values[0];
        if(count == 3) return RGB_RGBAToHex(values[0], values[1], values[2], 255);
        if(count == 4) return RGB_RGBAToHex(values[0], values[1], values[2], values[3]);
    }
    return 0xFFFFFFFF;
}

stock Util_CutString(dest[], maxlength, maxSize = sizeof dest) {

    if(strlen(dest) > maxlength) {
        dest[maxlength - 3] = '\0';
        strcat(dest, "...", maxSize);
    }
}

stock Util_GetForwardAngle(&Float:x, &Float:y, Float:angle, Float:distance) {
    x += (distance * floatsin(-angle, degrees));
    y += (distance * floatcos(-angle, degrees));
}

stock Util_ConverterTextdrawText(string[]) {

    new len = strlen(string);
    if(!len)
        return;

    for(new i; i < len; i++) {
        if(string[i] < 0x80)
            continue;

        switch(string[i]) {
            case 0xC0 .. 0xC3: string[i] -= 0x40;
            case 0xC7 .. 0xC9: string[i] -= 0x42;
            case 0xD2 .. 0xD5: string[i] -= 0x44;
            case 0xD9 .. 0xDC: string[i] -= 0x47;
            case 0xE0 .. 0xE3: string[i] -= 0x49;
            case 0xE7 .. 0xEF: string[i] -= 0x4B;
            case 0xF2 .. 0xF5: string[i] -= 0x4D;
            case 0xF9 .. 0xFC: string[i] -= 0x50;
            case 0xC4, 0xE4:   string[i] = 0x83;
            case 0xC6, 0xE6:   string[i] = 0x84;
            case 0xD6, 0xF6:   string[i] = 0x91;
            case 0xD1, 0xF1:   string[i] = 0xEC;
            case 0xDF:         string[i] = 0x96;
            case 0xBF:         string[i] = 0xAF;
        }
    }

    if(len > 0 && string[len - 1] == ' ')
        string[len - 1] = '\0';
}

stock Util_DeleteCharacters(dest[], amount, bool:start = false) {
    if(!start)
        strdel(dest, strlen(dest) - amount, strlen(dest));
    else
        strdel(dest, 0, amount);
}