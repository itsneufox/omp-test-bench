/*
    !        neufox's OMP Test Bench: Build Info Tests
    *        Created by itsneufox
*/
#include <pp_hooks>
hook OnTestBench()
{
    // Query rules need the network component, which this VM runs without.
    // `tests/run.py --smoke` queries a real server for them instead.
    Test_Check(!strcmp(BUILD_TAG, "dev"), "build: test builds are tagged dev");

    new value[64];
    Test_Check(Build_GetTag(value) > 0 && !strcmp(value, BUILD_TAG), "build: tag getter");
    Test_Check(Build_GetCommit(value) > 0 && !strcmp(value, BUILD_COMMIT), "build: commit getter");
    Test_Check(Build_GetDate(value) > 0 && !strcmp(value, BUILD_DATE), "build: date getter");

    new small[4];
    Build_GetDate(small);
    Test_Check(strlen(small) <= 3, "build: getter respects buffer size");
    return 0;
}
