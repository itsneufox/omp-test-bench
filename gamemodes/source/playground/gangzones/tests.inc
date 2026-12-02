/*
    !        neufox's OMP Test Bench: Gangzones Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every gang zone native against its open.mp docs page,
             then every /gz command. Showing a zone and IsPlayerInGangZone
             need a real player, so the tests make one NPC. Being inside a
             zone is only noticed on the NPC's next update, so that part
             waits (200 ms in all) in GzTest_Run.
*/
static const GzTest_Commands[][] = {
    "gzhelp", "gzcreate", "pgzcreate", "gzlist", "gzselect", "gzinfo", "gzshow", "gzhide", "gzflash",
    "gzstopflash", "gzcheck", "gzshowall", "gzhideall", "gzflashall", "gzstopflashall", "gzdestroy", "gzcleanup"
};

// ==============================================================================================================================================================
// Global zones
// ==============================================================================================================================================================
static stock GzTest_GlobalNatives(const npcid)
{
    new Float:a, Float:b, Float:c, Float:d;
    new const zoneid = GangZoneCreate(100.0, 200.0, 300.0, 400.0);
    Test_Check(zoneid != INVALID_GANG_ZONE && IsValidGangZone(zoneid), "gangzones: GangZoneCreate returns a valid zone");
    // GangZoneGetPos docs: always true.
    Test_Check(GangZoneGetPos(zoneid, a, b, c, d) && a == 100.0 && b == 200.0 && c == 300.0 && d == 400.0, "gangzones: GangZoneGetPos round trip");
    // GangZoneCreate docs: parameters in the wrong order give "glitchy behavior".
    // open.mp sorts them, so min and max come back in order.
    new const swapped = GangZoneCreate(300.0, 400.0, 100.0, 200.0);
    Test_Check(GangZoneGetPos(swapped, a, b, c, d) && a == 100.0 && b == 200.0 && c == 300.0 && d == 400.0, "gangzones: GangZoneCreate sorts swapped corners");
    Test_Check(GangZoneDestroy(swapped), "gangzones: GangZoneDestroy is true (1)");

    // Not shown yet: GangZoneGetColourForPlayer docs: 0 when it isn't shown.
    Test_Check(!IsGangZoneVisibleForPlayer(npcid, zoneid) && GangZoneGetColourForPlayer(npcid, zoneid) == 0, "gangzones: a new zone isn't shown, colour 0");
    Test_Check(!IsGangZoneFlashingForPlayer(npcid, zoneid) && GangZoneGetFlashColourForPlayer(npcid, zoneid) == 0, "gangzones: a new zone isn't flashing, flash colour 0");

    // GangZoneShowForPlayer docs: 1 if it was shown.
    Test_Check(GangZoneShowForPlayer(npcid, zoneid, 0xFF000080), "gangzones: GangZoneShowForPlayer is true");
    Test_Check(IsGangZoneVisibleForPlayer(npcid, zoneid) && GangZoneGetColourForPlayer(npcid, zoneid) == 0xFF000080, "gangzones: ...shown, in its colour");
    Test_Check(GangZoneShowForPlayer(npcid, zoneid, 0x00FF0080) && GangZoneGetColourForPlayer(npcid, zoneid) == 0x00FF0080, "gangzones: showing again changes the colour");
    Test_Check(GangZoneFlashForPlayer(npcid, zoneid, 0x0000FFFF), "gangzones: GangZoneFlashForPlayer is true");
    Test_Check(IsGangZoneFlashingForPlayer(npcid, zoneid) && GangZoneGetFlashColourForPlayer(npcid, zoneid) == 0x0000FFFF, "gangzones: ...flashing, in its flash colour");
    Test_Check(GangZoneStopFlashForPlayer(npcid, zoneid) && !IsGangZoneFlashingForPlayer(npcid, zoneid), "gangzones: GangZoneStopFlashForPlayer stops it");
    Test_Check(GangZoneGetFlashColourForPlayer(npcid, zoneid) == 0, "gangzones: flash colour is 0 once it stops");
    // GangZoneStopFlashForAll docs: success even if it wasn't flashing.
    Test_Check(GangZoneFlashForAll(zoneid, 0x123456FF) && GangZoneGetFlashColourForPlayer(npcid, zoneid) == 0x123456FF, "gangzones: GangZoneFlashForAll reaches the NPC");
    Test_Check(GangZoneStopFlashForAll(zoneid) && !IsGangZoneFlashingForPlayer(npcid, zoneid), "gangzones: GangZoneStopFlashForAll stops it");
    Test_Check(GangZoneStopFlashForAll(zoneid), "gangzones: GangZoneStopFlashForAll is true when it isn't flashing");
    Test_Check(GangZoneHideForPlayer(npcid, zoneid) && !IsGangZoneVisibleForPlayer(npcid, zoneid), "gangzones: GangZoneHideForPlayer hides it");
    Test_Check(GangZoneGetColourForPlayer(npcid, zoneid) == 0, "gangzones: colour is 0 once hidden");
    Test_Check(GangZoneHideForPlayer(npcid, zoneid), "gangzones: GangZoneHideForPlayer is true when it's already hidden");
    // GangZoneShowForAll docs: 1 on success.
    Test_Check(GangZoneShowForAll(zoneid, 0x11223344) && GangZoneGetColourForPlayer(npcid, zoneid) == 0x11223344, "gangzones: GangZoneShowForAll reaches the NPC");
    Test_Check(GangZoneHideForAll(zoneid) && !IsGangZoneVisibleForPlayer(npcid, zoneid), "gangzones: GangZoneHideForAll hides it");
    // Flashing a hidden zone is accepted and reported as flashing.
    Test_Check(GangZoneFlashForPlayer(npcid, zoneid, 0x0000FFFF) && IsGangZoneFlashingForPlayer(npcid, zoneid), "gangzones: a hidden zone can be set flashing");
    GangZoneStopFlashForPlayer(npcid, zoneid);

    // GangZoneShowForPlayer docs: 0 when it doesn't exist (bad player too).
    Test_Check(!GangZoneShowForPlayer(0, zoneid, 1) && !GangZoneShowForPlayer(900, zoneid, 1) && !GangZoneShowForPlayer(-1, zoneid, 1), "gangzones: GangZoneShowForPlayer is false for a bad player");
    Test_Check(!GangZoneHideForPlayer(0, zoneid) && !GangZoneFlashForPlayer(0, zoneid, 1) && !GangZoneStopFlashForPlayer(0, zoneid), "gangzones: per-player natives are false for a simulated player");
    Test_Check(!IsGangZoneVisibleForPlayer(0, zoneid) && GangZoneGetColourForPlayer(0, zoneid) == 0 && !IsPlayerInGangZone(0, zoneid), "gangzones: getters are false/0 for a simulated player");

    // UseGangZoneCheck docs: 1 on success, 0 if the zone doesn't exist.
    Test_Check(UseGangZoneCheck(zoneid, true) && UseGangZoneCheck(zoneid, false), "gangzones: UseGangZoneCheck is true");

    Test_Check(GangZoneDestroy(zoneid) && !IsValidGangZone(zoneid), "gangzones: GangZoneDestroy destroys it");
    // GangZoneDestroy docs: 0 when the zone doesn't exist.
    Test_Check(!GangZoneDestroy(zoneid), "gangzones: GangZoneDestroy is false the second time");

    static const bad_ids[] = { INVALID_GANG_ZONE, MAX_GANG_ZONES, cellmin, cellmax };
    for (new i; i < sizeof(bad_ids); i++)
    {
        new const bad = bad_ids[i];
        Test_Check(!IsValidGangZone(bad) && !GangZoneDestroy(bad), "gangzones: IsValidGangZone / GangZoneDestroy are false for a bad zone");
        Test_Check(!GangZoneShowForPlayer(npcid, bad, 1) && !GangZoneShowForAll(bad, 1), "gangzones: Show natives are 0 for a bad zone");
        // Hide/Flash/StopFlash docs say "no specific values"; GangZoneStopFlashForAll docs: 0.
        Test_Check(!GangZoneHideForPlayer(npcid, bad) && !GangZoneHideForAll(bad), "gangzones: Hide natives are false for a bad zone");
        Test_Check(!GangZoneFlashForPlayer(npcid, bad, 1) && !GangZoneFlashForAll(bad, 1), "gangzones: Flash natives are false for a bad zone");
        Test_Check(!GangZoneStopFlashForPlayer(npcid, bad) && !GangZoneStopFlashForAll(bad), "gangzones: StopFlash natives are false for a bad zone");
        Test_Check(!IsPlayerInGangZone(npcid, bad) && !IsGangZoneVisibleForPlayer(npcid, bad) && !IsGangZoneFlashingForPlayer(npcid, bad), "gangzones: Is... natives are false for a bad zone");
        Test_Check(GangZoneGetColourForPlayer(npcid, bad) == 0 && GangZoneGetFlashColourForPlayer(npcid, bad) == 0, "gangzones: colour getters are 0 for a bad zone");
        Test_Check(!UseGangZoneCheck(bad, true), "gangzones: UseGangZoneCheck is 0 for a bad zone");
        // GangZoneGetPos docs: always true. open.mp returns false for a bad zone.
        a = 7.0; d = 7.0;
        Test_Check(!GangZoneGetPos(bad, a, b, c, d) && a == 7.0 && d == 7.0, "gangzones: GangZoneGetPos is false for a bad zone");
    }

    // GangZoneCreate docs: 1024 zones, -1 when not created.
    new made[MAX_GANG_ZONES + 10], count;
    for (; count < sizeof(made); count++)
    {
        made[count] = GangZoneCreate(0.0, 0.0, 10.0, 10.0);
        if (made[count] == INVALID_GANG_ZONE) break;
    }
    Test_Check(count == MAX_GANG_ZONES && made[count] == -1, "gangzones: the server holds 1024 zones, then GangZoneCreate returns -1");
    for (new i; i < count; i++)
    {
        GangZoneDestroy(made[i]);
    }
    return 1;
}

// ==============================================================================================================================================================
// Player zones
// ==============================================================================================================================================================
static stock GzTest_PlayerNatives(const npcid)
{
    new Float:a, Float:b, Float:c, Float:d;
    new const zoneid = CreatePlayerGangZone(npcid, 10.0, 20.0, 30.0, 40.0);
    Test_Check(zoneid != INVALID_GANG_ZONE && IsValidPlayerGangZone(npcid, zoneid), "gangzones: CreatePlayerGangZone returns a valid zone");
    // PlayerGangZoneGetPos docs: always true.
    Test_Check(PlayerGangZoneGetPos(npcid, zoneid, a, b, c, d) && a == 10.0 && b == 20.0 && c == 30.0 && d == 40.0, "gangzones: PlayerGangZoneGetPos round trip");
    Test_Check(!IsPlayerGangZoneVisible(npcid, zoneid) && PlayerGangZoneGetColour(npcid, zoneid) == 0, "gangzones: a new player zone isn't shown, colour 0");
    // PlayerGangZoneShow/Hide/Flash/StopFlash docs: 1, even if it already was.
    Test_Check(PlayerGangZoneShow(npcid, zoneid, 0xAABBCCDD) && IsPlayerGangZoneVisible(npcid, zoneid) && PlayerGangZoneGetColour(npcid, zoneid) == 0xAABBCCDD, "gangzones: PlayerGangZoneShow round trip");
    Test_Check(PlayerGangZoneShow(npcid, zoneid, 0x11111111) && PlayerGangZoneGetColour(npcid, zoneid) == 0x11111111, "gangzones: PlayerGangZoneShow again changes the colour");
    Test_Check(PlayerGangZoneFlash(npcid, zoneid, 0x12345678) && IsPlayerGangZoneFlashing(npcid, zoneid) && PlayerGangZoneGetFlashColour(npcid, zoneid) == 0x12345678, "gangzones: PlayerGangZoneFlash round trip");
    Test_Check(PlayerGangZoneFlash(npcid, zoneid, 0x12345678), "gangzones: PlayerGangZoneFlash is true when it's already flashing");
    Test_Check(PlayerGangZoneStopFlash(npcid, zoneid) && !IsPlayerGangZoneFlashing(npcid, zoneid) && PlayerGangZoneGetFlashColour(npcid, zoneid) == 0, "gangzones: PlayerGangZoneStopFlash stops it");
    Test_Check(PlayerGangZoneStopFlash(npcid, zoneid), "gangzones: PlayerGangZoneStopFlash is true when it isn't flashing");
    Test_Check(PlayerGangZoneHide(npcid, zoneid) && !IsPlayerGangZoneVisible(npcid, zoneid) && PlayerGangZoneGetColour(npcid, zoneid) == 0, "gangzones: PlayerGangZoneHide hides it");
    Test_Check(PlayerGangZoneHide(npcid, zoneid), "gangzones: PlayerGangZoneHide is true when it's already hidden");
    Test_Check(UsePlayerGangZoneCheck(npcid, zoneid, true) && UsePlayerGangZoneCheck(npcid, zoneid, false), "gangzones: UsePlayerGangZoneCheck is true");
    // PlayerGangZoneDestroy docs: 1 on success, 0 if it doesn't exist.
    Test_Check(PlayerGangZoneDestroy(npcid, zoneid) && !IsValidPlayerGangZone(npcid, zoneid), "gangzones: PlayerGangZoneDestroy destroys it");
    Test_Check(!PlayerGangZoneDestroy(npcid, zoneid), "gangzones: PlayerGangZoneDestroy is false the second time");

    // Bad zones (on the NPC) and bad players (zone 0): every native fails.
    static const bad_ids[] = { INVALID_GANG_ZONE, MAX_GANG_ZONES, cellmax };
    static const bad_players[] = { 0, 900, -1 };
    for (new p = -1; p < sizeof(bad_players); p++)
    {
        for (new i; i < sizeof(bad_ids); i++)
        {
            new const playerid = p == -1 ? npcid : bad_players[p];
            new bad = bad_ids[i];
            if (p != -1 && i == 0)
            {
                bad = 0;
            }
            Test_Check(!IsValidPlayerGangZone(playerid, bad) && !PlayerGangZoneDestroy(playerid, bad), "gangzones: IsValidPlayerGangZone / PlayerGangZoneDestroy are false for a bad zone");
            Test_Check(!PlayerGangZoneShow(playerid, bad, 1) && !PlayerGangZoneHide(playerid, bad), "gangzones: PlayerGangZoneShow / Hide are 0 for a bad zone");
            Test_Check(!PlayerGangZoneFlash(playerid, bad, 1) && !PlayerGangZoneStopFlash(playerid, bad), "gangzones: PlayerGangZoneFlash / StopFlash are 0 for a bad zone");
            Test_Check(!IsPlayerInPlayerGangZone(playerid, bad) && !IsPlayerGangZoneVisible(playerid, bad) && !IsPlayerGangZoneFlashing(playerid, bad), "gangzones: player zone Is... natives are false for a bad zone");
            Test_Check(PlayerGangZoneGetColour(playerid, bad) == 0 && PlayerGangZoneGetFlashColour(playerid, bad) == 0, "gangzones: player zone colour getters are 0 for a bad zone");
            Test_Check(!UsePlayerGangZoneCheck(playerid, bad, true), "gangzones: UsePlayerGangZoneCheck is false for a bad zone");
            // PlayerGangZoneGetPos docs: always true. open.mp returns false for a bad zone.
            a = 7.0; d = 7.0;
            Test_Check(!PlayerGangZoneGetPos(playerid, bad, a, b, c, d) && a == 7.0 && d == 7.0, "gangzones: PlayerGangZoneGetPos is false for a bad zone");
        }
    }

    // CreatePlayerGangZone docs: -1 if not created. For a player who isn't in
    // the pool it returns 0 instead (and creates nothing).
    Test_Check(CreatePlayerGangZone(0, 1.0, 1.0, 2.0, 2.0) == 0 && CreatePlayerGangZone(900, 1.0, 1.0, 2.0, 2.0) == 0, "gangzones: CreatePlayerGangZone returns 0 for a bad player");
    Test_Check(!IsValidPlayerGangZone(0, 0), "gangzones: ...and creates nothing");

    // 1024 per player, then -1.
    new count;
    for (; count < MAX_GANG_ZONES + 10; count++)
    {
        if (CreatePlayerGangZone(npcid, 0.0, 0.0, 10.0, 10.0) == INVALID_GANG_ZONE) break;
    }
    Test_Check(count == MAX_GANG_ZONES, "gangzones: a player holds 1024 player zones, then CreatePlayerGangZone returns -1");
    for (new i; i < count; i++)
    {
        PlayerGangZoneDestroy(npcid, i);
    }
    Test_Check(!IsValidPlayerGangZone(npcid, 0) && !IsValidPlayerGangZone(npcid, MAX_GANG_ZONES - 1), "gangzones: the player pool is empty again");
    return 1;
}

// ==============================================================================================================================================================
// The module and its commands
// ==============================================================================================================================================================
static stock GzTest_Module(const npcid)
{
    static const bad_players[] = { -1, MAX_PLAYERS, cellmin, cellmax };
    for (new i; i < sizeof(bad_players); i++)
    {
        new const playerid = bad_players[i];
        Test_Check(Gz_GetSelectedKind(playerid) == GZ_KIND_NONE && Gz_GetSelectedId(playerid) == INVALID_GANG_ZONE, "gangzones: bad player has no zone");
        Test_Check(Gz_GetGlobalCount(playerid) == 0 && Gz_GetPlayerZoneCount(playerid) == 0 && Gz_GetPlayerZone(playerid, 0) == INVALID_GANG_ZONE, "gangzones: bad player counts nothing");
        Test_Check(Gz_Create(playerid, GZ_KIND_GLOBAL, 0.0, 0.0, 1.0, 1.0) == INVALID_GANG_ZONE && !Gz_Select(playerid, GZ_KIND_GLOBAL, 0), "gangzones: bad player can't create or select");
        Test_Check(!Gz_Destroy(playerid, GZ_KIND_PLAYER, 0) && Gz_ReleaseAll(playerid) == 0, "gangzones: bad player can't destroy");
    }
    static const bad_zones[] = { -1, MAX_GANG_ZONES, cellmin, cellmax };
    for (new i; i < sizeof(bad_zones); i++)
    {
        Test_Check(Gz_GetOwner(bad_zones[i]) == INVALID_PLAYER_ID, "gangzones: bad zone has no owner");
    }
    Test_Check(Gz_Create(npcid, 99, 0.0, 0.0, 1.0, 1.0) == INVALID_GANG_ZONE, "gangzones: Gz_Create refuses an unknown kind");

    // A global zone around the NPC (GetPlayerPos says 1642, -2335 in the tests).
    Test_Command("gzcreate", "5", npcid);
    Test_Command("gzcreate", "5000", npcid);
    Test_Check(Gz_GetGlobalCount(npcid) == 0, "gangzones: /gzcreate refuses sizes outside 10-2000");
    Test_Command("gzcreate", "200", npcid);
    new const zoneid = Gz_GetSelectedId(npcid);
    new Float:a, Float:b, Float:c, Float:d;
    Test_Check(Gz_GetSelectedKind(npcid) == GZ_KIND_GLOBAL && IsValidGangZone(zoneid) && Gz_GetOwner(zoneid) == npcid, "gangzones: /gzcreate makes and selects a global zone");
    Test_Check(GangZoneGetPos(zoneid, a, b, c, d) && a == 1542.0 && b == -2435.0 && c == 1742.0 && d == -2235.0, "gangzones: /gzcreate centres it on the player");
    Test_Check(IsGangZoneVisibleForPlayer(npcid, zoneid) && GangZoneGetColourForPlayer(npcid, zoneid) == GZ_DEFAULT_COLOUR, "gangzones: /gzcreate shows it to the player");
    Test_Command("gzshow", "00FF00AA", npcid);
    Test_Check(GangZoneGetColourForPlayer(npcid, zoneid) == 0x00FF00AA, "gangzones: /gzshow sets the colour");
    Test_Command("gzflash", "0000FFFF", npcid);
    Test_Check(IsGangZoneFlashingForPlayer(npcid, zoneid) && GangZoneGetFlashColourForPlayer(npcid, zoneid) == 0x0000FFFF, "gangzones: /gzflash flashes it");
    Test_Command("gzstopflash", "", npcid);
    Test_Check(!IsGangZoneFlashingForPlayer(npcid, zoneid), "gangzones: /gzstopflash stops it");
    Test_Command("gzflashall", "FFFF00FF", npcid);
    Test_Check(GangZoneGetFlashColourForPlayer(npcid, zoneid) == 0xFFFF00FF, "gangzones: /gzflashall flashes it for everyone");
    Test_Command("gzstopflashall", "", npcid);
    Test_Check(!IsGangZoneFlashingForPlayer(npcid, zoneid), "gangzones: /gzstopflashall stops it for everyone");
    Test_Command("gzhide", "", npcid);
    Test_Check(!IsGangZoneVisibleForPlayer(npcid, zoneid), "gangzones: /gzhide hides it");
    Test_Command("gzshowall", "", npcid);
    Test_Check(GangZoneGetColourForPlayer(npcid, zoneid) == GZ_DEFAULT_COLOUR, "gangzones: /gzshowall shows it to everyone in the default colour");
    Test_Command("gzhideall", "", npcid);
    Test_Check(!IsGangZoneVisibleForPlayer(npcid, zoneid), "gangzones: /gzhideall hides it for everyone");
    Test_Command("gzcheck", "2", npcid);
    Test_Command("gzcheck", "1", npcid);
    Test_Command("gzinfo", "", npcid);

    // A player zone: the "all" commands refuse it.
    Test_Command("pgzcreate", "", npcid);
    new const player_zone = Gz_GetSelectedId(npcid);
    Test_Check(Gz_GetSelectedKind(npcid) == GZ_KIND_PLAYER && IsValidPlayerGangZone(npcid, player_zone) && Gz_IsOwned(npcid, GZ_KIND_PLAYER, player_zone), "gangzones: /pgzcreate makes and selects a player zone");
    Test_Check(PlayerGangZoneGetPos(npcid, player_zone, a, b, c, d) && a == 1592.0 && c == 1692.0, "gangzones: /pgzcreate uses the default size (100)");
    Test_Check(IsPlayerGangZoneVisible(npcid, player_zone) && PlayerGangZoneGetColour(npcid, player_zone) == GZ_DEFAULT_COLOUR, "gangzones: /pgzcreate shows it");
    Test_Command("gzflash", "", npcid);
    Test_Check(IsPlayerGangZoneFlashing(npcid, player_zone), "gangzones: /gzflash works on a player zone");
    Test_Command("gzstopflash", "", npcid);
    Test_Command("gzhide", "", npcid);
    Test_Check(!IsPlayerGangZoneVisible(npcid, player_zone), "gangzones: /gzhide works on a player zone");
    Test_Command("gzshow", "", npcid);
    Test_Check(IsPlayerGangZoneVisible(npcid, player_zone), "gangzones: /gzshow works on a player zone");
    Test_Command("gzhideall", "", npcid);
    Test_Check(IsPlayerGangZoneVisible(npcid, player_zone), "gangzones: /gzhideall refuses a player zone");
    Test_Command("gzcheck", "1", npcid);
    Test_Command("gzinfo", "", npcid);
    Test_Command("gzlist", "", npcid);

    // Selecting.
    new id_text[16];
    format(id_text, sizeof(id_text), "g %d", zoneid);
    Test_Command("gzselect", id_text, npcid);
    Test_Check(Gz_GetSelectedKind(npcid) == GZ_KIND_GLOBAL && Gz_GetSelectedId(npcid) == zoneid, "gangzones: /gzselect g picks a global zone");
    Test_Command("gzselect", id_text, 0);
    Test_Check(Gz_GetSelectedKind(0) == GZ_KIND_NONE, "gangzones: /gzselect refuses someone else's zone");
    Test_Command("gzselect", "x 1", npcid);
    Test_Command("gzselect", "p 1023", npcid);
    Test_Check(Gz_GetSelectedId(npcid) == zoneid, "gangzones: /gzselect refuses bad input");

    // Simulated players can make global zones (not player zones).
    Test_Command("gzcreate", "", 0);
    Test_Check(Gz_GetGlobalCount(0) == 1 && Gz_GetSelectedKind(0) == GZ_KIND_GLOBAL, "gangzones: /gzcreate works for a simulated player");
    Test_Command("pgzcreate", "", 0);
    Test_Check(Gz_GetPlayerZoneCount(0) == 0, "gangzones: /pgzcreate fails cleanly for a simulated player");

    // Caps.
    for (new i; i < GZ_MAX_GLOBAL_PER_PLAYER + 2; i++)
    {
        Test_Command("gzcreate", "", npcid);
    }
    for (new i; i < GZ_MAX_PLAYER_ZONES + 2; i++)
    {
        Test_Command("pgzcreate", "", npcid);
    }
    Test_Check(Gz_GetGlobalCount(npcid) == GZ_MAX_GLOBAL_PER_PLAYER && Gz_GetPlayerZoneCount(npcid) == GZ_MAX_PLAYER_ZONES, "gangzones: zones are capped per player");
    new const total_before = Gz_GetGlobalTotal();
    for (new playerid = 1; playerid <= GZ_MAX_GLOBAL_TOTAL / GZ_MAX_GLOBAL_PER_PLAYER + 1; playerid++)
    {
        for (new i; i < GZ_MAX_GLOBAL_PER_PLAYER; i++)
        {
            Gz_Create(playerid, GZ_KIND_GLOBAL, 0.0, 0.0, 1.0, 1.0);
        }
    }
    Test_Check(total_before < GZ_MAX_GLOBAL_TOTAL && Gz_GetGlobalTotal() == GZ_MAX_GLOBAL_TOTAL, "gangzones: the playground holds GZ_MAX_GLOBAL_TOTAL global zones");
    Test_Command("gzcreate", "", 0);
    Test_Check(Gz_GetGlobalCount(0) == 1, "gangzones: /gzcreate refuses when the playground is full");
    for (new playerid = 1; playerid <= GZ_MAX_GLOBAL_TOTAL / GZ_MAX_GLOBAL_PER_PLAYER + 1; playerid++)
    {
        Gz_ReleaseAll(playerid);
    }

    // Destroy, /cleanup, leaving.
    Test_Command("gzselect", id_text, npcid);
    Test_Command("gzdestroy", "", npcid);
    Test_Check(!IsValidGangZone(zoneid) && Gz_GetOwner(zoneid) == INVALID_PLAYER_ID, "gangzones: /gzdestroy destroys the selected zone");
    Test_Check(Gz_GetSelectedKind(npcid) != GZ_KIND_NONE, "gangzones: ...and selects another");
    new const theirs = Gz_GetSelectedId(0);
    pawn_call_public("OnPlaygroundCleanup", "d", npcid);
    Test_Check(Gz_GetGlobalCount(npcid) == 0 && Gz_GetPlayerZoneCount(npcid) == 0 && !IsValidPlayerGangZone(npcid, player_zone), "gangzones: /cleanup destroys every zone the player made");
    Test_Check(IsValidGangZone(theirs), "gangzones: ...and not other players' zones");
    Test_Command("gzcleanup", "", 0);
    Test_Check(!IsValidGangZone(theirs) && Gz_GetGlobalCount(0) == 0, "gangzones: /gzcleanup destroys yours");
    Gz_Create(npcid, GZ_KIND_GLOBAL, 0.0, 0.0, 1.0, 1.0);
    new const last = Gz_GetSelectedId(npcid);
    Gz_Create(npcid, GZ_KIND_PLAYER, 0.0, 0.0, 1.0, 1.0);
    new const last_player = Gz_GetSelectedId(npcid);
    pawn_call_public("OnPlayerDisconnect", "dd", npcid, 1);
    Test_Check(!IsValidGangZone(last) && !IsValidPlayerGangZone(npcid, last_player), "gangzones: leaving destroys them");
    Test_Check(Gz_GetGlobalTotal() == 0, "gangzones: the playground holds no global zones afterwards");

    // Fuzz every command, with and without a zone.
    for (new i; i < sizeof(GzTest_Commands); i++)
    {
        if (strcmp(GzTest_Commands[i], "gzhelp"))
        {
            if (Gz_GetSelectedKind(npcid) == GZ_KIND_NONE)
            {
                Gz_Create(npcid, i % 2 ? GZ_KIND_GLOBAL : GZ_KIND_PLAYER, 0.0, 0.0, 10.0, 10.0);
            }
            Test_FuzzCommand(GzTest_Commands[i], 20, npcid);
        }
        Test_FuzzCommand(GzTest_Commands[i], 10, 0);
    }
    Test_Check(Gz_GetGlobalCount(npcid) <= GZ_MAX_GLOBAL_PER_PLAYER && Gz_GetPlayerZoneCount(npcid) <= GZ_MAX_PLAYER_ZONES && Gz_GetGlobalCount(0) <= GZ_MAX_GLOBAL_PER_PLAYER, "gangzones: fuzzing stays inside the limits");
    Gz_ReleaseAll(npcid);
    Gz_ReleaseAll(0);
    Test_Check(Gz_GetGlobalTotal() == 0, "gangzones: everything is cleaned up");
    return 1;
}

// ==============================================================================================================================================================
// Being inside a zone (waits for the NPC's position updates)
// ==============================================================================================================================================================
forward GzTest_Run(npcid);
public GzTest_Run(npcid)
{
    new const zoneid = GangZoneCreate(100.0, 200.0, 300.0, 400.0);
    new const player_zone = CreatePlayerGangZone(npcid, 100.0, 200.0, 300.0, 400.0);
    NPC_SetPos(npcid, 0.0, 0.0, 5.0);
    // IsPlayerInGangZone docs: needs UseGangZoneCheck first.
    UseGangZoneCheck(zoneid, true);
    UsePlayerGangZoneCheck(npcid, player_zone, true);
    wait_ms(50);
    // The docs don't say so, but only zones shown to the player are checked:
    // walking into a hidden zone with the check on still gives false.
    NPC_SetPos(npcid, 200.0, 300.0, 10.0);
    wait_ms(50);
    Test_Check(!IsPlayerInGangZone(npcid, zoneid) && !IsPlayerInPlayerGangZone(npcid, player_zone), "gangzones: a zone that isn't shown to the player isn't checked");
    GangZoneShowForPlayer(npcid, zoneid, GZ_DEFAULT_COLOUR);
    PlayerGangZoneShow(npcid, player_zone, GZ_DEFAULT_COLOUR);
    NPC_SetPos(npcid, 201.0, 301.0, 10.0);
    wait_ms(50);
    Test_Check(IsPlayerInGangZone(npcid, zoneid), "gangzones: IsPlayerInGangZone is true inside a shown, checked zone");
    Test_Check(IsPlayerInPlayerGangZone(npcid, player_zone), "gangzones: IsPlayerInPlayerGangZone is true inside a shown, checked zone");
    // Turning the check off freezes the last answer (it isn't reset to false).
    UseGangZoneCheck(zoneid, false);
    NPC_SetPos(npcid, 0.0, 0.0, 5.0);
    wait_ms(50);
    Test_Check(IsPlayerInGangZone(npcid, zoneid), "gangzones: with the check off, IsPlayerInGangZone keeps its last value");
    Test_Check(!IsPlayerInPlayerGangZone(npcid, player_zone), "gangzones: IsPlayerInPlayerGangZone is false once the NPC leaves");
    GangZoneDestroy(zoneid);
    PlayerGangZoneDestroy(npcid, player_zone);
    NPC_Destroy(npcid);
    Test_EndAsync();
    return 1;
}

#include <pp_hooks>
hook OnTestBench()
{
    for (new i; i < sizeof(GzTest_Commands); i++)
    {
        Test_CheckCommand(GzTest_Commands[i], ADMIN_LEVEL_NONE);
    }

    new const npcid = NPC_Create("GzTestNPC");
    Test_Check(NPC_IsValid(npcid), "gangzones: test NPC created");
    if (!NPC_IsValid(npcid))
    {
        return 0;
    }
    NPC_Spawn(npcid);

    GzTest_GlobalNatives(npcid);
    GzTest_PlayerNatives(npcid);
    GzTest_Module(npcid);

    Test_BeginAsync();
    pawn_call_public("GzTest_Run", "d", npcid);
    return 0;
}
