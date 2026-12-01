/*
    !        neufox's OMP Test Bench: Actors Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every actor natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "actors: scaffold");
    return 0;
}
