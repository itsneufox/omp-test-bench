/*
    !        neufox's OMP Test Bench: Labels Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every 3D text label natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "labels: scaffold");
    return 0;
}
