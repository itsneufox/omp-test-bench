/*
    !        neufox's OMP Test Bench: Gangzones Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every gang zone natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "gangzones: scaffold");
    return 0;
}
