/*
    !        neufox's Base Script: Spawns Module
    *        Created by itsneufox

    ?        Description:
             GTA's class selection: players pick a skin (shown behind the
             login dialog), log in, then press Spawn. Sends them to a random
             spawn point after they die.
*/
// ==============================================================================================================================================================
#include "source/player/spawns/api"

#include <pp_hooks>

// A real callback is required here: a zero hook return continues the chain
// instead of vetoing the spawn request.
public OnPlayerRequestSpawn(playerid)
{
    if (!Player_IsLoggedIn(playerid))
    {
        SendErrorMessage(playerid, "Log in first, then press Spawn.");
        return 0;
    }

    // The skin they picked becomes their skin (saved to their account).
    new const skin = Spawn_GetClassSkin(Spawn_GetViewedClass(playerid));
    if (skin != -1)
    {
        Player_SetSkin(playerid, skin);
    }
    Spawn_PrepareSpawn(playerid);
    return 1;
}

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnGameModeInit()
{
    Spawn_AddClasses();
    return 0;
}

hook OnPlayerConnect(playerid)
{
    Spawn_SetViewedClass(playerid, -1);
    return 0;
}

// Called every time the player looks at another class (and when class
// selection first appears, which is also when the login dialog shows).
hook OnPlayerRequestClass(playerid, classid)
{
    if (IsPlayerNPC(playerid))
    {
        return 0;
    }
    Spawn_SetViewedClass(playerid, classid);
    Spawn_ShowClassPreview(playerid);
    return 0;
}

hook OnPlayerLogin(playerid, bool:is_new_account)
{
    #pragma unused is_new_account

    // They're still in class selection: let them pick a skin and spawn.
    Spawn_ReturnToClassSelection(playerid);
    SendInfoMessage(playerid, "Pick a skin with the arrows, then press Spawn.");
    return 0;
}

hook OnPlayerSpawn(playerid)
{
    // NPCs spawn too, but they never log in: leave them alone.
    if (IsPlayerNPC(playerid))
    {
        return 0;
    }

    if (!Player_IsLoggedIn(playerid))
    {
        Spawn_ShowLoginScreen(playerid);
        return 0;
    }

    SetPlayerInterior(playerid, Player_GetSavedInterior(playerid));
    SetPlayerVirtualWorld(playerid, 0);
    SetPlayerSkin(playerid, Player_GetSkin(playerid));

    // The money on screen resets on every spawn, so put the real amount back.
    Player_SetMoney(playerid, Player_GetMoney(playerid));
    Player_SetScore(playerid, Player_GetScore(playerid));
    return 0;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    #pragma unused killerid, reason
    if (IsPlayerNPC(playerid))
    {
        return 0;
    }

    // Respawn somewhere random (outside, so interior 0).
    new Float:x, Float:y, Float:z, Float:angle;
    Spawn_GetRandomPoint(x, y, z, angle);

    Spawn_SetNextSpawn(playerid, x, y, z, angle);
    Player_SetSavedPos(playerid, x, y, z, angle);
    Player_SetSavedInterior(playerid, 0);
    return 0;
}
