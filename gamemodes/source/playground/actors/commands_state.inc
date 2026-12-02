/*
    !        neufox's OMP Test Bench: Actor Commands (state)
    *        Created by itsneufox

    ?        Description:
             Position, angle, health, skin, world and animations of your
             selected actor. Without values a command shows the current
             state; with values it sets it.
*/

// Longest animation library and name /actoranim takes (also in its sscanf format).
#define PGACTOR_ANIM_LENGTH         (32)

CMD:actorpos(playerid, params[])
{
    new const actorid = PgActor_RequireSelected(playerid);
    if (actorid == INVALID_ACTOR_ID) return 1;

    new Float:x, Float:y, Float:z;
    if (!isnull(params))
    {
        if (!strcmp(params, "here", true))
        {
            GetPlayerPos(playerid, x, y, z);
            x += 2.0;
        }
        else if (sscanf(params, "fff", x, y, z))
        {
            return SendUsageMessage(playerid, "/actorpos [x y z or here] (nothing: show it)");
        }
        SetActorPos(actorid, x, y, z);
    }
    GetActorPos(actorid, x, y, z);
    SendInfoMessage(playerid, "Actor %d position: %.2f, %.2f, %.2f", actorid, x, y, z);
    return 1;
}

CMD:actorangle(playerid, params[])
{
    new const actorid = PgActor_RequireSelected(playerid);
    if (actorid == INVALID_ACTOR_ID) return 1;

    new Float:angle;
    if (!isnull(params))
    {
        if (sscanf(params, "f", angle))
        {
            return SendUsageMessage(playerid, "/actorangle [angle] (nothing: show it)");
        }
        SetActorFacingAngle(actorid, angle);
        SendInfoMessage(playerid, "Players see the new angle when the actor streams in again.");
    }
    GetActorFacingAngle(actorid, angle);
    SendInfoMessage(playerid, "Actor %d facing angle: %.2f", actorid, angle);
    return 1;
}

CMD:actorhealth(playerid, params[])
{
    new const actorid = PgActor_RequireSelected(playerid);
    if (actorid == INVALID_ACTOR_ID) return 1;

    new Float:health;
    if (!isnull(params))
    {
        if (sscanf(params, "f", health))
        {
            return SendUsageMessage(playerid, "/actorhealth [health] (nothing: show it)");
        }
        SetActorHealth(actorid, health);
    }
    GetActorHealth(actorid, health);
    SendInfoMessage(playerid, "Actor %d health: %.1f", actorid, health);
    return 1;
}

CMD:actorinvulnerable(playerid, params[])
{
    new const actorid = PgActor_RequireSelected(playerid);
    if (actorid == INVALID_ACTOR_ID) return 1;

    if (!isnull(params))
    {
        new on;
        if (sscanf(params, "i", on) || !(0 <= on <= 1))
        {
            return SendUsageMessage(playerid, "/actorinvulnerable [1 or 0] (nothing: show it)");
        }
        SetActorInvulnerable(actorid, on != 0);
    }
    SendInfoMessage(playerid, "Actor %d invulnerable: %s", actorid, IsActorInvulnerable(actorid) ? ("yes") : ("no"));
    return 1;
}

CMD:actorskin(playerid, params[])
{
    new const actorid = PgActor_RequireSelected(playerid);
    if (actorid == INVALID_ACTOR_ID) return 1;

    if (!isnull(params))
    {
        new skin;
        if (sscanf(params, "i", skin) || !PgActor_IsValidSkin(skin))
        {
            return SendUsageMessage(playerid, "/actorskin [skin %d-%d] (nothing: show it)", PGACTOR_SKIN_MIN, PGACTOR_SKIN_MAX);
        }
        SetActorSkin(actorid, skin);
    }
    SendInfoMessage(playerid, "Actor %d skin: %d", actorid, GetActorSkin(actorid));
    return 1;
}

CMD:actorvw(playerid, params[])
{
    new const actorid = PgActor_RequireSelected(playerid);
    if (actorid == INVALID_ACTOR_ID) return 1;

    if (!isnull(params))
    {
        new world;
        if (sscanf(params, "i", world))
        {
            return SendUsageMessage(playerid, "/actorvw [virtual world] (nothing: show it)");
        }
        SetActorVirtualWorld(actorid, world);
    }
    SendInfoMessage(playerid, "Actor %d virtual world: %d (yours: %d)", actorid, GetActorVirtualWorld(actorid), GetPlayerVirtualWorld(playerid));
    return 1;
}

CMD:actoranim(playerid, params[])
{
    new const actorid = PgActor_RequireSelected(playerid);
    if (actorid == INVALID_ACTOR_ID) return 1;

    new library[PGACTOR_ANIM_LENGTH], name[PGACTOR_ANIM_LENGTH], Float:delta, bool:loop, bool:lock_x, bool:lock_y, bool:freeze, time;
    if (!isnull(params))
    {
        new loop_i, lock_x_i, lock_y_i, freeze_i;
        if (sscanf(params, "s[32]s[32]F(4.1)I(1)I(0)I(0)I(0)I(0)", library, name, delta, loop_i, lock_x_i, lock_y_i, freeze_i, time) || time < 0)
        {
            return SendUsageMessage(playerid, "/actoranim [library] [name] [delta] [loop] [lockx] [locky] [freeze] [time ms] (e.g. DANCING dnce_M_b; nothing: show it)");
        }
        ApplyActorAnimation(actorid, library, name, delta, loop_i != 0, lock_x_i != 0, lock_y_i != 0, freeze_i != 0, time);
    }
    GetActorAnimation(actorid, library, sizeof(library), name, sizeof(name), delta, loop, lock_x, lock_y, freeze, time);
    SendInfoMessage(playerid, "Actor %d animation: \"%s\" \"%s\", delta %.1f, loop %d, lock x %d, lock y %d, freeze %d, time %d", actorid, library, name, delta, loop, lock_x, lock_y, freeze, time);
    return 1;
}

CMD:actorclearanim(playerid, params[])
{
    new const actorid = PgActor_RequireSelected(playerid);
    if (actorid == INVALID_ACTOR_ID) return 1;
    ClearActorAnimations(actorid);
    SendSuccessMessage(playerid, "Actor %d animations cleared.", actorid);
    return 1;
}

CMD:actorinfo(playerid, params[])
{
    new const actorid = PgActor_RequireSelected(playerid);
    if (actorid == INVALID_ACTOR_ID) return 1;

    new skin, Float:x, Float:y, Float:z, Float:angle;
    GetActorSpawnInfo(actorid, skin, x, y, z, angle);
    SendInfoMessage(playerid, "Actor %d: valid %d, streamed in for you %d, skin %d", actorid, IsValidActor(actorid), IsActorStreamedIn(actorid, playerid), GetActorSkin(actorid));
    SendInfoMessage(playerid, "Spawn: skin %d at %.2f, %.2f, %.2f, angle %.1f", skin, x, y, z, angle);
    return 1;
}
