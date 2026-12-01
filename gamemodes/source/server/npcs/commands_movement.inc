/*
    !        neufox's OMP Test Bench: NPC Commands (movement)
    *        Created by itsneufox

    ?        Description:
             Movement: moving, patrol paths, recordings and navigation nodes.

             Recordings and nodes are shared by the whole server, so loading and
             unloading recordings and opening and closing nodes need a moderator.

             Most commands act on your tracked NPC (see api.inc).
*/

CMD:createpatrol(playerid, params[])
{
    Npc_DestroyPatrolPath(playerid);
    new pathid = NPC_CreatePath();
    if (pathid == INVALID_PATH_ID)
    {
        return SendErrorMessage(playerid, "Failed to create a patrol path.");
    }
    Npc_SetPatrolPath(playerid, pathid);

    SendSuccessMessage(playerid, "Created a patrol path %d", Npc_GetPatrolPath(playerid));

    return 1;
}

CMD:clearpatrol(playerid, params[])
{
    if (!NPC_IsValidPath(Npc_GetPatrolPath(playerid)))
    {
        return SendErrorMessage(playerid, "No valid patrol path. Use /createpatrol first.");
    }

    // Get the number of points before clearing
    new count = NPC_GetPathPointCount(Npc_GetPatrolPath(playerid));

    // Try to clear the path
    if (NPC_ClearPath(Npc_GetPatrolPath(playerid)))
    {
        SendSuccessMessage(playerid, "Cleared path %d (%d points removed)", Npc_GetPatrolPath(playerid), count);
    }
    else
    {
        SendErrorMessage(playerid, "Failed to clear path");
    }

    return 1;
}

CMD:deletepatrol(playerid, params[])
{
    // Check if path is valid first
    if (!NPC_IsValidPath(Npc_GetPatrolPath(playerid)))
    {
        SendErrorMessage(playerid, "No valid patrol path to delete.");
        return 1;
    }

    // Get how many points were in it
    new count = NPC_GetPathPointCount(Npc_GetPatrolPath(playerid));

    // Try to destroy it
    if (NPC_DestroyPath(Npc_GetPatrolPath(playerid)))
    {
        SendSuccessMessage(playerid, "Destroyed path %d (%d points removed).", Npc_GetPatrolPath(playerid), count);

        // Reset player's path variable since it's now invalid
        Npc_SetPatrolPath(playerid, INVALID_PATH_ID);
        Npc_StopPatrolTimer(playerid);
    }
    else
    {
        SendErrorMessage(playerid, "Failed to destroy patrol path.");
    }

    return 1;
}

CMD:addpatrolpos(playerid, params[])
{
    if (!NPC_IsValidPath(Npc_GetPatrolPath(playerid)))
    {
        return SendErrorMessage(playerid, "No valid patrol path. Use /createpatrol first.");
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    // Try to add patrol point
    if (NPC_AddPointToPath(Npc_GetPatrolPath(playerid), x, y, z, 1.5))
    {
        SendSuccessMessage(playerid, "Added point to path %d at your current location", Npc_GetPatrolPath(playerid));
    }
    else
    {
        SendErrorMessage(playerid, "Failed add point to path");
    }
    return 1;
}

CMD:removepatrolpoint(playerid, params[])
{
    if (!NPC_IsValidPath(Npc_GetPatrolPath(playerid)))
    {
        SendErrorMessage(playerid, "No valid patrol path. Use /createpatrol first.");
        return 1;
    }

    new pointIndex;
    if (sscanf(params, "i", pointIndex))
        return SendUsageMessage(playerid, "/removepatrolpoint [point index]");
    new totalPoints = NPC_GetPathPointCount(Npc_GetPatrolPath(playerid));

    if (pointIndex < 0 || pointIndex >= totalPoints)
    {
        SendErrorMessage(playerid, "Invalid point index. Valid range: 0-%d", totalPoints - 1);
        return 1;
    }

    if (NPC_RemovePointFromPath(Npc_GetPatrolPath(playerid), pointIndex))
    {
        SendSuccessMessage(playerid, "Removed point %d from path %d (now has %d points)", pointIndex, Npc_GetPatrolPath(playerid), totalPoints - 1);
    }
    else
    {
        SendErrorMessage(playerid, "Failed to remove point %d from path", pointIndex);
    }
    return 1;
}

CMD:startpatrol(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;
    if (NPC_IsValidPath(Npc_GetPatrolPath(playerid)))
    {
        new count = NPC_GetPathPointCount(Npc_GetPatrolPath(playerid));
        NPC_MoveByPath(npcid, Npc_GetPatrolPath(playerid), NPC_MOVE_TYPE_WALK);
        SendSuccessMessage(playerid, "NPC %d started patrol route with %d points", npcid, count);

        Npc_StartPatrolTimer(playerid);
    }
    else
    {
        SendErrorMessage(playerid, "Failed to start patrol route");
    }
    return 1;
}

CMD:startplayback(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new name[NPC_RECORD_NAME_LENGTH];
    if (sscanf(params, "s[" #NPC_RECORD_NAME_LENGTH "]", name))
        return SendUsageMessage(playerid, "/startplayback [recording name]");

    if (!Npc_IsValidRecordName(name))
        return SendErrorMessage(playerid, "Recording names may only use letters, numbers, _ and -.");

    new Float:x, Float:y, Float:z;
    NPC_GetPos(npcid, x, y, z);

    if (NPC_StartPlayback(npcid, name, true, x, y, z, 0.0, 0.0, 0.0))
        SendSuccessMessage(playerid, "NPC %d started playback: %s", npcid, name);
    else
        SendErrorMessage(playerid, "Failed to start playback for NPC %d", npcid);
    return 1;
}

CMD:startplaybackex(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new recordId;
    if (sscanf(params, "i", recordId))
        return SendUsageMessage(playerid, "/startplaybackex [record id]");

    new Float:x, Float:y, Float:z;
    NPC_GetPos(npcid, x, y, z);

    new bool:success = NPC_StartPlaybackEx(npcid, recordId, true, x, y, z, 0.0, 0.0, 0.0);

    if (success)
        SendSuccessMessage(playerid, "NPC %d started playback with record ID: %d", npcid, recordId);
    else
        SendErrorMessage(playerid, "Failed to start playback for NPC %d with record ID %d", npcid, recordId);

    return 1;
}

CMD:stopplayback(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:success = NPC_StopPlayback(npcid);
    SendSuccessMessage(playerid, "NPC %d playback stopped: %s", npcid, success ? "Success" : "Failed");
    return 1;
}

CMD:pauseplayback(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new value;
    if (sscanf(params, "i", value))
        return SendUsageMessage(playerid, "/pauseplayback [1 or 0]");
    new bool:pause = value != 0;

    NPC_PausePlayback(npcid, pause);
    SendSuccessMessage(playerid, "NPC %d playback %s.", npcid, pause ? "paused" : "resumed");
    return 1;
}

flags:npcloadrecord(ADMIN_LEVEL_MODERATOR)
CMD:npcloadrecord(playerid, params[])
{
    new name[NPC_RECORD_NAME_LENGTH];
    if (sscanf(params, "s[" #NPC_RECORD_NAME_LENGTH "]", name))
        return SendUsageMessage(playerid, "/npcloadrecord [recording name]");

    if (!Npc_IsValidRecordName(name))
        return SendErrorMessage(playerid, "Recording names may only use letters, numbers, _ and -.");

    // Only files in npcmodes/recordings/ can be loaded.
    new filepath[64 + NPC_RECORD_NAME_LENGTH];
    format(filepath, sizeof(filepath), "npcmodes/recordings/%s.rec", name);

    new const recordid = NPC_LoadRecord(filepath);
    if (recordid == INVALID_RECORD_ID)
        SendErrorMessage(playerid, "Failed to load record from: %s", filepath);
    else
        SendSuccessMessage(playerid, "Record loaded from %s with ID: %d", filepath, recordid);
    return 1;
}

flags:npcunloadrecord(ADMIN_LEVEL_MODERATOR)
CMD:npcunloadrecord(playerid, params[])
{
    new recordid;
    if (sscanf(params, "i", recordid))
        return SendUsageMessage(playerid, "/npcunloadrecord [recordid]");

    new bool:success = NPC_UnloadRecord(recordid);

    if (success)
        SendSuccessMessage(playerid, "Record %d unloaded successfully", recordid);
    else
        SendErrorMessage(playerid, "Failed to unload record %d", recordid);
    return 1;
}

flags:npcunloadallrecords(ADMIN_LEVEL_MODERATOR)
CMD:npcunloadallrecords(playerid, params[])
{
    new bool:success = NPC_UnloadAllRecords();

    if (success)
        SendSuccessMessage(playerid, "All records unloaded successfully");
    else
        SendErrorMessage(playerid, "Failed to unload all records");
    return 1;
}

CMD:npcmove(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    NPC_Move(npcid, x, y, z, NPC_MOVE_TYPE_JOG, NPC_MOVE_SPEED_AUTO, 0.2);

    SendSuccessMessage(playerid, "NPC %d moving to your position (%.2f, %.2f, %.2f)", npcid, x, y, z);
    return 1;
}

CMD:npcmovetoplayer(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    NPC_MoveToPlayer(npcid, playerid, NPC_MOVE_TYPE_JOG, NPC_MOVE_SPEED_AUTO, 0.2, 500, false);

    SendSuccessMessage(playerid, "NPC %d now following you", npcid);
    return 1;
}

CMD:npcstopmove(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:success = NPC_StopMove(npcid);

    SendSuccessMessage(playerid, "NPC %d stop moving: %s", npcid, success ? "Success" : "Failed");
    return 1;
}

flags:npcopennode(ADMIN_LEVEL_MODERATOR)
CMD:npcopennode(playerid, params[])
{
    new nodeid;
    if (sscanf(params, "i", nodeid))
        return SendUsageMessage(playerid, "/npcopennode [nodeid]");

    if (nodeid < 0 || nodeid > 63)
        return SendErrorMessage(playerid, "Invalid node ID. Must be between 0 and 63.");

    new bool:success = NPC_OpenNode(nodeid);

    SendSuccessMessage(playerid, "Open node %d: %s", nodeid, success ? "Success" : "Failed");
    return 1;
}

flags:npcclosenode(ADMIN_LEVEL_MODERATOR)
CMD:npcclosenode(playerid, params[])
{
    new nodeid;
    if (sscanf(params, "i", nodeid))
        return SendUsageMessage(playerid, "/npcclosenode [nodeid]");

    if (nodeid < 0 || nodeid > 63)
        return SendErrorMessage(playerid, "Invalid node ID. Must be between 0 and 63.");

    new bool:success = NPC_CloseNode(nodeid);

    SendSuccessMessage(playerid, "Close node %d: %s", nodeid, success ? "Success" : "Failed");
    return 1;
}

CMD:npcpausenode(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:success = NPC_PausePlayingNode(npcid);

    SendSuccessMessage(playerid, "NPC %d pause node: %s", npcid, success ? "Success" : "Failed");
    return 1;
}

CMD:npcresumenode(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:success = NPC_ResumePlayingNode(npcid);

    SendSuccessMessage(playerid, "NPC %d resume node: %s", npcid, success ? "Success" : "Failed");
    return 1;
}

CMD:npcstopnode(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new bool:success = NPC_StopPlayingNode(npcid);

    SendSuccessMessage(playerid, "NPC %d stop node: %s", npcid, success ? "Success" : "Failed");
    return 1;
}

flags:npcsetnodepoint(ADMIN_LEVEL_MODERATOR)
CMD:npcsetnodepoint(playerid, params[])
{
    new nodeid, pointid;
    if (sscanf(params, "ii", nodeid, pointid))
        return SendUsageMessage(playerid, "/npcsetnodepoint [nodeid] [pointid]");

    if (nodeid < 0 || nodeid > 63)
        return SendErrorMessage(playerid, "Invalid node ID. Must be between 0 and 63.");

    new bool:success = NPC_SetNodePoint(nodeid, pointid);
    SendSuccessMessage(playerid, "Set node %d to point %d: %s", nodeid, pointid, success ? "Success" : "Failed");
    return 1;
}

CMD:npcchangenode(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new nodeid, linkid;
    if (sscanf(params, "ii", nodeid, linkid))
        return SendUsageMessage(playerid, "/npcchangenode [nodeid] [linkid]");

    if (nodeid < 0 || nodeid > 63)
        return SendErrorMessage(playerid, "Invalid node ID. Must be between 0 and 63.");

    NPC_ChangeNode(npcid, nodeid, linkid);
    SendSuccessMessage(playerid, "NPC %d changed to node %d via link %d", npcid, nodeid, linkid);
    return 1;
}

CMD:npcupdatenodepoint(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new pointid;
    if (sscanf(params, "i", pointid))
        return SendUsageMessage(playerid, "/npcupdatenodepoint [pointid]");

    new bool:success = NPC_UpdateNodePoint(npcid, pointid);

    SendSuccessMessage(playerid, "NPC %d update node point %d: %s", npcid, pointid, success ? "Success" : "Failed");
    return 1;
}

CMD:npcplaynode(playerid, params[])
{
    new const npcid = Npc_RequireTracked(playerid);
    if (npcid == INVALID_NPC_ID) return 1;

    new nodeid;
    if (sscanf(params, "i", nodeid))
        return SendUsageMessage(playerid, "/npcplaynode [nodeid]");

    if (nodeid < 0 || nodeid > 63)
        return SendErrorMessage(playerid, "Invalid node ID. Must be between 0 and 63.");

    new bool:success = NPC_PlayNode(npcid, nodeid, NPC_MOVE_TYPE_JOG, NPC_MOVE_SPEED_AUTO, 0.0, true);

    SendSuccessMessage(playerid, "NPC %d play node %d: %s", npcid, nodeid, success ? "Success" : "Failed");
    return 1;
}
