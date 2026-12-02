// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/misc/message/message.inc



/*

                    .oooooo..o ooooooooooooo   .oooooo.     .oooooo.   oooo    oooo  .oooooo..o
                    d8P'    `Y8 8'   888   `8  d8P'  `Y8b   d8P'  `Y8b  `888   .8P'  d8P'    `Y8
                    Y88bo.           888      888      888 888           888  d8'    Y88bo.
                    `"Y8888o.       888      888      888 888           88888[       `"Y8888o.
                        `"Y88b      888      888      888 888           888`88b.         `"Y88b
                    oo     .d8P      888      `88b    d88' `88b    ooo   888  `88b.  oo     .d8P
                    8""88888P'      o888o      `Y8bood8P'   `Y8bood8P'  o888o  o888o 8""88888P'

*/

// Port: INVALID_PLAYER_ID means everyone in the studio (upstream: every
// player, since the server was the studio). Upstream also cleared the chat
// before every message; on a shared server that is left out.
stock SendMessage(playerid, color, const message[], {Float, _}:...) {

    new message_buff[144 + 1];
    TdsVa_Format(message_buff, sizeof message_buff, message, 3);

    if(playerid == INVALID_PLAYER_ID) {
        Studio_LoopPlayers(i)
            SendClientMessage(i, color, message_buff);
    } else {
        SendClientMessage(playerid, color, message_buff);
    }
    return true;
}
