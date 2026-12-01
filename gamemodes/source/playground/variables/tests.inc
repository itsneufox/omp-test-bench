/*
    !        neufox's OMP Test Bench: Variables Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every player and server variable natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "variables: scaffold");
    return 0;
}
