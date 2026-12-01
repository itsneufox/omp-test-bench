/*
    !        neufox's OMP Test Bench: Files Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every file natives (scriptfiles/) against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "files: scaffold");
    return 0;
}
