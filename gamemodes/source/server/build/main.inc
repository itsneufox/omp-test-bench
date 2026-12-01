/*
    !        neufox's OMP Test Bench: Build Info Module
    *        Created by itsneufox

    ?        Description:
             Publishes the running build as server query rules, so anyone can
             see which build a server runs from the server browser.
*/
// ==============================================================================================================================================================
#include "source/server/build/api"

#include <pp_hooks>

// ==============================================================================================================================================================
// Hooks
// ==============================================================================================================================================================
hook OnGameModeInit()
{
    Build_PublishRules();
    printf("  [BUILD] %s (%s), built %s", BUILD_TAG, BUILD_COMMIT, BUILD_DATE);
    return 0;
}
