/*
    !        neufox's OMP Test Bench: Clock Tests
    *        Created by itsneufox

    ?        Description:
             An example module test file. CI runs every module's tests.inc
             automatically (see CONTRIBUTING.md). Copy this layout for yours:

               - hook OnTestBench and return 0 so the next module's tests run too
               - call Test_Check(condition, "what should be true") for each check
               - player 0 is a simulated, connected, logged-in regular player
               - leave things how you found them (here: the clock time)
*/
#include <pp_hooks>
hook OnTestBench()
{
    new const hour = Clock_GetHour(), minute = Clock_GetMinute();

    Test_Check(Clock_SetTime(12, 30), "clock: valid time is accepted");
    Test_Check(Clock_GetHour() == 12 && Clock_GetMinute() == 30, "clock: set time is stored");

    Test_Check(!Clock_SetTime(24, 0), "clock: hour 24 is rejected");
    Test_Check(!Clock_SetTime(-1, 0), "clock: negative hour is rejected");
    Test_Check(Clock_GetHour() == 12 && Clock_GetMinute() == 30, "clock: rejected time leaves the clock alone");

    Clock_SetTime(23, 59);
    Clock_Tick();
    Test_Check(Clock_GetHour() == 0 && Clock_GetMinute() == 0, "clock: 23:59 rolls over to 00:00");

    Clock_SetTime(hour, minute);
    return 0;
}
