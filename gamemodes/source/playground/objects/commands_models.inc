/*
    !        neufox's OMP Test Bench: Object Commands (custom models)
    *        Created by itsneufox

    ?        Description:
             Custom models (artwork). They need artwork enabled in config.json
             and the .dff/.txd files in its models folder. A custom model
             can't be removed again, so the playground adds at most
             OBJPG_MAX_CUSTOM_MODELS of them and tells everyone.
*/

CMD:custommodel(playerid, params[])
{
    new modelid;
    if (sscanf(params, "i", modelid))
    {
        return SendUsageMessage(playerid, "/custommodel [model id]");
    }
    new dff[64], txd[64];
    new const bool:valid = IsValidCustomModel(modelid);
    new const bool:found = GetCustomModelPath(modelid, dff, sizeof(dff), txd, sizeof(txd));
    SendInfoMessage(playerid, "Model %d: custom %d, path found %d, dff \"%s\", txd \"%s\"", modelid, valid, found, dff, txd);
    return 1;
}

CMD:addcharmodel(playerid, params[])
{
    new baseid, newid, dff[33], txd[33];
    if (sscanf(params, "iis[33]s[33]", baseid, newid, dff, txd))
    {
        return SendUsageMessage(playerid, "/addcharmodel [base skin] [new id 20001-30000] [file.dff] [file.txd]");
    }
    if (!(0 <= baseid <= 311) || !(20001 <= newid <= 30000))
    {
        return SendErrorMessage(playerid, "Base skin 0-311, new skin ID 20001-30000.");
    }
    if (!ObjPg_IsModelFileName(dff, ".dff") || !ObjPg_IsModelFileName(txd, ".txd"))
    {
        return SendErrorMessage(playerid, "File names are a name of letters, digits, _ or - plus .dff / .txd (no folders).");
    }
    if (!ObjPg_CanAddCustomModel())
    {
        return SendErrorMessage(playerid, "The playground already added %d custom models (the limit).", OBJPG_MAX_CUSTOM_MODELS);
    }
    if (!AddCharModel(baseid, newid, dff, txd))
    {
        return SendErrorMessage(playerid, "AddCharModel failed (artwork off, ID used, or files not in the models folder).");
    }
    ObjPg_CountCustomModel();
    SendClientMessageToAll(COLOUR_WHITE, EMBED_BLUE "[INFO] " EMBED_WHITE "%s added custom skin %d (%s, %s).", ReturnPlayerName(playerid), newid, dff, txd);
    return 1;
}

CMD:addsimplemodel(playerid, params[])
{
    new world, baseid, newid, dff[33], txd[33], time_on, time_off;
    if (sscanf(params, "iiis[33]s[33]I(-1)I(-1)", world, baseid, newid, dff, txd, time_on, time_off))
    {
        return SendUsageMessage(playerid, "/addsimplemodel [world, -1 all] [base model] [new id -1000 to -30000] [file.dff] [file.txd] [hour on] [hour off]");
    }
    if (world < -1 || !(0 <= baseid <= 19999) || !(-30000 <= newid <= -1000))
    {
        return SendErrorMessage(playerid, "World -1 or more, base model 0-19999, new ID -1000 to -30000.");
    }
    new const bool:timed = time_on != -1 || time_off != -1;
    if (timed && (!(0 <= time_on <= 23) || !(0 <= time_off <= 23)))
    {
        return SendErrorMessage(playerid, "Hours are 0-23 (leave both out for an untimed model).");
    }
    if (!ObjPg_IsModelFileName(dff, ".dff") || !ObjPg_IsModelFileName(txd, ".txd"))
    {
        return SendErrorMessage(playerid, "File names are a name of letters, digits, _ or - plus .dff / .txd (no folders).");
    }
    if (!ObjPg_CanAddCustomModel())
    {
        return SendErrorMessage(playerid, "The playground already added %d custom models (the limit).", OBJPG_MAX_CUSTOM_MODELS);
    }
    new const bool:ok = timed
        ? AddSimpleModelTimed(world, baseid, newid, dff, txd, time_on, time_off)
        : AddSimpleModel(world, baseid, newid, dff, txd);
    if (!ok)
    {
        return SendErrorMessage(playerid, "%s failed (artwork off, ID used, or files not in the models folder).", timed ? "AddSimpleModelTimed" : "AddSimpleModel");
    }
    ObjPg_CountCustomModel();
    SendClientMessageToAll(COLOUR_WHITE, EMBED_BLUE "[INFO] " EMBED_WHITE "%s added custom model %d (%s, %s).", ReturnPlayerName(playerid), newid, dff, txd);
    return 1;
}

CMD:findmodelcrc(playerid, params[])
{
    new crc;
    if (sscanf(params, "x", crc))
    {
        return SendUsageMessage(playerid, "/findmodelcrc [crc, hex]");
    }
    new name[64];
    new const found = FindModelFileNameFromCRC(crc, name);
    SendInfoMessage(playerid, "FindModelFileNameFromCRC(0x%08x): %d \"%s\"", crc, found, name);
    return 1;
}

CMD:findtexturecrc(playerid, params[])
{
    new crc;
    if (sscanf(params, "x", crc))
    {
        return SendUsageMessage(playerid, "/findtexturecrc [crc, hex]");
    }
    new name[64];
    new const found = FindTextureFileNameFromCRC(crc, name);
    SendInfoMessage(playerid, "FindTextureFileNameFromCRC(0x%08x): %d \"%s\"", crc, found, name);
    return 1;
}

CMD:redirectdownload(playerid, params[])
{
    new url[128];
    if (sscanf(params, "s[128]", url))
    {
        return SendUsageMessage(playerid, "/redirectdownload [url] (only does something while you're downloading models)");
    }
    SendInfoMessage(playerid, "RedirectDownload: %d", RedirectDownload(playerid, url));
    return 1;
}
