// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/connections/connection.inc
/*
    Port: the studio keeps its projects in its own SQLite file,
    scriptfiles/tdstudio.db (upstream: textdrawStudio.db). Nothing goes
    into the gamemode's MySQL database. Upstream also checked GitHub for a
    newer version and renamed the server; both are left out.
*/


stock bool:Connection_Open(const file[] = TDS_DATABASE_FILE) {

    IDConnection = DB_Open(file);
    if(!IDConnection)
    {
        Logger("Could not open scriptfiles/%s; the studio is disabled.", file);
        return false;
    }

    // Prepare Tables
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "PRAGMA foreign_keys = ON;"));

    // Port: every edit is a write (and an undo snapshot); don't wait for the disk each time
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "PRAGMA journal_mode = WAL;"));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "PRAGMA synchronous = NORMAL;"));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableProjects));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableTextdraws));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableGroups));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableGroupsTextDraws));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableSprites));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableSpritesFavorites));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTablesColors));

    // Trash / Undo
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableTrash));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableUndoSteps));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableUndoTextdraws));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableUndoGroups));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableUndoGroupsTextDraws));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eTableUndoTrash));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eIndexTrashProject));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eIndexUndoStepsProject));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eIndexUndoTextdrawsStep));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eIndexUndoGroupsStep));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eIndexUndoGroupsTextStep));
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, eIndexUndoTrashStep));

    // Undo snapshots only matter while a project is open
    DB_FreeResultSet(DB_ExecuteQuery(IDConnection, "DELETE FROM undo_steps"));
    return true;
}

stock Connection_Close() {
    if(IDConnection)
        DB_Close(IDConnection);
    IDConnection = DB:0;
}
