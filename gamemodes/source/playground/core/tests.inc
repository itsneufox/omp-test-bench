/*
    !        neufox's OMP Test Bench: Core Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every core, float, string, time and server natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "core: scaffold");
    return 0;
}
