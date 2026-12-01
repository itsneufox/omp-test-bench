/*
    !        neufox's OMP Test Bench: Textdraws Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every global and player textdraw native against its open.mp
             docs page, then every /td command.

             Global textdraws: config.json sets "textdraw": {"global_limit": 0},
             so the global pool is empty and every global native is checked
             on its failure path ("global pool disabled by config").

             Player textdraws need a real player: simulated players aren't in
             open.mp's pool, so the tests make one NPC (destroyed at the end).
*/
static const TdTest_Commands[][] = {
    "tdhelp", "tdcreate", "tdlist", "tdselect", "tdinfo", "tdshow", "tdhide", "tddestroy", "tdcleanup",
    "tdmouse", "tdmouseoff", "tdtext", "tdpos", "tdlettersize", "tdtextsize", "tdalign", "tdfont",
    "tdcolour", "tdbgcolour", "tdbox", "tdboxcolour", "tdshadow", "tdoutline", "tdproportional",
    "tdselectable", "tdmodel", "tdrot", "tdvehcol"
};

static stock bool:TdTest_Near(const Float:a, const Float:b)
{
    return floatabs(a - b) < 0.001;
}

// ==============================================================================================================================================================
// Global textdraws: pool disabled by config
// ==============================================================================================================================================================
static stock TdTest_GlobalPoolDisabled(const npcid)
{
    // TextDrawCreate docs: returns the ID of the created textdraw. With no
    // pool it fails and returns INVALID_TEXT_DRAW (the include's failure value).
    new const Text:created = TextDrawCreate(10.0, 20.0, "global %d", 1);
    Test_Check(created == INVALID_TEXT_DRAW, "textdraws: global pool disabled by config: TextDrawCreate returns INVALID_TEXT_DRAW");
    Test_Check(!IsValidTextDraw(created), "textdraws: global pool disabled by config: nothing was created");

    static const Text:bad_ids[] = { INVALID_TEXT_DRAW, Text:0, Text:1, Text:-1, Text:2047, Text:2048, Text:cellmax };
    for (new i; i < sizeof(bad_ids); i++)
    {
        new const Text:textid = bad_ids[i];
        Test_Check(!IsValidTextDraw(textid), "textdraws: global pool disabled by config: IsValidTextDraw is false");

        // Setters. TextDrawUseBox, TextDrawSetShadow, TextDrawShowForPlayer
        // and TextDrawShowForAll docs: false when the textdraw doesn't exist.
        // The other docs pages say "no specific values"; open.mp returns false.
        Test_Check(!TextDrawUseBox(textid, true), "textdraws: global pool disabled by config: TextDrawUseBox is false");
        Test_Check(!TextDrawSetShadow(textid, 1), "textdraws: global pool disabled by config: TextDrawSetShadow is false");
        Test_Check(!TextDrawShowForPlayer(npcid, textid), "textdraws: global pool disabled by config: TextDrawShowForPlayer is false");
        Test_Check(!TextDrawShowForAll(textid), "textdraws: global pool disabled by config: TextDrawShowForAll is false");
        Test_Check(!TextDrawHideForPlayer(npcid, textid), "textdraws: global pool disabled by config: TextDrawHideForPlayer is false");
        Test_Check(!TextDrawHideForAll(textid), "textdraws: global pool disabled by config: TextDrawHideForAll is false");
        Test_Check(!TextDrawDestroy(textid), "textdraws: global pool disabled by config: TextDrawDestroy is false");
        Test_Check(!TextDrawLetterSize(textid, 1.0, 2.0), "textdraws: global pool disabled by config: TextDrawLetterSize is false");
        Test_Check(!TextDrawTextSize(textid, 1.0, 2.0), "textdraws: global pool disabled by config: TextDrawTextSize is false");
        Test_Check(!TextDrawAlignment(textid, TEXT_DRAW_ALIGN_CENTRE), "textdraws: global pool disabled by config: TextDrawAlignment is false");
        Test_Check(!TextDrawColour(textid, 0xFF0000FF), "textdraws: global pool disabled by config: TextDrawColour is false");
        Test_Check(!TextDrawBoxColour(textid, 0xFF0000FF), "textdraws: global pool disabled by config: TextDrawBoxColour is false");
        Test_Check(!TextDrawSetOutline(textid, 1), "textdraws: global pool disabled by config: TextDrawSetOutline is false");
        Test_Check(!TextDrawBackgroundColour(textid, 0xFF0000FF), "textdraws: global pool disabled by config: TextDrawBackgroundColour is false");
        Test_Check(!TextDrawFont(textid, TEXT_DRAW_FONT_2), "textdraws: global pool disabled by config: TextDrawFont is false");
        Test_Check(!TextDrawSetProportional(textid, false), "textdraws: global pool disabled by config: TextDrawSetProportional is false");
        Test_Check(!TextDrawSetSelectable(textid, true), "textdraws: global pool disabled by config: TextDrawSetSelectable is false");
        Test_Check(!TextDrawSetString(textid, "x %d", 1), "textdraws: global pool disabled by config: TextDrawSetString is false");
        Test_Check(!TextDrawSetStringForPlayer(textid, npcid, "x %d", 1), "textdraws: global pool disabled by config: TextDrawSetStringForPlayer is false");
        Test_Check(!TextDrawSetPos(textid, 1.0, 2.0), "textdraws: global pool disabled by config: TextDrawSetPos is false");
        Test_Check(!TextDrawSetPreviewModel(textid, 411), "textdraws: global pool disabled by config: TextDrawSetPreviewModel is false");
        Test_Check(!TextDrawSetPreviewRot(textid, 1.0, 2.0, 3.0, 4.0), "textdraws: global pool disabled by config: TextDrawSetPreviewRot is false");
        Test_Check(!TextDrawSetPreviewVehicleColours(textid, 1, 2), "textdraws: global pool disabled by config: TextDrawSetPreviewVehicleColours is false");

        // Getters: false/0, and the output arguments are left alone.
        Test_Check(!IsTextDrawVisibleForPlayer(npcid, textid), "textdraws: global pool disabled by config: IsTextDrawVisibleForPlayer is false");
        new text[8] = "keep";
        Test_Check(!TextDrawGetString(textid, text) && !strcmp(text, "keep"), "textdraws: global pool disabled by config: TextDrawGetString is false and leaves the buffer");
        new Float:a = 7.0, Float:b = 7.0, Float:c = 7.0, Float:d = 7.0;
        Test_Check(!TextDrawGetLetterSize(textid, a, b) && a == 7.0 && b == 7.0, "textdraws: global pool disabled by config: TextDrawGetLetterSize is false");
        Test_Check(!TextDrawGetTextSize(textid, a, b) && a == 7.0 && b == 7.0, "textdraws: global pool disabled by config: TextDrawGetTextSize is false");
        Test_Check(!TextDrawGetPos(textid, a, b) && a == 7.0 && b == 7.0, "textdraws: global pool disabled by config: TextDrawGetPos is false");
        Test_Check(!TextDrawGetPreviewRot(textid, a, b, c, d) && a == 7.0 && d == 7.0, "textdraws: global pool disabled by config: TextDrawGetPreviewRot is false");
        new colour1 = 7, colour2 = 7;
        Test_Check(!TextDrawGetPreviewVehicleColours(textid, colour1, colour2) && colour1 == 7 && colour2 == 7, "textdraws: global pool disabled by config: TextDrawGetPreviewVehicleColours is false");
        // Getter docs only say "returns the <value>"; open.mp returns 0 for no textdraw.
        Test_Check(TextDrawGetColour(textid) == 0, "textdraws: global pool disabled by config: TextDrawGetColour is 0");
        Test_Check(TextDrawGetBoxColour(textid) == 0, "textdraws: global pool disabled by config: TextDrawGetBoxColour is 0");
        Test_Check(TextDrawGetBackgroundColour(textid) == 0, "textdraws: global pool disabled by config: TextDrawGetBackgroundColour is 0");
        Test_Check(TextDrawGetShadow(textid) == 0, "textdraws: global pool disabled by config: TextDrawGetShadow is 0");
        Test_Check(TextDrawGetOutline(textid) == 0, "textdraws: global pool disabled by config: TextDrawGetOutline is 0");
        Test_Check(TextDrawGetFont(textid) == TEXT_DRAW_FONT:0, "textdraws: global pool disabled by config: TextDrawGetFont is 0");
        Test_Check(!TextDrawIsBox(textid), "textdraws: global pool disabled by config: TextDrawIsBox is false");
        Test_Check(!TextDrawIsProportional(textid), "textdraws: global pool disabled by config: TextDrawIsProportional is false");
        Test_Check(!TextDrawIsSelectable(textid), "textdraws: global pool disabled by config: TextDrawIsSelectable is false");
        Test_Check(TextDrawGetAlignment(textid) == TEXT_DRAW_ALIGN:0, "textdraws: global pool disabled by config: TextDrawGetAlignment is 0");
        Test_Check(TextDrawGetPreviewModel(textid) == 0, "textdraws: global pool disabled by config: TextDrawGetPreviewModel is 0");
    }
    // A bad player too (simulated player 0 isn't in the pool, 900 is out of range).
    Test_Check(!TextDrawShowForPlayer(0, Text:0) && !TextDrawShowForPlayer(900, Text:0), "textdraws: global pool disabled by config: TextDrawShowForPlayer is false for a bad player");
    Test_Check(!TextDrawSetStringForPlayer(Text:0, 900, "x"), "textdraws: global pool disabled by config: TextDrawSetStringForPlayer is false for a bad player");
    return 1;
}

// ==============================================================================================================================================================
// Player textdraws on a real (NPC) player
// ==============================================================================================================================================================
static stock TdTest_PlayerNatives(const npcid)
{
    new const PlayerText:textid = CreatePlayerTextDraw(npcid, 10.0, 20.0, "hello %d", 5);
    Test_Check(textid != INVALID_PLAYER_TEXT_DRAW && IsValidPlayerTextDraw(npcid, textid), "textdraws: CreatePlayerTextDraw works for a real player");
    new text[64], Float:a, Float:b, Float:c, Float:d, colour1, colour2;
    Test_Check(PlayerTextDrawGetString(npcid, textid, text) && !strcmp(text, "hello 5"), "textdraws: CreatePlayerTextDraw formats its text");

    // Defaults (the docs don't list them; these are open.mp's).
    Test_Check(PlayerTextDrawGetColour(npcid, textid) == 0xE1E1E1FF, "textdraws: default colour is 0xE1E1E1FF");
    Test_Check(PlayerTextDrawGetBoxColour(npcid, textid) == 0x80808080, "textdraws: default box colour is 0x80808080");
    Test_Check(PlayerTextDrawGetBackgroundColour(npcid, textid) == 0x000000FF, "textdraws: default background colour is 0x000000FF");
    Test_Check(PlayerTextDrawGetShadow(npcid, textid) == 2 && PlayerTextDrawGetOutline(npcid, textid) == 0, "textdraws: default shadow 2, outline 0");
    Test_Check(PlayerTextDrawGetFont(npcid, textid) == TEXT_DRAW_FONT_1, "textdraws: default font 1");
    Test_Check(!PlayerTextDrawIsBox(npcid, textid) && PlayerTextDrawIsProportional(npcid, textid) && !PlayerTextDrawIsSelectable(npcid, textid), "textdraws: default no box, proportional, not selectable");
    // open.mp keeps alignment 0 until it's set (the docs list 1-3 only).
    Test_Check(PlayerTextDrawGetAlignment(npcid, textid) == TEXT_DRAW_ALIGN:0, "textdraws: default alignment is 0");
    Test_Check(PlayerTextDrawGetPreviewModel(npcid, textid) == 0, "textdraws: default preview model 0");
    Test_Check(PlayerTextDrawGetLetterSize(npcid, textid, a, b) && TdTest_Near(a, 0.48) && TdTest_Near(b, 1.12), "textdraws: default letter size 0.48 x 1.12");
    Test_Check(PlayerTextDrawGetTextSize(npcid, textid, a, b) && a == 1280.0 && b == 1280.0, "textdraws: default text size 1280 x 1280");
    Test_Check(PlayerTextDrawGetPos(npcid, textid, a, b) && a == 10.0 && b == 20.0, "textdraws: PlayerTextDrawGetPos gives the created position");
    Test_Check(PlayerTextDrawGetPreviewRot(npcid, textid, a, b, c, d) && a == 0.0 && b == 0.0 && c == 0.0 && d == 1.0, "textdraws: default preview rotation 0, 0, 0, zoom 1");
    Test_Check(PlayerTextDrawGetPreviewVehicleColours(npcid, textid, colour1, colour2) && colour1 == -1 && colour2 == -1, "textdraws: default preview vehicle colours -1, -1");

    // Setters return true and the getters give the value back.
    Test_Check(PlayerTextDrawSetString(npcid, textid, "set %s %d", "to", 7) && PlayerTextDrawGetString(npcid, textid, text) && !strcmp(text, "set to 7"), "textdraws: PlayerTextDrawSetString round trip (formatted)");
    Test_Check(PlayerTextDrawGetString(npcid, textid, text, 4) && !strcmp(text, "set"), "textdraws: PlayerTextDrawGetString stops at stringSize");
    Test_Check(PlayerTextDrawSetPos(npcid, textid, 100.5, 200.25) && PlayerTextDrawGetPos(npcid, textid, a, b) && a == 100.5 && b == 200.25, "textdraws: PlayerTextDrawSetPos round trip");
    Test_Check(PlayerTextDrawLetterSize(npcid, textid, 0.3, 1.5) && PlayerTextDrawGetLetterSize(npcid, textid, a, b) && TdTest_Near(a, 0.3) && TdTest_Near(b, 1.5), "textdraws: PlayerTextDrawLetterSize round trip");
    Test_Check(PlayerTextDrawTextSize(npcid, textid, 50.0, -60.0) && PlayerTextDrawGetTextSize(npcid, textid, a, b) && a == 50.0 && b == -60.0, "textdraws: PlayerTextDrawTextSize round trip");
    for (new alignment = _:TEXT_DRAW_ALIGN_LEFT; alignment <= _:TEXT_DRAW_ALIGN_RIGHT; alignment++)
    {
        Test_Check(PlayerTextDrawAlignment(npcid, textid, TEXT_DRAW_ALIGN:alignment) && PlayerTextDrawGetAlignment(npcid, textid) == TEXT_DRAW_ALIGN:alignment, "textdraws: PlayerTextDrawAlignment round trip (1-3)");
    }
    // Out-of-range values aren't refused: open.mp stores them as they are.
    Test_Check(PlayerTextDrawAlignment(npcid, textid, TEXT_DRAW_ALIGN:7) && PlayerTextDrawGetAlignment(npcid, textid) == TEXT_DRAW_ALIGN:7, "textdraws: PlayerTextDrawAlignment keeps an out-of-range value");
    Test_Check(PlayerTextDrawColour(npcid, textid, 0x11223344) && PlayerTextDrawGetColour(npcid, textid) == 0x11223344, "textdraws: PlayerTextDrawColour round trip");
    Test_Check(PlayerTextDrawBoxColour(npcid, textid, 0x55667788) && PlayerTextDrawGetBoxColour(npcid, textid) == 0x55667788, "textdraws: PlayerTextDrawBoxColour round trip");
    Test_Check(PlayerTextDrawBackgroundColour(npcid, textid, 0x99AABBCC) && PlayerTextDrawGetBackgroundColour(npcid, textid) == 0x99AABBCC, "textdraws: PlayerTextDrawBackgroundColour round trip");
    Test_Check(PlayerTextDrawUseBox(npcid, textid, true) && PlayerTextDrawIsBox(npcid, textid), "textdraws: PlayerTextDrawUseBox on");
    Test_Check(PlayerTextDrawUseBox(npcid, textid, false) && !PlayerTextDrawIsBox(npcid, textid), "textdraws: PlayerTextDrawUseBox off");
    // PlayerTextDrawSetShadow docs: true on success.
    Test_Check(PlayerTextDrawSetShadow(npcid, textid, 5) && PlayerTextDrawGetShadow(npcid, textid) == 5, "textdraws: PlayerTextDrawSetShadow round trip");
    Test_Check(PlayerTextDrawSetOutline(npcid, textid, 3) && PlayerTextDrawGetOutline(npcid, textid) == 3, "textdraws: PlayerTextDrawSetOutline round trip");
    for (new font = _:TEXT_DRAW_FONT_0; font <= _:TEXT_DRAW_FONT_MODEL_PREVIEW; font++)
    {
        Test_Check(PlayerTextDrawFont(npcid, textid, TEXT_DRAW_FONT:font) && PlayerTextDrawGetFont(npcid, textid) == TEXT_DRAW_FONT:font, "textdraws: PlayerTextDrawFont round trip (0-5)");
    }
    Test_Check(PlayerTextDrawFont(npcid, textid, TEXT_DRAW_FONT:9) && PlayerTextDrawGetFont(npcid, textid) == TEXT_DRAW_FONT:9, "textdraws: PlayerTextDrawFont keeps an out-of-range font");
    PlayerTextDrawFont(npcid, textid, TEXT_DRAW_FONT_MODEL_PREVIEW);
    Test_Check(PlayerTextDrawSetProportional(npcid, textid, false) && !PlayerTextDrawIsProportional(npcid, textid), "textdraws: PlayerTextDrawSetProportional round trip");
    Test_Check(PlayerTextDrawSetSelectable(npcid, textid, true) && PlayerTextDrawIsSelectable(npcid, textid), "textdraws: PlayerTextDrawSetSelectable round trip");
    // PlayerTextDrawSetPreviewModel docs: true, even for an invalid model.
    Test_Check(PlayerTextDrawSetPreviewModel(npcid, textid, 411) && PlayerTextDrawGetPreviewModel(npcid, textid) == 411, "textdraws: PlayerTextDrawSetPreviewModel round trip");
    Test_Check(PlayerTextDrawSetPreviewModel(npcid, textid, -5) && PlayerTextDrawGetPreviewModel(npcid, textid) == -5, "textdraws: PlayerTextDrawSetPreviewModel takes an invalid model");
    Test_Check(PlayerTextDrawSetPreviewRot(npcid, textid, 10.0, 20.0, 30.0, 2.5) && PlayerTextDrawGetPreviewRot(npcid, textid, a, b, c, d) && a == 10.0 && b == 20.0 && c == 30.0 && d == 2.5, "textdraws: PlayerTextDrawSetPreviewRot round trip");
    Test_Check(PlayerTextDrawSetPreviewRot(npcid, textid, 1.0, 2.0, 3.0) && PlayerTextDrawGetPreviewRot(npcid, textid, a, b, c, d) && d == 1.0, "textdraws: PlayerTextDrawSetPreviewRot zoom defaults to 1");
    Test_Check(PlayerTextDrawSetPreviewVehicleColours(npcid, textid, 3, 126) && PlayerTextDrawGetPreviewVehicleColours(npcid, textid, colour1, colour2) && colour1 == 3 && colour2 == 126, "textdraws: PlayerTextDrawSetPreviewVehicleColours round trip");

    // Long text: the limits page says 1024 characters; open.mp keeps 799.
    new long_text[1100];
    for (new i; i < 1023; i++) long_text[i] = 'a' + i % 26;
    PlayerTextDrawSetString(npcid, textid, long_text);
    PlayerTextDrawGetString(npcid, textid, long_text);
    Test_Check(strlen(long_text) == 799, "textdraws: player textdraw text is cut at 799 characters");
    if (strlen(long_text) != 1023)
    {
        printf("[TEST] note: PlayerTextDrawGetString gave %d of 1023 characters (limits page: 1024)", strlen(long_text));
    }

    // Shown / hidden.
    Test_Check(!IsPlayerTextDrawVisible(npcid, textid), "textdraws: a new player textdraw isn't shown");
    Test_Check(PlayerTextDrawShow(npcid, textid) && IsPlayerTextDrawVisible(npcid, textid), "textdraws: PlayerTextDrawShow shows it");
    Test_Check(PlayerTextDrawHide(npcid, textid) && !IsPlayerTextDrawVisible(npcid, textid), "textdraws: PlayerTextDrawHide hides it");

    // Selection mode works on a real player only.
    Test_Check(SelectTextDraw(npcid, 0xFF0000FF), "textdraws: SelectTextDraw is true for a real player");
    Test_Check(CancelSelectTextDraw(npcid), "textdraws: CancelSelectTextDraw is true for a real player");
    Test_Check(!SelectTextDraw(0, 0xFF0000FF) && !SelectTextDraw(900, 0xFF0000FF), "textdraws: SelectTextDraw is false for a bad player");
    Test_Check(!CancelSelectTextDraw(0) && !CancelSelectTextDraw(900), "textdraws: CancelSelectTextDraw is false for a bad player");

    Test_Check(PlayerTextDrawDestroy(npcid, textid) && !IsValidPlayerTextDraw(npcid, textid), "textdraws: PlayerTextDrawDestroy destroys it");
    Test_Check(!PlayerTextDrawDestroy(npcid, textid), "textdraws: PlayerTextDrawDestroy is false the second time");

    // Bad IDs and bad players: every native fails, outputs are left alone.
    // MAX_PLAYER_TEXT_DRAWS in the include is 256, but this server's pool is 2304.
    static const PlayerText:bad_ids[] = { INVALID_PLAYER_TEXT_DRAW, PlayerText:-1, PlayerText:256, PlayerText:2303, PlayerText:2304, PlayerText:cellmax };
    static const bad_players[] = { 0, 900, -1 };
    for (new p = -1; p < sizeof(bad_players); p++)
    {
        for (new i; i < sizeof(bad_ids); i++)
        {
            // Every bad ID on the NPC, then ID 0 (and the bad IDs) on bad players.
            new const playerid = p == -1 ? npcid : bad_players[p];
            new PlayerText:id = bad_ids[i];
            if (p != -1 && i == 0)
            {
                id = PlayerText:0;
            }
            Test_Check(!IsValidPlayerTextDraw(playerid, id), "textdraws: IsValidPlayerTextDraw is false for a bad ID or player");
            Test_Check(!PlayerTextDrawDestroy(playerid, id), "textdraws: PlayerTextDrawDestroy is false for a bad ID or player");
            Test_Check(!PlayerTextDrawLetterSize(playerid, id, 1.0, 1.0), "textdraws: PlayerTextDrawLetterSize is false for a bad ID");
            Test_Check(!PlayerTextDrawTextSize(playerid, id, 1.0, 1.0), "textdraws: PlayerTextDrawTextSize is false for a bad ID");
            Test_Check(!PlayerTextDrawAlignment(playerid, id, TEXT_DRAW_ALIGN_LEFT), "textdraws: PlayerTextDrawAlignment is false for a bad ID");
            Test_Check(!PlayerTextDrawColour(playerid, id, 1), "textdraws: PlayerTextDrawColour is false for a bad ID");
            Test_Check(!PlayerTextDrawUseBox(playerid, id, true), "textdraws: PlayerTextDrawUseBox is false for a bad ID");
            Test_Check(!PlayerTextDrawBoxColour(playerid, id, 1), "textdraws: PlayerTextDrawBoxColour is false for a bad ID");
            // PlayerTextDrawSetShadow docs: false when the player-textdraw doesn't exist.
            Test_Check(!PlayerTextDrawSetShadow(playerid, id, 1), "textdraws: PlayerTextDrawSetShadow is false for a bad ID");
            Test_Check(!PlayerTextDrawSetOutline(playerid, id, 1), "textdraws: PlayerTextDrawSetOutline is false for a bad ID");
            Test_Check(!PlayerTextDrawBackgroundColour(playerid, id, 1), "textdraws: PlayerTextDrawBackgroundColour is false for a bad ID");
            Test_Check(!PlayerTextDrawFont(playerid, id, TEXT_DRAW_FONT_1), "textdraws: PlayerTextDrawFont is false for a bad ID");
            Test_Check(!PlayerTextDrawSetProportional(playerid, id, true), "textdraws: PlayerTextDrawSetProportional is false for a bad ID");
            Test_Check(!PlayerTextDrawSetSelectable(playerid, id, true), "textdraws: PlayerTextDrawSetSelectable is false for a bad ID");
            Test_Check(!PlayerTextDrawShow(playerid, id), "textdraws: PlayerTextDrawShow is false for a bad ID");
            Test_Check(!PlayerTextDrawHide(playerid, id), "textdraws: PlayerTextDrawHide is false for a bad ID");
            Test_Check(!PlayerTextDrawSetString(playerid, id, "x %d", 1), "textdraws: PlayerTextDrawSetString is false for a bad ID");
            // PlayerTextDrawSetPreviewModel docs: false when the player or textdraw doesn't exist.
            Test_Check(!PlayerTextDrawSetPreviewModel(playerid, id, 411), "textdraws: PlayerTextDrawSetPreviewModel is false for a bad ID");
            Test_Check(!PlayerTextDrawSetPreviewRot(playerid, id, 1.0, 1.0, 1.0, 1.0), "textdraws: PlayerTextDrawSetPreviewRot is false for a bad ID");
            Test_Check(!PlayerTextDrawSetPreviewVehicleColours(playerid, id, 1, 1), "textdraws: PlayerTextDrawSetPreviewVehicleColours is false for a bad ID");
            Test_Check(!PlayerTextDrawSetPos(playerid, id, 1.0, 1.0), "textdraws: PlayerTextDrawSetPos is false for a bad ID");
            Test_Check(!IsPlayerTextDrawVisible(playerid, id), "textdraws: IsPlayerTextDrawVisible is false for a bad ID");
            text = "keep";
            Test_Check(!PlayerTextDrawGetString(playerid, id, text) && !strcmp(text, "keep"), "textdraws: PlayerTextDrawGetString is false and leaves the buffer for a bad ID");
            a = 7.0; b = 7.0; c = 7.0; d = 7.0; colour1 = 7; colour2 = 7;
            Test_Check(!PlayerTextDrawGetLetterSize(playerid, id, a, b) && a == 7.0 && b == 7.0, "textdraws: PlayerTextDrawGetLetterSize is false for a bad ID");
            Test_Check(!PlayerTextDrawGetTextSize(playerid, id, a, b) && a == 7.0 && b == 7.0, "textdraws: PlayerTextDrawGetTextSize is false for a bad ID");
            Test_Check(!PlayerTextDrawGetPos(playerid, id, a, b) && a == 7.0 && b == 7.0, "textdraws: PlayerTextDrawGetPos is false for a bad ID");
            Test_Check(!PlayerTextDrawGetPreviewRot(playerid, id, a, b, c, d) && a == 7.0 && d == 7.0, "textdraws: PlayerTextDrawGetPreviewRot is false for a bad ID");
            Test_Check(!PlayerTextDrawGetPreviewVehicleColours(playerid, id, colour1, colour2) && colour1 == 7 && colour2 == 7, "textdraws: PlayerTextDrawGetPreviewVehicleColours is false for a bad ID");
            Test_Check(PlayerTextDrawGetColour(playerid, id) == 0 && PlayerTextDrawGetBoxColour(playerid, id) == 0 && PlayerTextDrawGetBackgroundColour(playerid, id) == 0, "textdraws: colour getters are 0 for a bad ID");
            Test_Check(PlayerTextDrawGetShadow(playerid, id) == 0 && PlayerTextDrawGetOutline(playerid, id) == 0 && PlayerTextDrawGetPreviewModel(playerid, id) == 0, "textdraws: shadow/outline/model getters are 0 for a bad ID");
            Test_Check(PlayerTextDrawGetFont(playerid, id) == TEXT_DRAW_FONT:0 && PlayerTextDrawGetAlignment(playerid, id) == TEXT_DRAW_ALIGN:0, "textdraws: font/alignment getters are 0 for a bad ID");
            Test_Check(!PlayerTextDrawIsBox(playerid, id) && !PlayerTextDrawIsProportional(playerid, id) && !PlayerTextDrawIsSelectable(playerid, id), "textdraws: box/proportional/selectable getters are false for a bad ID");
        }
    }

    // CreatePlayerTextDraw for a player who isn't in the pool returns 0 (a
    // valid-looking ID), not INVALID_PLAYER_TEXT_DRAW; nothing is created.
    new const PlayerText:simulated = CreatePlayerTextDraw(0, 1.0, 1.0, "x");
    new const PlayerText:out_of_range = CreatePlayerTextDraw(900, 1.0, 1.0, "x");
    Test_Check(simulated == PlayerText:0 && out_of_range == PlayerText:0, "textdraws: CreatePlayerTextDraw returns 0 for a bad player");
    Test_Check(!IsValidPlayerTextDraw(0, PlayerText:0), "textdraws: ...and creates nothing");

    // The per-player pool: player_limit 2304, then INVALID_PLAYER_TEXT_DRAW.
    new count, PlayerText:last;
    for (; count < 2400; count++)
    {
        last = CreatePlayerTextDraw(npcid, 1.0, 1.0, "x");
        if (last == INVALID_PLAYER_TEXT_DRAW) break;
    }
    Test_Check(count == 2304 && last == INVALID_PLAYER_TEXT_DRAW, "textdraws: the player pool holds 2304, then CreatePlayerTextDraw returns INVALID_PLAYER_TEXT_DRAW");
    Test_Check(IsValidPlayerTextDraw(npcid, PlayerText:2303) && !IsValidPlayerTextDraw(npcid, PlayerText:2304), "textdraws: player textdraw IDs go up to 2303");
    for (new i; i < count; i++)
    {
        PlayerTextDrawDestroy(npcid, PlayerText:i);
    }
    Test_Check(!IsValidPlayerTextDraw(npcid, PlayerText:0) && !IsValidPlayerTextDraw(npcid, PlayerText:2303), "textdraws: the pool is empty again");
    return 1;
}

// ==============================================================================================================================================================
// The module and its commands
// ==============================================================================================================================================================
static stock TdTest_Module(const npcid)
{
    // Bad player IDs never index out of bounds.
    static const bad_players[] = { -1, MAX_PLAYERS, cellmin, cellmax };
    for (new i; i < sizeof(bad_players); i++)
    {
        new const playerid = bad_players[i];
        Test_Check(Td_GetCount(playerid) == 0 && Td_GetSelected(playerid) == INVALID_PLAYER_TEXT_DRAW, "textdraws: bad player has no textdraws");
        Test_Check(Td_GetByIndex(playerid, 0) == INVALID_PLAYER_TEXT_DRAW && Td_FindIndex(playerid, PlayerText:0) == -1, "textdraws: bad player finds nothing");
        Test_Check(Td_Create(playerid, 1.0, 1.0, "x") == INVALID_PLAYER_TEXT_DRAW && !Td_Select(playerid, PlayerText:0), "textdraws: bad player can't create or select");
        Test_Check(!Td_Destroy(playerid, PlayerText:0) && Td_ReleaseAll(playerid) == 0 && !Td_IsMouseOn(playerid), "textdraws: bad player can't destroy");
    }

    // Simulated player 0 isn't in open.mp's pool: creating fails cleanly.
    Test_Check(Td_Create(0, 1.0, 1.0, "x") == INVALID_PLAYER_TEXT_DRAW && Td_GetCount(0) == 0, "textdraws: Td_Create fails for a player who isn't in the pool");
    Test_Command("tdcreate", "hello", 0);
    Test_Check(Td_GetCount(0) == 0, "textdraws: /tdcreate fails cleanly for a simulated player");

    // A real player: /tdcreate, and the text is never used as a format.
    Test_Command("tdcreate", "", npcid);
    Test_Check(Td_GetCount(npcid) == 0, "textdraws: /tdcreate needs a text");
    Test_Command("tdcreate", "hi %s %d ~n~", npcid);
    new const PlayerText:textid = Td_GetSelected(npcid);
    new text[TD_MAX_TEXT], Float:a, Float:b, Float:c, Float:d, colour1, colour2;
    Test_Check(Td_GetCount(npcid) == 1 && Td_IsOwned(npcid, textid) && IsValidPlayerTextDraw(npcid, textid), "textdraws: /tdcreate makes a textdraw and selects it");
    Test_Check(PlayerTextDrawGetString(npcid, textid, text) && !strcmp(text, "hi %s %d ~n~"), "textdraws: /tdcreate shows % signs as they are");
    Test_Check(IsPlayerTextDrawVisible(npcid, textid), "textdraws: /tdcreate shows it");
    PlayerTextDrawGetPos(npcid, textid, a, b);
    Test_Check(a == 320.0 && b == 240.0, "textdraws: /tdcreate puts it in the middle");

    // One command per property.
    Test_Command("tdtext", "new %d text", npcid);
    Test_Check(PlayerTextDrawGetString(npcid, textid, text) && !strcmp(text, "new %d text"), "textdraws: /tdtext sets the text");
    Test_Command("tdpos", "100 200", npcid);
    Test_Check(PlayerTextDrawGetPos(npcid, textid, a, b) && a == 100.0 && b == 200.0, "textdraws: /tdpos moves it");
    Test_Command("tdpos", "700 200", npcid);
    Test_Check(PlayerTextDrawGetPos(npcid, textid, a, b) && a == 100.0, "textdraws: /tdpos refuses x above 640");
    Test_Command("tdlettersize", "0.5 2.0", npcid);
    Test_Check(PlayerTextDrawGetLetterSize(npcid, textid, a, b) && TdTest_Near(a, 0.5) && TdTest_Near(b, 2.0), "textdraws: /tdlettersize sets it");
    Test_Command("tdtextsize", "300 50", npcid);
    Test_Check(PlayerTextDrawGetTextSize(npcid, textid, a, b) && a == 300.0 && b == 50.0, "textdraws: /tdtextsize sets it");
    Test_Command("tdalign", "2", npcid);
    Test_Check(PlayerTextDrawGetAlignment(npcid, textid) == TEXT_DRAW_ALIGN_CENTRE, "textdraws: /tdalign sets it");
    Test_Command("tdalign", "4", npcid);
    Test_Check(PlayerTextDrawGetAlignment(npcid, textid) == TEXT_DRAW_ALIGN_CENTRE, "textdraws: /tdalign refuses 4");
    Test_Command("tdfont", "3", npcid);
    Test_Check(PlayerTextDrawGetFont(npcid, textid) == TEXT_DRAW_FONT_3, "textdraws: /tdfont sets it");
    Test_Command("tdfont", "6", npcid);
    Test_Check(PlayerTextDrawGetFont(npcid, textid) == TEXT_DRAW_FONT_3, "textdraws: /tdfont refuses 6");
    Test_Command("tdcolour", "FF0000FF", npcid);
    Test_Check(PlayerTextDrawGetColour(npcid, textid) == 0xFF0000FF, "textdraws: /tdcolour sets it");
    Test_Command("tdbgcolour", "00FF00FF", npcid);
    Test_Check(PlayerTextDrawGetBackgroundColour(npcid, textid) == 0x00FF00FF, "textdraws: /tdbgcolour sets it");
    Test_Command("tdbox", "1", npcid);
    Test_Check(PlayerTextDrawIsBox(npcid, textid), "textdraws: /tdbox 1 turns the box on");
    Test_Command("tdbox", "2", npcid);
    Test_Check(PlayerTextDrawIsBox(npcid, textid), "textdraws: /tdbox refuses 2");
    Test_Command("tdboxcolour", "0000FF80", npcid);
    Test_Check(PlayerTextDrawGetBoxColour(npcid, textid) == 0x0000FF80, "textdraws: /tdboxcolour sets it");
    Test_Command("tdshadow", "4", npcid);
    Test_Check(PlayerTextDrawGetShadow(npcid, textid) == 4, "textdraws: /tdshadow sets it");
    Test_Command("tdoutline", "11", npcid);
    Test_Check(PlayerTextDrawGetOutline(npcid, textid) == 0, "textdraws: /tdoutline refuses 11");
    Test_Command("tdoutline", "2", npcid);
    Test_Check(PlayerTextDrawGetOutline(npcid, textid) == 2, "textdraws: /tdoutline sets it");
    Test_Command("tdproportional", "0", npcid);
    Test_Check(!PlayerTextDrawIsProportional(npcid, textid), "textdraws: /tdproportional sets it");
    Test_Command("tdselectable", "1", npcid);
    Test_Check(PlayerTextDrawIsSelectable(npcid, textid), "textdraws: /tdselectable sets it");
    Test_Command("tdmodel", "411", npcid);
    Test_Check(PlayerTextDrawGetPreviewModel(npcid, textid) == 411, "textdraws: /tdmodel sets it");
    Test_Command("tdrot", "10 20 30", npcid);
    Test_Check(PlayerTextDrawGetPreviewRot(npcid, textid, a, b, c, d) && a == 10.0 && b == 20.0 && c == 30.0 && d == 1.0, "textdraws: /tdrot sets it (zoom 1 by default)");
    Test_Command("tdrot", "10 20 30 0.0", npcid);
    Test_Check(PlayerTextDrawGetPreviewRot(npcid, textid, a, b, c, d) && d == 1.0, "textdraws: /tdrot refuses zoom 0");
    Test_Command("tdvehcol", "1 2", npcid);
    Test_Check(PlayerTextDrawGetPreviewVehicleColours(npcid, textid, colour1, colour2) && colour1 == 1 && colour2 == 2, "textdraws: /tdvehcol sets it");
    Test_Check(IsPlayerTextDrawVisible(npcid, textid), "textdraws: it's still shown after the changes");

    // Show, hide, mouse.
    Test_Command("tdhide", "", npcid);
    Test_Check(!IsPlayerTextDrawVisible(npcid, textid), "textdraws: /tdhide hides it");
    Test_Command("tdcolour", "FFFFFFFF", npcid);
    Test_Check(!IsPlayerTextDrawVisible(npcid, textid), "textdraws: changes don't show a hidden textdraw");
    Test_Command("tdshow", "", npcid);
    Test_Check(IsPlayerTextDrawVisible(npcid, textid), "textdraws: /tdshow shows it");
    Test_Command("tdmouse", "", npcid);
    Test_Check(Td_IsMouseOn(npcid), "textdraws: /tdmouse turns the cursor on");
    pawn_call_public("OnPlayerClickTextDraw", "dd", npcid, _:INVALID_TEXT_DRAW);
    Test_Check(!Td_IsMouseOn(npcid), "textdraws: ESC (OnPlayerClickTextDraw with INVALID_TEXT_DRAW) turns it off");
    Test_Command("tdmouse", "00FF00FF", npcid);
    Test_Command("tdmouseoff", "", npcid);
    Test_Check(!Td_IsMouseOn(npcid), "textdraws: /tdmouseoff turns it off");
    Test_Command("tdmouse", "", 0);
    Test_Check(!Td_IsMouseOn(0), "textdraws: /tdmouse fails for a simulated player");

    // A second one, select, destroy.
    Test_Command("tdcreate", "second", npcid);
    new const PlayerText:second = Td_GetSelected(npcid);
    Test_Check(Td_GetCount(npcid) == 2 && second != textid, "textdraws: a second /tdcreate selects the new one");
    new id_text[12];
    valstr(id_text, _:textid);
    Test_Command("tdselect", id_text, npcid);
    Test_Check(Td_GetSelected(npcid) == textid, "textdraws: /tdselect picks one");
    Test_Command("tdselect", "2303", npcid);
    Test_Command("tdselect", "-1", npcid);
    Test_Check(Td_GetSelected(npcid) == textid, "textdraws: /tdselect refuses textdraws that aren't yours");
    Test_Command("tdlist", "", npcid);
    Test_Command("tdinfo", "", npcid);
    Test_Command("tddestroy", "", npcid);
    Test_Check(!IsValidPlayerTextDraw(npcid, textid) && Td_GetCount(npcid) == 1 && Td_GetSelected(npcid) == second, "textdraws: /tddestroy destroys it and selects the other");
    Test_Command("tdcleanup", "", npcid);
    Test_Check(!IsValidPlayerTextDraw(npcid, second) && Td_GetCount(npcid) == 0 && Td_GetSelected(npcid) == INVALID_PLAYER_TEXT_DRAW, "textdraws: /tdcleanup destroys the rest");
    Test_Command("tdinfo", "", npcid);
    Test_Command("tddestroy", "", npcid);

    // Capped per player.
    for (new i; i < TD_MAX_PER_PLAYER; i++)
    {
        Td_Create(npcid, 1.0, 1.0, "x");
    }
    Test_Check(Td_GetCount(npcid) == TD_MAX_PER_PLAYER, "textdraws: a player can make TD_MAX_PER_PLAYER");
    Test_Command("tdcreate", "one too many", npcid);
    Test_Check(Td_GetCount(npcid) == TD_MAX_PER_PLAYER && Td_Create(npcid, 1.0, 1.0, "x") == INVALID_PLAYER_TEXT_DRAW, "textdraws: ...and no more");
    new const PlayerText:first = Td_GetByIndex(npcid, 0);

    // /cleanup and leaving destroy them.
    pawn_call_public("OnPlaygroundCleanup", "d", npcid);
    Test_Check(Td_GetCount(npcid) == 0 && !IsValidPlayerTextDraw(npcid, first), "textdraws: /cleanup destroys every textdraw the player made");
    Td_Create(npcid, 1.0, 1.0, "x");
    new const PlayerText:last = Td_GetSelected(npcid);
    pawn_call_public("OnPlayerDisconnect", "dd", npcid, 1);
    Test_Check(Td_GetCount(npcid) == 0 && !IsValidPlayerTextDraw(npcid, last), "textdraws: leaving destroys them");

    // Fuzz: every command with garbage input, with and without a textdraw.
    for (new i; i < sizeof(TdTest_Commands); i++)
    {
        if (strcmp(TdTest_Commands[i], "tdhelp"))
        {
            if (Td_GetCount(npcid) == 0)
            {
                Td_Create(npcid, 320.0, 240.0, "fuzz");
            }
            Test_FuzzCommand(TdTest_Commands[i], 20, npcid);
        }
        Test_FuzzCommand(TdTest_Commands[i], 10, 0);
    }
    Test_Check(Td_GetCount(npcid) <= TD_MAX_PER_PLAYER && Td_GetCount(0) == 0, "textdraws: fuzzing stays inside the limits");
    Td_ReleaseAll(npcid);
    return 1;
}

#include <pp_hooks>
hook OnTestBench()
{
    for (new i; i < sizeof(TdTest_Commands); i++)
    {
        Test_CheckCommand(TdTest_Commands[i], ADMIN_LEVEL_NONE);
    }

    new const npcid = NPC_Create("TdTestNPC");
    Test_Check(NPC_IsValid(npcid), "textdraws: test NPC created");
    if (!NPC_IsValid(npcid))
    {
        return 0;
    }
    NPC_Spawn(npcid);

    TdTest_GlobalPoolDisabled(npcid);
    TdTest_PlayerNatives(npcid);
    TdTest_Module(npcid);

    NPC_Destroy(npcid);
    return 0;
}
