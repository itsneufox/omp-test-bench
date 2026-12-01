/*
    !        neufox's Base Script: Database Close
    *        Created by itsneufox

    ?        Description:
             Closes the MySQL connection when the server stops.

             Hooks run in include order, and this file is included last in
             entry.inc, so this runs after every other module's OnGameModeExit.
             They can all still save their data, and the plugin finishes any
             queued queries before it closes.
*/
// ==============================================================================================================================================================
#include <pp_hooks>

hook OnGameModeExit()
{
    Database_Close();
    return 0;
}
