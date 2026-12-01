/*
    !        neufox's OMP Test Bench: Pickups Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every pickup natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "pickups: scaffold");
    return 0;
}
