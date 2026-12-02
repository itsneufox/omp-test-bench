/*
    !        neufox's OMP Test Bench: Pickup Commands
    *        Created by itsneufox

    ?        Description:
             Global pickups (everyone sees them) and player pickups (only you
             do). Each command only acts on the pickups you made.
*/

// /pickupcreate and /pickupstatic share their input.
static stock bool:PickupPg_ReadNew(const playerid, const params[], const command[], &modelid, &type, &world)
{
    if (sscanf(params, "I(1240)I(1)I(0)", modelid, type, world))
    {
        SendUsageMessage(playerid, "/%s [model] [type 0-23] [world, -1 all]", command);
        return false;
    }
    if (!PickupPg_IsModel(modelid))
    {
        SendErrorMessage(playerid, "Model must be between 0 and 19999.");
        return false;
    }
    if (!PickupPg_IsType(type))
    {
        SendErrorMessage(playerid, "Type must be between 0 and %d (1: scripted).", PICKUPPG_MAX_TYPE);
        return false;
    }
    if (!PickupPg_IsWorld(world))
    {
        SendErrorMessage(playerid, "World must be -1 (all) or more.");
        return false;
    }
    return true;
}

CMD:pickupcreate(playerid, params[])
{
    new modelid, type, world;
    if (!PickupPg_ReadNew(playerid, params, "pickupcreate", modelid, type, world)) return 1;
    if (PickupPg_CountPickups(playerid) >= PICKUPPG_MAX_PICKUPS)
    {
        return SendErrorMessage(playerid, "You already have %d pickups. /pickupdestroy one or /pickupcleanup.", PICKUPPG_MAX_PICKUPS);
    }
    new Float:x, Float:y, Float:z;
    PickupPg_GetSpawnPos(playerid, x, y, z);
    new const pickupid = PickupPg_Create(playerid, modelid, type, x, y, z, world);
    if (pickupid == INVALID_PICKUP)
    {
        return SendErrorMessage(playerid, "CreatePickup failed: the pickup pool is full.");
    }
    SendSuccessMessage(playerid, "Pickup %d (model %d, type %d, world %d) created next to you.", pickupid, modelid, type, world);
    return 1;
}

CMD:pickupstatic(playerid, params[])
{
    new modelid, type, world;
    if (!PickupPg_ReadNew(playerid, params, "pickupstatic", modelid, type, world)) return 1;
    if (PickupPg_CountPickups(playerid) >= PICKUPPG_MAX_PICKUPS)
    {
        return SendErrorMessage(playerid, "You already have %d pickups. /pickupdestroy one or /pickupcleanup.", PICKUPPG_MAX_PICKUPS);
    }
    new Float:x, Float:y, Float:z;
    PickupPg_GetSpawnPos(playerid, x, y, z);
    new const pickupid = PickupPg_AddStatic(playerid, modelid, type, x, y, z, world);
    if (pickupid == INVALID_PICKUP)
    {
        return SendErrorMessage(playerid, "AddStaticPickup failed.");
    }
    SendSuccessMessage(playerid, "Static pickup %d (model %d, type %d, world %d) added next to you.", pickupid, modelid, type, world);
    return 1;
}

CMD:pickupdestroy(playerid, params[])
{
    new pickupid;
    if (sscanf(params, "i", pickupid))
    {
        return SendUsageMessage(playerid, "/pickupdestroy [pickup id]");
    }
    if (!PickupPg_RequirePickup(playerid, pickupid)) return 1;
    PickupPg_Destroy(playerid, pickupid);
    SendSuccessMessage(playerid, "Pickup %d destroyed (IsValidPickup: %d).", pickupid, IsValidPickup(pickupid));
    return 1;
}

CMD:pickuplist(playerid, params[])
{
    SendInfoMessage(playerid, "Your pickups: %d of %d, player pickups: %d of %d", PickupPg_CountPickups(playerid), PICKUPPG_MAX_PICKUPS, PickupPg_CountPlayerPickups(playerid), PICKUPPG_MAX_PLAYER_PICKUPS);
    for (new slot; slot < PICKUPPG_MAX_PICKUPS; slot++)
    {
        new const pickupid = PickupPg_GetPickup(playerid, slot);
        if (pickupid != INVALID_PICKUP)
        {
            SendInfoMessage(playerid, "  Pickup %d: model %d, type %d, valid %d", pickupid, GetPickupModel(pickupid), GetPickupType(pickupid), IsValidPickup(pickupid));
        }
    }
    return 1;
}

CMD:pickupinfo(playerid, params[])
{
    new pickupid;
    if (sscanf(params, "i", pickupid))
    {
        return SendUsageMessage(playerid, "/pickupinfo [pickup id]");
    }
    if (!PickupPg_RequirePickup(playerid, pickupid)) return 1;
    new Float:x, Float:y, Float:z;
    GetPickupPos(pickupid, x, y, z);
    SendInfoMessage(playerid, "Pickup %d: valid %d, model %d, type %d, world %d, at %.2f, %.2f, %.2f", pickupid, IsValidPickup(pickupid), GetPickupModel(pickupid), GetPickupType(pickupid), GetPickupVirtualWorld(pickupid), x, y, z);
    SendInfoMessage(playerid, "For you: streamed in %d, hidden %d", IsPickupStreamedIn(playerid, pickupid), IsPickupHiddenForPlayer(playerid, pickupid));
    return 1;
}

CMD:pickuppos(playerid, params[])
{
    new pickupid, Float:x, Float:y, Float:z;
    if (sscanf(params, "i", pickupid))
    {
        return SendUsageMessage(playerid, "/pickuppos [pickup id] [x y z] (no position: here)");
    }
    if (!PickupPg_RequirePickup(playerid, pickupid)) return 1;
    if (sscanf(params, "{i}fff", x, y, z))
    {
        PickupPg_GetSpawnPos(playerid, x, y, z);
    }
    if (!PickupPg_IsCoord(x) || !PickupPg_IsCoord(y) || !PickupPg_IsCoord(z))
    {
        return SendErrorMessage(playerid, "Coordinates must be between -%.0f and %.0f.", PICKUPPG_MAX_COORD, PICKUPPG_MAX_COORD);
    }
    SetPickupPos(pickupid, x, y, z);
    SendSuccessMessage(playerid, "Pickup %d moved to %.2f, %.2f, %.2f.", pickupid, x, y, z);
    return 1;
}

CMD:pickupmodel(playerid, params[])
{
    new pickupid, modelid;
    if (sscanf(params, "ii", pickupid, modelid))
    {
        return SendUsageMessage(playerid, "/pickupmodel [pickup id] [model]");
    }
    if (!PickupPg_RequirePickup(playerid, pickupid)) return 1;
    if (!PickupPg_IsModel(modelid))
    {
        return SendErrorMessage(playerid, "Model must be between 0 and 19999.");
    }
    SetPickupModel(pickupid, modelid);
    SendSuccessMessage(playerid, "Pickup %d model: %d.", pickupid, GetPickupModel(pickupid));
    return 1;
}

CMD:pickuptype(playerid, params[])
{
    new pickupid, type;
    if (sscanf(params, "ii", pickupid, type))
    {
        return SendUsageMessage(playerid, "/pickuptype [pickup id] [type 0-23]");
    }
    if (!PickupPg_RequirePickup(playerid, pickupid)) return 1;
    if (!PickupPg_IsType(type))
    {
        return SendErrorMessage(playerid, "Type must be between 0 and %d.", PICKUPPG_MAX_TYPE);
    }
    SetPickupType(pickupid, type);
    SendSuccessMessage(playerid, "Pickup %d type: %d.", pickupid, GetPickupType(pickupid));
    return 1;
}

CMD:pickupworld(playerid, params[])
{
    new pickupid, world;
    if (sscanf(params, "ii", pickupid, world))
    {
        return SendUsageMessage(playerid, "/pickupworld [pickup id] [world, -1 all]");
    }
    if (!PickupPg_RequirePickup(playerid, pickupid)) return 1;
    if (!PickupPg_IsWorld(world))
    {
        return SendErrorMessage(playerid, "World must be -1 (all) or more.");
    }
    SetPickupVirtualWorld(pickupid, world);
    SendSuccessMessage(playerid, "Pickup %d world: %d.", pickupid, GetPickupVirtualWorld(pickupid));
    return 1;
}

CMD:pickuphide(playerid, params[])
{
    new pickupid;
    if (sscanf(params, "i", pickupid))
    {
        return SendUsageMessage(playerid, "/pickuphide [pickup id] (hides it for you only)");
    }
    if (!PickupPg_RequirePickup(playerid, pickupid)) return 1;
    HidePickupForPlayer(playerid, pickupid);
    SendSuccessMessage(playerid, "Pickup %d hidden for you: %d. /pickupshow %d brings it back.", pickupid, IsPickupHiddenForPlayer(playerid, pickupid), pickupid);
    return 1;
}

CMD:pickupshow(playerid, params[])
{
    new pickupid;
    if (sscanf(params, "i", pickupid))
    {
        return SendUsageMessage(playerid, "/pickupshow [pickup id]");
    }
    if (!PickupPg_RequirePickup(playerid, pickupid)) return 1;
    ShowPickupForPlayer(playerid, pickupid);
    SendSuccessMessage(playerid, "Pickup %d hidden for you: %d.", pickupid, IsPickupHiddenForPlayer(playerid, pickupid));
    return 1;
}

CMD:ppickupcreate(playerid, params[])
{
    new modelid, type, world;
    if (!PickupPg_ReadNew(playerid, params, "ppickupcreate", modelid, type, world)) return 1;
    if (PickupPg_CountPlayerPickups(playerid) >= PICKUPPG_MAX_PLAYER_PICKUPS)
    {
        return SendErrorMessage(playerid, "You already have %d player pickups. /ppickupdestroy one or /pickupcleanup.", PICKUPPG_MAX_PLAYER_PICKUPS);
    }
    new Float:x, Float:y, Float:z;
    PickupPg_GetSpawnPos(playerid, x, y, z);
    new const pickupid = PickupPg_CreatePlayer(playerid, modelid, type, x, y, z, world);
    if (pickupid == INVALID_PICKUP)
    {
        return SendErrorMessage(playerid, "CreatePlayerPickup failed.");
    }
    SendSuccessMessage(playerid, "Player pickup %d (model %d, type %d, world %d) created next to you.", pickupid, modelid, type, world);
    return 1;
}

CMD:ppickupdestroy(playerid, params[])
{
    new pickupid;
    if (sscanf(params, "i", pickupid))
    {
        return SendUsageMessage(playerid, "/ppickupdestroy [pickup id]");
    }
    if (!PickupPg_RequirePlayerPickup(playerid, pickupid)) return 1;
    PickupPg_DestroyPlayer(playerid, pickupid);
    SendSuccessMessage(playerid, "Player pickup %d destroyed (IsValidPlayerPickup: %d).", pickupid, IsValidPlayerPickup(playerid, pickupid));
    return 1;
}

CMD:ppickuplist(playerid, params[])
{
    SendInfoMessage(playerid, "Your player pickups: %d of %d", PickupPg_CountPlayerPickups(playerid), PICKUPPG_MAX_PLAYER_PICKUPS);
    for (new slot; slot < PICKUPPG_MAX_PLAYER_PICKUPS; slot++)
    {
        new const pickupid = PickupPg_GetPlayerPickup(playerid, slot);
        if (pickupid != INVALID_PICKUP)
        {
            SendInfoMessage(playerid, "  Player pickup %d: model %d, type %d, valid %d", pickupid, GetPlayerPickupModel(playerid, pickupid), GetPlayerPickupType(playerid, pickupid), IsValidPlayerPickup(playerid, pickupid));
        }
    }
    return 1;
}

CMD:ppickupinfo(playerid, params[])
{
    new pickupid;
    if (sscanf(params, "i", pickupid))
    {
        return SendUsageMessage(playerid, "/ppickupinfo [pickup id]");
    }
    if (!PickupPg_RequirePlayerPickup(playerid, pickupid)) return 1;
    new Float:x, Float:y, Float:z;
    GetPlayerPickupPos(playerid, pickupid, x, y, z);
    SendInfoMessage(playerid, "Player pickup %d: valid %d, model %d, type %d, world %d, at %.2f, %.2f, %.2f, streamed in %d", pickupid, IsValidPlayerPickup(playerid, pickupid), GetPlayerPickupModel(playerid, pickupid), GetPlayerPickupType(playerid, pickupid), GetPlayerPickupVirtualWorld(playerid, pickupid), x, y, z, IsPlayerPickupStreamedIn(playerid, pickupid));
    return 1;
}

CMD:ppickuppos(playerid, params[])
{
    new pickupid, Float:x, Float:y, Float:z;
    if (sscanf(params, "i", pickupid))
    {
        return SendUsageMessage(playerid, "/ppickuppos [pickup id] [x y z] (no position: here)");
    }
    if (!PickupPg_RequirePlayerPickup(playerid, pickupid)) return 1;
    if (sscanf(params, "{i}fff", x, y, z))
    {
        PickupPg_GetSpawnPos(playerid, x, y, z);
    }
    if (!PickupPg_IsCoord(x) || !PickupPg_IsCoord(y) || !PickupPg_IsCoord(z))
    {
        return SendErrorMessage(playerid, "Coordinates must be between -%.0f and %.0f.", PICKUPPG_MAX_COORD, PICKUPPG_MAX_COORD);
    }
    SetPlayerPickupPos(playerid, pickupid, x, y, z);
    SendSuccessMessage(playerid, "Player pickup %d moved to %.2f, %.2f, %.2f.", pickupid, x, y, z);
    return 1;
}

CMD:ppickupmodel(playerid, params[])
{
    new pickupid, modelid;
    if (sscanf(params, "ii", pickupid, modelid))
    {
        return SendUsageMessage(playerid, "/ppickupmodel [pickup id] [model]");
    }
    if (!PickupPg_RequirePlayerPickup(playerid, pickupid)) return 1;
    if (!PickupPg_IsModel(modelid))
    {
        return SendErrorMessage(playerid, "Model must be between 0 and 19999.");
    }
    SetPlayerPickupModel(playerid, pickupid, modelid);
    SendSuccessMessage(playerid, "Player pickup %d model: %d.", pickupid, GetPlayerPickupModel(playerid, pickupid));
    return 1;
}

CMD:ppickuptype(playerid, params[])
{
    new pickupid, type;
    if (sscanf(params, "ii", pickupid, type))
    {
        return SendUsageMessage(playerid, "/ppickuptype [pickup id] [type 0-23]");
    }
    if (!PickupPg_RequirePlayerPickup(playerid, pickupid)) return 1;
    if (!PickupPg_IsType(type))
    {
        return SendErrorMessage(playerid, "Type must be between 0 and %d.", PICKUPPG_MAX_TYPE);
    }
    SetPlayerPickupType(playerid, pickupid, type);
    SendSuccessMessage(playerid, "Player pickup %d type: %d.", pickupid, GetPlayerPickupType(playerid, pickupid));
    return 1;
}

CMD:ppickupworld(playerid, params[])
{
    new pickupid, world;
    if (sscanf(params, "ii", pickupid, world))
    {
        return SendUsageMessage(playerid, "/ppickupworld [pickup id] [world, -1 all]");
    }
    if (!PickupPg_RequirePlayerPickup(playerid, pickupid)) return 1;
    if (!PickupPg_IsWorld(world))
    {
        return SendErrorMessage(playerid, "World must be -1 (all) or more.");
    }
    SetPlayerPickupVirtualWorld(playerid, pickupid, world);
    SendSuccessMessage(playerid, "Player pickup %d world: %d.", pickupid, GetPlayerPickupVirtualWorld(playerid, pickupid));
    return 1;
}

CMD:pickupcleanup(playerid, params[])
{
    PickupPg_ReleaseAll(playerid);
    SendSuccessMessage(playerid, "Your pickups and player pickups were destroyed.");
    return 1;
}
