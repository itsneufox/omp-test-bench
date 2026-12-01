/*
    !        neufox's OMP Test Bench: Variables Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every player and server variable native against its
             open.mp docs page. SVars are global, so the test keys start
             with "pgtest_" and are deleted again. PVars need a real player:
             they go on an NPC. Simulated player 32 runs the commands.
*/

static stock VarsTest_SVars()
{
    new const upper_before = GetSVarsUpperIndex();
    new value[32];

    // Integers. Names are case-insensitive (docs: GetSVarInt).
    Test_Check(GetSVarType("pgtest_int") == SERVER_VARTYPE_NONE, "variables: GetSVarType is NONE for an unset SVar");
    Test_Check(GetSVarInt("pgtest_int") == 0, "variables: GetSVarInt is 0 for an unset SVar");
    Test_Check(SetSVarInt("pgtest_int", -123456), "variables: SetSVarInt returns true");
    Test_Check(GetSVarInt("pgtest_int") == -123456 && GetSVarInt("PGTEST_INT") == -123456, "variables: GetSVarInt round trip (any case)");
    Test_Check(GetSVarType("pgtest_int") == SERVER_VARTYPE_INT, "variables: GetSVarType is INT");
    Test_Check(SetSVarInt("pgtest_int", cellmin) && GetSVarInt("pgtest_int") == cellmin, "variables: SetSVarInt keeps cellmin");
    Test_Check(GetSVarsUpperIndex() == upper_before + 1, "variables: GetSVarsUpperIndex grows by one per new SVar");

    // Floats.
    Test_Check(GetSVarFloat("pgtest_float") == 0.0, "variables: GetSVarFloat is 0.0 for an unset SVar");
    Test_Check(SetSVarFloat("pgtest_float", -1.5) && GetSVarFloat("pgtest_float") == -1.5, "variables: SetSVarFloat round trip");
    Test_Check(GetSVarType("pgtest_float") == SERVER_VARTYPE_FLOAT, "variables: GetSVarType is FLOAT");

    // Strings: SetSVarString formats like format(); GetSVarString returns the length.
    value = "unchanged";
    Test_Check(GetSVarString("pgtest_string", value) == 0 && !strcmp(value, "unchanged"), "variables: GetSVarString is 0 (output untouched) for an unset SVar");
    Test_Check(SetSVarString("pgtest_string", "abc %d", 12), "variables: SetSVarString returns true");
    Test_Check(GetSVarString("pgtest_string", value) == 6 && !strcmp(value, "abc 12"), "variables: GetSVarString gives the formatted string and its length");
    Test_Check(GetSVarType("pgtest_string") == SERVER_VARTYPE_STRING, "variables: GetSVarType is STRING");
    new small[4];
    Test_Check(GetSVarString("pgtest_string", small) == 6 && !strcmp(small, "abc"), "variables: GetSVarString cuts to the buffer but returns the full length");

    // Setting another type replaces the old one.
    Test_Check(SetSVarInt("pgtest_string", 5) && GetSVarType("pgtest_string") == SERVER_VARTYPE_INT && GetSVarInt("pgtest_string") == 5, "variables: setting an int replaces a string");

    // Names by index: 0 to GetSVarsUpperIndex() - 1.
    new const upper = GetSVarsUpperIndex();
    new name[48];
    new found;
    for (new i; i < upper; i++)
    {
        name[0] = EOS;
        Test_Check(GetSVarNameAtIndex(i, name) == strlen(name) && name[0] != EOS, "variables: GetSVarNameAtIndex gives a name for every index below the upper index");
        if (!strcmp(name, "pgtest_int", true) || !strcmp(name, "pgtest_float", true) || !strcmp(name, "pgtest_string", true))
        {
            found++;
        }
    }
    Test_Check(found == 3, "variables: GetSVarNameAtIndex lists the test SVars");
    // Not tested past the end: GetSVarNameAtIndex(GetSVarsUpperIndex(), ...) or
    // a negative index crashes open.mp 1.6.7 ("Unexpected index", then SIGSEGV).
    // The docs don't warn about it.

    // Bad names. docs: false for a null name or one over 40 characters.
    Test_Check(!SetSVarInt("", 1) && !SetSVarFloat("", 1.0) && !SetSVarString("", "x"), "variables: an empty SVar name is refused");
    new const long_name[] = "pgtest_long_name_0123456789012345678901234567890123456789";
    // docs: false for a name over 40 characters; open.mp 1.6.7 accepts it.
    Test_Check(SetSVarInt(long_name, 7) && GetSVarInt(long_name) == 7, "variables: SetSVarInt accepts a name over 40 characters");
    Test_Check(DeleteSVar(long_name), "variables: the long SVar can be deleted");

    // Deleting. docs: false if there's no such variable; afterwards 0, 0.0 and nothing.
    Test_Check(DeleteSVar("pgtest_int") && DeleteSVar("PGTEST_FLOAT") && DeleteSVar("pgtest_string"), "variables: DeleteSVar returns true (any case)");
    Test_Check(!DeleteSVar("pgtest_int"), "variables: DeleteSVar is false the second time");
    Test_Check(GetSVarInt("pgtest_int") == 0 && GetSVarFloat("pgtest_float") == 0.0 && GetSVarType("pgtest_string") == SERVER_VARTYPE_NONE, "variables: deleted SVars read as 0, 0.0, NONE");
    value = "unchanged";
    Test_Check(GetSVarString("pgtest_string", value) == 0 && !strcmp(value, "unchanged"), "variables: a deleted string SVar gives nothing");
    Test_Check(GetSVarsUpperIndex() == upper_before, "variables: GetSVarsUpperIndex is back where it was");
    return 1;
}

static stock VarsTest_PVars(const npcid)
{
    new const upper_before = GetPVarsUpperIndex(npcid);
    new value[32];

    Test_Check(GetPVarType(npcid, "pgtest_int") == PLAYER_VARTYPE_NONE && GetPVarInt(npcid, "pgtest_int") == 0, "variables: unset PVar is NONE and 0");
    Test_Check(SetPVarInt(npcid, "pgtest_int", 99), "variables: SetPVarInt returns true for an NPC");
    Test_Check(GetPVarInt(npcid, "pgtest_int") == 99 && GetPVarInt(npcid, "PgTest_Int") == 99, "variables: GetPVarInt round trip (any case)");
    Test_Check(GetPVarType(npcid, "pgtest_int") == PLAYER_VARTYPE_INT, "variables: GetPVarType is INT");
    Test_Check(SetPVarInt(npcid, "pgtest_int", cellmax) && GetPVarInt(npcid, "pgtest_int") == cellmax, "variables: SetPVarInt keeps cellmax");

    Test_Check(GetPVarFloat(npcid, "pgtest_float") == 0.0, "variables: GetPVarFloat is 0.0 for an unset PVar");
    Test_Check(SetPVarFloat(npcid, "pgtest_float", 2.25) && GetPVarFloat(npcid, "pgtest_float") == 2.25, "variables: SetPVarFloat round trip");
    Test_Check(GetPVarType(npcid, "pgtest_float") == PLAYER_VARTYPE_FLOAT, "variables: GetPVarType is FLOAT");

    // docs: "If length of string is zero (value not set), output will not be updated".
    value = "unchanged";
    Test_Check(GetPVarString(npcid, "pgtest_string", value) == 0 && !strcmp(value, "unchanged"), "variables: GetPVarString is 0 (output untouched) for an unset PVar");
    // docs: SetPVarString "does not return any specific values"; open.mp returns true.
    Test_Check(SetPVarString(npcid, "pgtest_string", "%s-%d", "xy", 3), "variables: SetPVarString succeeds");
    Test_Check(GetPVarString(npcid, "pgtest_string", value) == 4 && !strcmp(value, "xy-3"), "variables: GetPVarString gives the formatted string and its length");
    Test_Check(GetPVarType(npcid, "pgtest_string") == PLAYER_VARTYPE_STRING, "variables: GetPVarType is STRING");
    Test_Check(GetPVarsUpperIndex(npcid) == upper_before + 3, "variables: GetPVarsUpperIndex counts the new PVars");

    new const upper = GetPVarsUpperIndex(npcid);
    new name[48];
    new found;
    for (new i; i < upper; i++)
    {
        name[0] = EOS;
        Test_Check(GetPVarNameAtIndex(npcid, i, name) == strlen(name) && name[0] != EOS, "variables: GetPVarNameAtIndex gives a name for every index below the upper index");
        if (!strcmp(name, "pgtest_int", true) || !strcmp(name, "pgtest_float", true) || !strcmp(name, "pgtest_string", true))
        {
            found++;
        }
    }
    Test_Check(found == 3, "variables: GetPVarNameAtIndex lists the test PVars");
    // Not tested past the end: like GetSVarNameAtIndex, an index outside
    // 0 to upper - 1 crashes open.mp 1.6.7.

    // docs: false for a name over 40 characters; open.mp 1.6.7 accepts it.
    new const long_name[] = "pgtest_long_name_0123456789012345678901234567890123456789";
    Test_Check(SetPVarInt(npcid, long_name, 1) && GetPVarInt(npcid, long_name) == 1 && DeletePVar(npcid, long_name), "variables: SetPVarInt accepts a name over 40 characters");

    Test_Check(DeletePVar(npcid, "pgtest_int") && DeletePVar(npcid, "pgtest_float") && DeletePVar(npcid, "PGTEST_STRING"), "variables: DeletePVar returns true");
    Test_Check(!DeletePVar(npcid, "pgtest_int"), "variables: DeletePVar is false the second time");
    Test_Check(GetPVarInt(npcid, "pgtest_int") == 0 && GetPVarFloat(npcid, "pgtest_float") == 0.0 && GetPVarType(npcid, "pgtest_string") == PLAYER_VARTYPE_NONE, "variables: deleted PVars read as 0, 0.0, NONE");
    Test_Check(GetPVarsUpperIndex(npcid) == upper_before, "variables: GetPVarsUpperIndex is back where it was");

    // docs: the Set functions fail and the Get functions give 0 for a player who isn't connected.
    new const bad_players[] = { 0, INVALID_PLAYER_ID, -1, MAX_PLAYERS };
    for (new i; i < sizeof(bad_players); i++)
    {
        new const bad = bad_players[i];
        value = "unchanged";
        Test_Check(!SetPVarInt(bad, "pgtest_int", 1) && !SetPVarFloat(bad, "pgtest_float", 1.0) && !SetPVarString(bad, "pgtest_string", "x"), "variables: PVar setters are false for a player outside the pool");
        Test_Check(GetPVarInt(bad, "pgtest_int") == 0 && GetPVarFloat(bad, "pgtest_float") == 0.0, "variables: PVar getters are 0 for a player outside the pool");
        Test_Check(GetPVarString(bad, "pgtest_string", value) == 0 && !strcmp(value, "unchanged"), "variables: GetPVarString is 0 for a player outside the pool");
        Test_Check(GetPVarType(bad, "pgtest_int") == PLAYER_VARTYPE_NONE && !DeletePVar(bad, "pgtest_int"), "variables: GetPVarType/DeletePVar fail for a player outside the pool");
        Test_Check(GetPVarsUpperIndex(bad) == 0 && GetPVarNameAtIndex(bad, 0, value) == 0, "variables: no PVars for a player outside the pool");
    }
    return 1;
}

static stock VarsTest_Api(const player, const npcid)
{
    new full_name[VARS_MAX_FULL_NAME];
    Test_Check(Vars_MakeName("score_1", full_name) && !strcmp(full_name, VARS_PREFIX "score_1"), "variables: Vars_MakeName adds the prefix");
    Test_Check(!Vars_MakeName("", full_name) && full_name[0] == EOS, "variables: an empty name is refused");
    Test_Check(!Vars_MakeName("has space", full_name) && !Vars_MakeName("a%s", full_name) && !Vars_MakeName("1234567890123456789012345", full_name), "variables: bad characters and long names are refused");
    Test_Check(Vars_MakeName("123456789012345678901234", full_name), "variables: a name of exactly VARS_MAX_NAME is fine");
    Test_Check(Vars_HasPrefix("PG_x") && !Vars_HasPrefix("") && !Vars_HasPrefix("pgx"), "variables: Vars_HasPrefix");

    // SVar ownership: at most VARS_MAX_SVARS_PER_PLAYER, and nobody else's.
    for (new i; i < VARS_MAX_SVARS_PER_PLAYER; i++)
    {
        format(full_name, sizeof(full_name), VARS_PREFIX "apitest%d", i);
        Test_Check(Vars_ClaimSVar(player, full_name) && SetSVarInt(full_name, i), "variables: Vars_ClaimSVar up to the limit");
    }
    Test_Check(!Vars_ClaimSVar(player, VARS_PREFIX "apitest_extra"), "variables: Vars_ClaimSVar refuses past the limit");
    Test_Check(Vars_ClaimSVar(player, VARS_PREFIX "APITEST0"), "variables: an SVar the player already owns can be set again");
    Test_Check(!Vars_ClaimSVar(npcid, VARS_PREFIX "apitest0") && Vars_GetSVarOwner(VARS_PREFIX "apitest0") == player, "variables: another player can't take it");
    Test_Check(!Vars_ClaimSVar(player, "noprefix") && !Vars_ClaimSVar(-1, VARS_PREFIX "x") && !Vars_ClaimSVar(MAX_PLAYERS, VARS_PREFIX "x"), "variables: no prefix or a bad player ID is refused");
    Test_Check(!Vars_DeleteSVar(npcid, VARS_PREFIX "apitest0") && GetSVarInt(VARS_PREFIX "apitest0") == 0 && GetSVarType(VARS_PREFIX "apitest0") == SERVER_VARTYPE_INT, "variables: another player can't delete it");

    // PVars on the NPC: at most VARS_MAX_PVARS with the prefix.
    for (new i; i < VARS_MAX_PVARS; i++)
    {
        format(full_name, sizeof(full_name), VARS_PREFIX "p%d", i);
        Test_Check(Vars_CanSetPVar(npcid, full_name) && SetPVarInt(npcid, full_name, i), "variables: Vars_CanSetPVar up to the limit");
    }
    Test_Check(Vars_CountPVars(npcid) == VARS_MAX_PVARS, "variables: Vars_CountPVars counts them");
    Test_Check(!Vars_CanSetPVar(npcid, VARS_PREFIX "p_extra") && Vars_CanSetPVar(npcid, VARS_PREFIX "p0"), "variables: no new PVar past the limit, existing ones are fine");
    Test_Check(SetPVarInt(npcid, "other_script", 1), "variables: a PVar without the prefix");

    // /cleanup and leaving delete them (only the prefixed PVars).
    pawn_call_public("OnPlaygroundCleanup", "d", player);
    Test_Check(Vars_CountSVars(player) == 0 && GetSVarType(VARS_PREFIX "apitest0") == SERVER_VARTYPE_NONE, "variables: OnPlaygroundCleanup deletes the player's SVars");
    Test_Check(Vars_ReleaseAll(npcid) == VARS_MAX_PVARS && Vars_CountPVars(npcid) == 0, "variables: Vars_ReleaseAll deletes the prefixed PVars");
    Test_Check(GetPVarInt(npcid, "other_script") == 1 && DeletePVar(npcid, "other_script"), "variables: ... and leaves the others alone");
    Test_Check(Vars_ReleaseAll(-1) == 0 && Vars_ReleaseAll(MAX_PLAYERS) == 0 && Vars_CountSVars(-1) == 0, "variables: bad player IDs release nothing");
    return 1;
}

static stock VarsTest_Commands(const player)
{
    Test_Command("svarset", "int cmdtest 42", player);
    Test_Check(GetSVarInt(VARS_PREFIX "cmdtest") == 42 && Vars_GetSVarOwner(VARS_PREFIX "cmdtest") == player, "variables: /svarset int sets an owned SVar");
    Test_Command("svarset", "float cmdtest 1.5", player);
    Test_Check(GetSVarType(VARS_PREFIX "cmdtest") == SERVER_VARTYPE_FLOAT && GetSVarFloat(VARS_PREFIX "cmdtest") == 1.5, "variables: /svarset float replaces it");
    Test_Command("svarset", "string cmdtest 100%s %d", player);
    new value[32];
    GetSVarString(VARS_PREFIX "cmdtest", value);
    Test_Check(!strcmp(value, "100%s %d"), "variables: /svarset string keeps % in the value");
    Test_Command("svarset", "int cmdbad notanumber", player);
    Test_Check(GetSVarType(VARS_PREFIX "cmdbad") == SERVER_VARTYPE_NONE && Vars_GetSVarOwner(VARS_PREFIX "cmdbad") == INVALID_PLAYER_ID, "variables: /svarset int refuses a non-number");
    Test_Command("svarset", "int bad-name 1", player);
    Test_Check(GetSVarType(VARS_PREFIX "bad-name") == SERVER_VARTYPE_NONE, "variables: /svarset refuses a bad name");
    Test_Command("svardelete", "cmdtest", player);
    Test_Check(GetSVarType(VARS_PREFIX "cmdtest") == SERVER_VARTYPE_NONE && Vars_CountSVars(player) == 0, "variables: /svardelete deletes it");

    // PVars can't be set on a simulated player (it isn't in open.mp's pool).
    Test_Command("pvarset", "int cmdtest 1", player);
    Test_Check(GetPVarType(player, VARS_PREFIX "cmdtest") == PLAYER_VARTYPE_NONE, "variables: /pvarset does nothing for a player outside the pool");
    Test_Command("varcleanup", "", player);
    Test_Check(Vars_CountSVars(player) == 0, "variables: /varcleanup leaves nothing");
    return 1;
}

static const Vars_TestCommands[][] =
{
    "varhelp", "svarset", "svarget", "svardelete", "svarlist",
    "pvarset", "pvarget", "pvardelete", "pvarlist", "varcleanup"
};

#include <pp_hooks>
hook OnTestBench()
{
    new const player = Test_FreePlayerId(12);
    Test_ResetPlayer(player);

    VarsTest_SVars();
    new const npcid = NPC_Create("VarsTestNPC");
    Test_Check(NPC_IsValid(npcid), "variables: test NPC created");
    if (NPC_IsValid(npcid))
    {
        VarsTest_PVars(npcid);
        VarsTest_Api(player, npcid);
        NPC_Destroy(npcid);
    }
    VarsTest_Commands(player);

    for (new i; i < sizeof(Vars_TestCommands); i++)
    {
        Test_CheckCommand(Vars_TestCommands[i], ADMIN_LEVEL_NONE);
        Test_FuzzCommand(Vars_TestCommands[i]);
    }
    // The fuzzing ran as player 0 and may have made SVars.
    Vars_ReleaseAll(0);
    Test_Check(Vars_CountSVars(0) == 0, "variables: fuzzing left nothing behind");

    Test_ResetPlayer(player);
    Test_Connected[player] = false;
    return 0;
}
