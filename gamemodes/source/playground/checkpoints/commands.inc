/*
    !        neufox's OMP Test Bench: Checkpoint Commands
    *        Created by itsneufox

    ?        Description:
             Your checkpoint and race checkpoint. Only you see them.
*/

CMD:cpset(playerid, params[])
{
    new Float:radius, Float:x, Float:y, Float:z;
    if (sscanf(params, "F(3.0)", radius) || !CpPg_IsRadius(radius))
    {
        return SendUsageMessage(playerid, "/cpset [radius 0.5-50] [x y z] (no position: 10 m east of you)");
    }
    if (sscanf(params, "{f}fff", x, y, z))
    {
        GetPlayerPos(playerid, x, y, z);
        x += CPPG_DISTANCE;
    }
    if (!CpPg_IsCoord(x) || !CpPg_IsCoord(y) || !CpPg_IsCoord(z))
    {
        return SendErrorMessage(playerid, "Coordinates must be between -%.0f and %.0f.", CPPG_MAX_COORD, CPPG_MAX_COORD);
    }
    if (!CpPg_Set(playerid, x, y, z, radius))
    {
        return SendErrorMessage(playerid, "SetPlayerCheckpoint failed.");
    }
    SendSuccessMessage(playerid, "Checkpoint set at %.2f, %.2f, %.2f (radius %.2f).", x, y, z, radius);
    return 1;
}

CMD:cpdisable(playerid, params[])
{
    if (!CpPg_Disable(playerid))
    {
        return SendErrorMessage(playerid, "You have no checkpoint from /cpset.");
    }
    SendSuccessMessage(playerid, "Checkpoint disabled (IsPlayerCheckpointActive: %d).", IsPlayerCheckpointActive(playerid));
    return 1;
}

CMD:cpinfo(playerid, params[])
{
    new Float:x, Float:y, Float:z, Float:radius;
    GetPlayerCheckpoint(playerid, x, y, z, radius);
    SendInfoMessage(playerid, "Checkpoint: active %d, you're in it %d, at %.2f, %.2f, %.2f, radius %.2f", IsPlayerCheckpointActive(playerid), IsPlayerInCheckpoint(playerid), x, y, z, radius);
    return 1;
}

CMD:racecpset(playerid, params[])
{
    new type, Float:radius;
    if (sscanf(params, "I(0)F(3.0)", type, radius) || !CpPg_IsRaceType(type) || !CpPg_IsRadius(radius))
    {
        return SendUsageMessage(playerid, "/racecpset [type 0-8] [radius 0.5-50] (0 ground, 1 finish, 2 empty, 3-8 air)");
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    if (!CpPg_SetRace(playerid, type, x + CPPG_DISTANCE, y, z, x + CPPG_NEXT_DISTANCE, y, z, radius))
    {
        return SendErrorMessage(playerid, "SetPlayerRaceCheckpoint failed.");
    }
    SendSuccessMessage(playerid, "Race checkpoint (type %d, radius %.2f) set 10 m east of you, pointing east.", type, radius);
    return 1;
}

CMD:racecpdisable(playerid, params[])
{
    if (!CpPg_DisableRace(playerid))
    {
        return SendErrorMessage(playerid, "You have no race checkpoint from /racecpset.");
    }
    SendSuccessMessage(playerid, "Race checkpoint disabled (IsPlayerRaceCheckpointActive: %d).", IsPlayerRaceCheckpointActive(playerid));
    return 1;
}

CMD:racecpinfo(playerid, params[])
{
    new Float:x, Float:y, Float:z, Float:next_x, Float:next_y, Float:next_z, Float:radius;
    GetPlayerRaceCheckpoint(playerid, x, y, z, next_x, next_y, next_z, radius);
    SendInfoMessage(playerid, "Race checkpoint: active %d, you're in it %d, radius %.2f", IsPlayerRaceCheckpointActive(playerid), IsPlayerInRaceCheckpoint(playerid), radius);
    SendInfoMessage(playerid, "At %.2f, %.2f, %.2f, next %.2f, %.2f, %.2f", x, y, z, next_x, next_y, next_z);
    return 1;
}

CMD:cpcleanup(playerid, params[])
{
    CpPg_ReleaseAll(playerid);
    SendSuccessMessage(playerid, "Your checkpoint and race checkpoint were disabled.");
    return 1;
}
