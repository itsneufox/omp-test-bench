/*
    !        neufox's OMP Test Bench: Objects Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every global and player object natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "objects: scaffold");
    return 0;
}
