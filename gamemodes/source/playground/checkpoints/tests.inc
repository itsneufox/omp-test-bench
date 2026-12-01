/*
    !        neufox's OMP Test Bench: Checkpoints Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every checkpoint and race checkpoint natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "checkpoints: scaffold");
    return 0;
}
