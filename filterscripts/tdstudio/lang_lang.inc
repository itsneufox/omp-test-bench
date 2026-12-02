// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/utils/lang/lang.inc
/*
    Port: English only. Upstream ships English, Portuguese, Spanish and
    French and remembers each player's choice in its database; this port
    keeps the English table (en.inc, same keys as keys.inc) and drops the
    picker, the /lang commands and the stored preference.
*/

#define L(%0,%1) LangText[%1]

new const
    LangText[E_LANG][LANG_STRING_SIZE] = {
        #include <../../filterscripts/tdstudio/lang_en>
    }
;

stock LangF(playerid, dest[], size, E_LANG:key, {Float, _}:...) {
    #pragma unused playerid
    TdsVa_Format(dest, size, LangText[key], 4);
}

// INVALID_PLAYER_ID: everyone in the studio.
stock SendLang(playerid, color, E_LANG:key, {Float, _}:...) {
    new message_buff[144 + 1];
    TdsVa_Format(message_buff, sizeof message_buff, LangText[key], 3);

    if(playerid == INVALID_PLAYER_ID) {
        Studio_LoopPlayers(i)
            SendClientMessage(i, color, message_buff);
    } else {
        SendClientMessage(playerid, color, message_buff);
    }
    return true;
}
