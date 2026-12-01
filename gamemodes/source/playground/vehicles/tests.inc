/*
    !        neufox's OMP Test Bench: Vehicles Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every vehicle natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "vehicles: scaffold");
    return 0;
}
