/*
    !        neufox's OMP Test Bench: Template Tests
    *        Created by itsneufox

    ?        Description:
             Tests for the template module. CI finds this file on its own once
             the module is in entry.inc. Rename Coins_ along with the module.

             Player 0 is a simulated, connected, logged-in regular player.
             MySQL is simulated too, so tests never need a real database.
*/
#include <pp_hooks>
hook OnTestBench()
{
    // Every command needs this: it checks the admin level the command asks
    // for and that it's blocked before login. CI fails if a command has none.
    Test_CheckCommand("coins", ADMIN_LEVEL_NONE);
    Test_CheckCommand("givecoins", ADMIN_LEVEL_ADMIN);

    Coins_Set(0, 0);
    Test_Check(Coins_Get(0) == 0, "coins: start at zero");

    Coins_Give(0, 25);
    Coins_Give(0, 17);
    Test_Check(Coins_Get(0) == 42, "coins: giving adds up");

    Coins_Give(0, -42);
    Test_Check(Coins_Get(0) == 0, "coins: negative amounts take coins away");

    // Run the commands with random input: CI fails on any runtime error.
    Test_FuzzCommand("coins");
    Test_FuzzCommand("givecoins");

    Coins_Set(0, 0);
    return 0;
}
