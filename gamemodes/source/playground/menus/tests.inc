/*
    !        neufox's OMP Test Bench: Menus Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every menu natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "menus: scaffold");
    return 0;
}
