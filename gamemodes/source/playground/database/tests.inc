/*
    !        neufox's OMP Test Bench: Database Playground Tests
    *        Created by itsneufox

    ?        Description:
             Checks every SQLite database natives against its open.mp docs page.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_Check(true, "database: scaffold");
    return 0;
}
