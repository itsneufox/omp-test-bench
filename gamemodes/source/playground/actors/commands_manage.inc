/*
    !        neufox's OMP Test Bench: Actor Commands (manage)
    *        Created by itsneufox

    ?        Description:
             Making, picking and destroying playground actors, and the actor pool.
*/

CMD:actorcreate(playerid, params[])
{
    new skin;
    if (sscanf(params, "I(0)", skin) || !PgActor_IsValidSkin(skin))
    {
        return SendUsageMessage(playerid, "/actorcreate [skin %d-%d]", PGACTOR_SKIN_MIN, PGACTOR_SKIN_MAX);
    }
    if (PgActor_GetCount(playerid) >= PGACTOR_MAX_PER_PLAYER)
    {
        return SendErrorMessage(playerid, "You already have %d playground actors. /actordestroy one first.", PGACTOR_MAX_PER_PLAYER);
    }
    new Float:x, Float:y, Float:z, Float:angle;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);
    new const actorid = PgActor_Create(playerid, skin, x + 2.0, y, z, angle);
    if (actorid == INVALID_ACTOR_ID)
    {
        return SendErrorMessage(playerid, "The actor couldn't be created (the actor pool may be full).");
    }
    SetActorVirtualWorld(actorid, GetPlayerVirtualWorld(playerid));
    SendSuccessMessage(playerid, "Actor %d (skin %d) created and selected.", actorid, skin);
    return 1;
}

CMD:actordestroy(playerid, params[])
{
    if (!isnull(params) && !strcmp(params, "all", true))
    {
        SendSuccessMessage(playerid, "%d playground actors destroyed.", PgActor_DestroyAll(playerid));
        return 1;
    }
    new actorid;
    if (sscanf(params, "I(-1)", actorid))
    {
        return SendUsageMessage(playerid, "/actordestroy [actor id or all] (default: your selected actor)");
    }
    if (actorid == -1)
    {
        actorid = PgActor_GetSelected(playerid);
    }
    if (!PgActor_Destroy(playerid, actorid))
    {
        return SendErrorMessage(playerid, "That isn't one of your playground actors (/actorlist).");
    }
    SendSuccessMessage(playerid, "Actor %d destroyed.", actorid);
    return 1;
}

CMD:actorcleanup(playerid, params[])
{
    SendSuccessMessage(playerid, "%d playground actors destroyed.", PgActor_DestroyAll(playerid));
    return 1;
}

CMD:actorselect(playerid, params[])
{
    new actorid;
    if (sscanf(params, "i", actorid))
    {
        return SendUsageMessage(playerid, "/actorselect [actor id] (yours: /actorlist)");
    }
    if (!PgActor_Select(playerid, actorid))
    {
        return SendErrorMessage(playerid, "You can only pick your own actors (playground or /createactor).");
    }
    SendSuccessMessage(playerid, "Actor %d selected.", actorid);
    return 1;
}

CMD:actorlist(playerid, params[])
{
    new text[144] = "Your playground actors:";
    for (new i; i < PGACTOR_MAX_PER_PLAYER; i++)
    {
        new const actorid = PgActor_Get(playerid, i);
        if (actorid != INVALID_ACTOR_ID)
        {
            format(text, sizeof(text), "%s %d (skin %d)", text, actorid, GetActorSkin(actorid));
        }
    }
    SendInfoMessage(playerid, "%s", text);
    new actors[MAX_ACTORS];
    SendInfoMessage(playerid, "Selected: %d | /createactor actor: %d | actors on the server (GetActors): %d", PgActor_GetSelected(playerid), World_GetActor(playerid), GetActors(actors));
    return 1;
}
