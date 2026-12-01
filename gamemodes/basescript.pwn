/*
    !        neufox's Base Script: Gamemode Entry Point
    *        Created by itsneufox

    ?        Description:
             This is the file you compile. It does almost nothing on its own:
             all of the real code lives in "source/" and is loaded through
             "source/entry.inc", which lists every module in load order.

             New here? Read README.md in the project root first, then open
             source/entry.inc to see how the modules fit together.
*/
#define BASESCRIPT_ENTRYPOINT (1)
#include "source/entry"

main()
{
    print(" ");
    print("  ---------------------------------------");
    print("   " SERVER_NAME " loaded");
    print("  ---------------------------------------");
    print(" ");
}
