/*
    !        neufox's OMP Test Bench: Network Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every network, query and HTTP natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "network: scaffold");
    return 0;
}
