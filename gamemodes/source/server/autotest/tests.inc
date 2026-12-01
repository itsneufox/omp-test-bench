/*
    !        neufox's OMP Test Bench: Autotest Tests
    *        Created by itsneufox

    ?        Description:
             Runs the real autotest (NPCs work in the test server) and fails
             if any of its checks fail. It takes about 3.5 seconds.
*/
#include <pp_hooks>
hook OnTestBench()
{
    Test_CheckCommand("runautotest", ADMIN_LEVEL_ADMIN);

    Test_Check(!Autotest_IsRunning(), "autotest: not running before the test");
    Test_Check(Autotest_Start(), "autotest: starts");
    Test_Check(!Autotest_Start(), "autotest: can't start twice at once");
    Test_Check(Autotest_IsRunning(), "autotest: is running");
    Test_BeginAsync();
    return 0;
}

hook OnAutotestFinished(passed, failed)
{
    // Every check in api.inc: 4 setup checks and 13 in the stages.
    Test_Check(failed == 0, "autotest: every check passed (see [AUTO-TEST] lines)");
    Test_Check(passed == 17, "autotest: all 17 checks ran");
    Test_Check(!Autotest_IsRunning(), "autotest: stopped when finished");
    Test_Check(Autotest_GetNPC() == INVALID_NPC_ID, "autotest: cleaned up its NPC");
    Test_EndAsync();
    return 0;
}
