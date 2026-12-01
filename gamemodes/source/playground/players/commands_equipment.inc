/*
    !        neufox's OMP Test Bench: Players Commands (money, weapons, vehicles)
    *        Created by itsneufox

    ?        Description:
             On-screen money, weapons and ammo, and getting in and out of
             vehicles. Money here is only the number on screen: your account's
             money (Player_GetMoney) isn't changed, and your next spawn puts
             it back.
*/

CMD:mymoney(playerid, params[])
{
    new action[8], amount;
    if (isnull(params))
    {
        return SendInfoMessage(playerid, "GetPlayerMoney: %d (your account: %d). Change it: /mymoney give [amount] or /mymoney reset", GetPlayerMoney(playerid), Player_GetMoney(playerid));
    }
    if (sscanf(params, "s[8]I(0)", action, amount))
    {
        return SendUsageMessage(playerid, "/mymoney give [amount] or /mymoney reset (on screen only)");
    }
    if (!strcmp(action, "reset", true))
    {
        new const bool:result = ResetPlayerMoney(playerid);
        return SendSuccessMessage(playerid, "ResetPlayerMoney returned %d. GetPlayerMoney: %d.", _:result, GetPlayerMoney(playerid));
    }
    if (!strcmp(action, "give", true))
    {
        new const bool:result = GivePlayerMoney(playerid, amount);
        return SendSuccessMessage(playerid, "GivePlayerMoney(%d) returned %d. GetPlayerMoney: %d.", amount, _:result, GetPlayerMoney(playerid));
    }
    return SendUsageMessage(playerid, "/mymoney give [amount] or /mymoney reset (on screen only)");
}

CMD:mygiveweapon(playerid, params[])
{
    new weapon, ammo;
    if (sscanf(params, "iI(500)", weapon, ammo) || !(1 <= weapon <= 46) || (19 <= weapon <= 21) || !(0 <= ammo <= 30000))
    {
        return SendUsageMessage(playerid, "/mygiveweapon [weapon 1-46] [ammo 0-30000]");
    }
    new const bool:result = GivePlayerWeapon(playerid, WEAPON:weapon, ammo);
    SendSuccessMessage(playerid, "GivePlayerWeapon(%d, %d) returned %d.", weapon, ammo, _:result);
    return 1;
}

CMD:myremoveweapon(playerid, params[])
{
    new weapon;
    if (sscanf(params, "i", weapon) || !(0 <= weapon <= 46))
    {
        return SendUsageMessage(playerid, "/myremoveweapon [weapon 0-46]");
    }
    new const bool:result = RemovePlayerWeapon(playerid, WEAPON:weapon);
    SendSuccessMessage(playerid, "RemovePlayerWeapon(%d) returned %d.", weapon, _:result);
    return 1;
}

CMD:myresetweapons(playerid, params[])
{
    new const bool:result = ResetPlayerWeapons(playerid);
    SendSuccessMessage(playerid, "ResetPlayerWeapons returned %d.", _:result);
    return 1;
}

CMD:myammo(playerid, params[])
{
    new weapon, ammo;
    if (sscanf(params, "ii", weapon, ammo) || !(0 <= weapon <= 46) || !(0 <= ammo <= 30000))
    {
        return SendUsageMessage(playerid, "/myammo [weapon 0-46] [ammo 0-30000] (GetPlayerAmmo: %d)", GetPlayerAmmo(playerid));
    }
    new const bool:result = SetPlayerAmmo(playerid, WEAPON:weapon, ammo);
    SendSuccessMessage(playerid, "SetPlayerAmmo(%d, %d) returned %d.", weapon, ammo, _:result);
    return 1;
}

CMD:myarmweapon(playerid, params[])
{
    new weapon;
    if (sscanf(params, "i", weapon) || !(0 <= weapon <= 46))
    {
        return SendUsageMessage(playerid, "/myarmweapon [weapon 0-46] (one you already have)");
    }
    new const bool:result = SetPlayerArmedWeapon(playerid, WEAPON:weapon);
    SendSuccessMessage(playerid, "SetPlayerArmedWeapon(%d) returned %d.", weapon, _:result);
    return 1;
}

CMD:myweapons(playerid, params[])
{
    SendInfoMessage(playerid, "GetPlayerWeapon: %d, GetPlayerAmmo: %d, GetPlayerWeaponState: %d.", _:GetPlayerWeapon(playerid), GetPlayerAmmo(playerid), _:GetPlayerWeaponState(playerid));
    new line[144] = "GetPlayerWeaponData (slot: weapon/ammo):";
    for (new slot; slot < _:MAX_WEAPON_SLOTS; slot++)
    {
        new WEAPON:weapon, ammo;
        GetPlayerWeaponData(playerid, WEAPON_SLOT:slot, weapon, ammo);
        if (weapon != WEAPON_FIST || ammo != 0)
        {
            format(line, sizeof(line), "%s %d: %d/%d", line, slot, _:weapon, ammo);
        }
    }
    SendInfoMessage(playerid, "%s", line);
    return 1;
}

CMD:myenter(playerid, params[])
{
    new vehicleid, seat;
    if (sscanf(params, "iI(0)", vehicleid, seat) || !(0 <= seat <= 3))
    {
        return SendUsageMessage(playerid, "/myenter [vehicle ID] [seat 0-3] (PutPlayerInVehicle; /myvehicles lists yours)");
    }
    if (!IsValidVehicle(vehicleid))
    {
        return SendErrorMessage(playerid, "There's no vehicle %d.", vehicleid);
    }
    new const bool:result = PutPlayerInVehicle(playerid, vehicleid, seat);
    SendSuccessMessage(playerid, "PutPlayerInVehicle(%d, %d) returned %d.", vehicleid, seat, _:result);
    return 1;
}

CMD:myexit(playerid, params[])
{
    new bool:force;
    if (sscanf(params, "L(0)", force))
    {
        return SendUsageMessage(playerid, "/myexit [force 1 or 0] (RemovePlayerFromVehicle)");
    }
    new const bool:result = RemovePlayerFromVehicle(playerid, force);
    SendSuccessMessage(playerid, "RemovePlayerFromVehicle(force %d) returned %d.", _:force, _:result);
    return 1;
}

CMD:myseat(playerid, params[])
{
    new const vehicleid = GetPlayerVehicleID(playerid);
    SendInfoMessage(playerid, "GetPlayerVehicleID: %d, GetPlayerVehicleSeat: %d, IsPlayerInAnyVehicle: %d, IsPlayerInVehicle(%d): %d.", vehicleid, GetPlayerVehicleSeat(playerid), _:IsPlayerInAnyVehicle(playerid), vehicleid, _:IsPlayerInVehicle(playerid, vehicleid));
    return 1;
}
