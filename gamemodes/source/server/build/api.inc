/*
    !        neufox's OMP Test Bench: Build Info API
    *        Created by itsneufox

    ?        Description:
             Which build is running. CI's release step generates
             build_info.inc (BUILD_TAG, BUILD_COMMIT, BUILD_DATE) and adds it
             to the include path; local builds fall back to "dev".
*/
// ==============================================================================================================================================================
#tryinclude <build_info>

#if !defined BUILD_TAG
    #define BUILD_TAG "dev"
#endif
#if !defined BUILD_COMMIT
    #define BUILD_COMMIT "local"
#endif
#if !defined BUILD_DATE
    #define BUILD_DATE "unknown"
#endif

// Query rule names (shown in the server browser's rules list).
#define BUILD_RULE_TAG    "build"
#define BUILD_RULE_COMMIT "commit"
#define BUILD_RULE_DATE   "built"

stock Build_GetTag(output[], size = sizeof(output))
{
    return strcopy(output, BUILD_TAG, size);
}

stock Build_GetCommit(output[], size = sizeof(output))
{
    return strcopy(output, BUILD_COMMIT, size);
}

stock Build_GetDate(output[], size = sizeof(output))
{
    return strcopy(output, BUILD_DATE, size);
}

// Adds (or updates) the build rules in the server query.
stock bool:Build_PublishRules()
{
    new bool:ok = true;
    if (IsValidServerRule(BUILD_RULE_TAG))
    {
        ok = SetServerRule(BUILD_RULE_TAG, BUILD_TAG) && ok;
        ok = SetServerRule(BUILD_RULE_COMMIT, BUILD_COMMIT) && ok;
        ok = SetServerRule(BUILD_RULE_DATE, BUILD_DATE) && ok;
    }
    else
    {
        ok = AddServerRule(BUILD_RULE_TAG, BUILD_TAG) && ok;
        ok = AddServerRule(BUILD_RULE_COMMIT, BUILD_COMMIT) && ok;
        ok = AddServerRule(BUILD_RULE_DATE, BUILD_DATE) && ok;
    }
    return ok;
}
