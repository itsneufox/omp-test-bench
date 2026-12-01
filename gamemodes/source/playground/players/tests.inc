/*
    !        neufox's OMP Test Bench: Players Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every player natives (state, position, camera, weapons, ...) against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "players: scaffold");
    return 0;
}
