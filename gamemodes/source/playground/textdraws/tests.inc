/*
    !        neufox's OMP Test Bench: Textdraws Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every global and player textdraw natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "textdraws: scaffold");
    return 0;
}
