/*
    !        neufox's OMP Test Bench: Core Playground Tests (core.inc, float.inc, maths)
    *        Created by itsneufox

    ?        Description:
             Called from tests.inc. Expected values come from the open.mp docs
             pages; where the server does something else the test says so.
*/
stock bool:Core_Near(const Float:a, const Float:b, const Float:epsilon = 0.0001)
{
    return floatabs(a - b) <= epsilon;
}

// Variable arguments, for numargs/getarg/setarg.
stock Core_TestVarArgs(...)
{
    Test_Check(numargs() == 4, "core: numargs counts the arguments passed (4)");
    // docs example: SomeFunc(1, 3, 3, 7) -> getarg(3) is 7
    Test_Check(getarg(0) == 1 && getarg(3) == 7, "core: getarg reads each argument");
    Test_Check(setarg(1, 0, 99), "core: setarg returns true for a valid argument");
    Test_Check(getarg(1) == 99, "core: setarg changes the argument (getarg reads 99)");
    // docs: 0 if the argument or the index is invalid. (An index far before
    // the argument is refused; a bad argument number isn't checked, see README.)
    Test_Check(!setarg(0, -200000000, 1), "core: setarg returns false for an invalid index");
    Test_Check(getarg(0) == 1, "core: a refused setarg changes nothing");
    return 1;
}

stock Core_TestEmptyArgs(...)
{
    return numargs();
}

stock Core_TestCore()
{
    Test_Check(heapspace() > 0, "core: heapspace is positive");
    new const before = heapspace();
    {
        // A big local array lives on the stack, which shares space with the heap.
        new big[1024];
        big[0] = 1;
        Test_Check(heapspace() < before && big[0] == 1, "core: heapspace shrinks while the stack grows");
    }

    Test_Check(funcidx("Core_Echo") >= 0, "core: funcidx finds a public function");
    Test_Check(funcidx("Core_NoSuchPublic") == -1, "core: funcidx is -1 for a missing function (docs)");
    Test_Check(funcidx("") == -1, "core: funcidx is -1 for an empty name");

    Core_TestVarArgs(1, 3, 3, 7);
    Test_Check(Core_TestEmptyArgs() == 0, "core: numargs is 0 with no arguments");

    Test_Check(tolower('A') == 'a' && tolower('z') == 'z' && tolower('1') == '1', "core: tolower");
    Test_Check(toupper('a') == 'A' && toupper('Z') == 'Z' && toupper('!') == '!', "core: toupper");
    Test_Check(swapchars(0x11223344) == 0x44332211, "core: swapchars reverses the bytes");
    Test_Check(swapchars(swapchars(0x12345678)) == 0x12345678 && swapchars(0) == 0, "core: swapchars twice gives the value back");

    new bool:in_range = true;
    for (new i; i < 200; i++)
    {
        new const value = random(10);
        if (!(0 <= value < 10)) in_range = false;
    }
    Test_Check(in_range, "core: random(10) stays in 0-9 (docs)");
    Test_Check(random(1) == 0, "core: random(1) is always 0");

    Test_Check(min(5, 10) == 5 && min(-3, 2) == -3 && min(7, 7) == 7, "core: min (docs example: min(5, 10) = 5)");
    Test_Check(max(5, 10) == 10 && max(-3, 2) == 2 && max(cellmin, cellmax) == cellmax, "core: max (docs example: max(5, 10) = 10)");
    // docs examples
    Test_Check(clamp(3, 5, 10) == 5 && clamp(7, 5, 10) == 7 && clamp(100, 5, 10) == 10, "core: clamp (docs examples)");
    Test_Check(clamp(cellmin) == cellmin && clamp(cellmax) == cellmax, "core: clamp default range is cellmin-cellmax");
    Test_Check(clamp(5, 5, 5) == 5, "core: clamp with min = max");

    // Integer properties (docs: setproperty(.name = "MyInteger", .value = 42)).
    setproperty(.name = "CoreTestInt", .value = 42);
    Test_Check(existproperty(.name = "CoreTestInt"), "core: existproperty is true after setproperty");
    Test_Check(getproperty(.name = "CoreTestInt") == 42, "core: getproperty reads the stored integer");
    setproperty(.name = "CoreTestInt", .value = -7);
    Test_Check(getproperty(.name = "CoreTestInt") == -7, "core: setproperty changes an existing property");
    Test_Check(deleteproperty(.name = "CoreTestInt") == -7, "core: deleteproperty returns the property's value (docs)");
    Test_Check(!existproperty(.name = "CoreTestInt"), "core: existproperty is false after deleteproperty");
    Test_Check(getproperty(.name = "CoreTestInt") == 0, "core: getproperty is 0 for a missing property (docs)");
    Test_Check(deleteproperty(.name = "CoreTestInt") == 0, "core: deleteproperty is 0 for a missing property (docs)");

    // String properties (docs example with ID 123984334 and ":)").
    new const key = 123984334 + 77;
    new packed[8], text[8];
    setproperty(0, "", key, ":)");
    Test_Check(existproperty(0, "", key), "core: existproperty finds a string property");
    getproperty(0, "", key, packed);
    Test_Check(ispacked(packed), "core: getproperty gives the string back packed (docs)");
    strunpack(text, packed);
    Test_Check(!strcmp(text, ":)"), "core: getproperty string round trip");
    // docs: returns the value of the property; for a string property that is its ID.
    Test_Check(deleteproperty(0, "", key) == key, "core: deleteproperty on a string property returns its ID");
    Test_Check(!existproperty(0, "", key), "core: the string property is gone");

    // Public variables.
    Core_PublicValue = 5;
    Test_Check(existpubvar("Core_PublicValue"), "core: existpubvar finds a public variable");
    Test_Check(!existpubvar("Core_NoSuchVariable"), "core: existpubvar is false for a missing one");
    Test_Check(getpubvar("Core_PublicValue") == 5, "core: getpubvar reads the value");
    Test_Check(setpubvar("Core_PublicValue", 9) == 5, "core: setpubvar returns the previous value (docs)");
    Test_Check(Core_PublicValue == 9 && getpubvar("Core_PublicValue") == 9, "core: setpubvar changes the variable");
    Test_Check(getpubvar("Core_NoSuchVariable") == 0 && setpubvar("Core_NoSuchVariable", 1) == 0, "core: get/setpubvar are 0 for a missing variable (docs)");
    Test_Check(numpubvars() >= 1, "core: numpubvars counts this script's public variables");
    Core_PublicValue = 0;
    return 1;
}

stock Core_TestFloat()
{
    Test_Check(float(52) == 52.0 && float(-3) == -3.0 && float(0) == 0.0, "float: float (docs example: 52 -> 52.0)");
    Test_Check(Core_Near(floatstr("6.9"), 6.9), "float: floatstr (docs example: \"6.9\")");
    Test_Check(Core_Near(strfloat("6.9"), 6.9), "float: strfloat is floatstr");
    Test_Check(floatstr("abc") == 0.0 && floatstr("") == 0.0, "float: floatstr of text that isn't a number is 0.0");
    Test_Check(floatstr("12abc") == 12.0 && floatstr("1e3") == 1000.0 && floatstr("-2.5") == -2.5, "float: floatstr reads the number at the start");

    // docs examples
    Test_Check(Core_Near(floatmul(2.3, 3.5), 8.05), "float: floatmul (2.3 * 3.5 = 8.05)");
    Test_Check(Core_Near(floatdiv(8.05, 3.5), 2.3), "float: floatdiv (8.05 / 3.5 = 2.3)");
    Test_Check(floatadd(2.0, 3.0) == 5.0 && floatsub(5.0, 2.0) == 3.0, "float: floatadd, floatsub (docs examples)");
    // Not in the docs: dividing by zero gives +infinity (format prints it as 0.000000).
    Test_Check(_:floatdiv(1.0, 0.0) == 0x7F800000 && !Core_IsFinite(floatdiv(1.0, 0.0)), "float: floatdiv by zero is +infinity");

    Test_Check(Core_Near(floatfract(3.14159), 0.14159), "float: floatfract (docs example: 3.14159 -> 0.14159)");
    Test_Check(floatfract(-3.75) == -0.75 && floatfract(5.0) == 0.0, "float: floatfract keeps the sign");

    // docs examples
    Test_Check(floatround(3.3, floatround_ceil) == 4, "float: floatround(3.3, ceil) = 4");
    Test_Check(floatround(50.996229) == 51 && floatround(270.0034) == 270, "float: floatround (docs examples 51 and 270)");
    // Floatround modes page: exactly .5 rounds upwards.
    Test_Check(floatround(3.5) == 4 && floatround(-3.5) == -3 && floatround(2.5) == 3 && floatround(-0.5) == 0, "float: floatround_round rounds .5 upwards");
    Test_Check(floatround(3.5, floatround_floor) == 3 && floatround(-3.5, floatround_floor) == -4, "float: floatround_floor");
    Test_Check(floatround(3.5, floatround_ceil) == 4 && floatround(-3.5, floatround_ceil) == -3, "float: floatround_ceil");
    Test_Check(floatround(3.7, floatround_tozero) == 3 && floatround(-3.7, floatround_tozero) == -3, "float: floatround_tozero");
    Test_Check(floatround(2.5, floatround_unbiased) == floatround(2.5) && floatround(-1.5, floatround_unbiased) == floatround(-1.5), "float: floatround_unbiased is the same as floatround_round (modes page)");

    // docs examples
    Test_Check(floatcmp(2.0, 2.0) == 0 && floatcmp(1.0, 2.0) == -1 && floatcmp(2.0, 1.0) == 1, "float: floatcmp (docs examples)");
    Test_Check(floatsqroot(25.0) == 5.0 && floatsqroot(0.0) == 0.0, "float: floatsqroot (docs example: 25 -> 5)");
    Test_Check(floatpower(2.0, 8.0) == 256.0, "float: floatpower (docs example: 2^8 = 256)");
    Test_Check(floatpower(2.0, -1.0) == 0.5 && floatpower(7.0, 0.0) == 1.0, "float: floatpower with zero and negative exponents (docs)");
    Test_Check(Core_Near(floatlog(15.0, 10.0), 1.176091), "float: floatlog (docs example: log10(15) = 1.2)");
    Test_Check(Core_Near(floatlog(8.0, 2.0), 3.0) && Core_Near(floatlog(100.0), 2.0), "float: floatlog with base 2 and the default base 10");

    Test_Check(Core_Near(floatsin(90.0, degrees), 1.0) && Core_Near(floatsin(1.5707963), 1.0) && Core_Near(floatsin(100.0, grades), 1.0), "float: floatsin in degrees, radians and grades");
    Test_Check(Core_Near(floatsin(30.0, degrees), 0.5), "float: floatsin(30 degrees) = 0.5");
    Test_Check(Core_Near(floatcos(90.0, degrees), 0.0) && Core_Near(floatcos(0.0), 1.0), "float: floatcos (docs example: cos 90 degrees = 0)");
    // docs example prints tan(30 degrees) with %.0f, which shows 1 (it's 0.577).
    Test_Check(Core_Near(floattan(30.0, degrees), 0.577350) && Core_Near(floattan(45.0, degrees), 1.0), "float: floattan");
    Test_Check(floatabs(47.0) == 47.0 && floatabs(-47.0) == 47.0 && floatabs(0.0) == 0.0, "float: floatabs (docs example)");

    // omp_core maths, in degrees.
    Test_Check(Core_Near(asin(0.5), 30.0) && Core_Near(asin(-1.0), -90.0) && Core_Near(asin(1.0), 90.0), "maths: asin gives degrees in -90 to 90 (docs)");
    Test_Check(Core_Near(acos(0.5), 60.0) && Core_Near(acos(-1.0), 180.0) && Core_Near(acos(1.0), 0.0), "maths: acos gives degrees in 0 to 180 (docs)");
    Test_Check(Core_Near(atan(1.0), 45.0) && Core_Near(atan(-1.0), -45.0), "maths: atan gives degrees (docs)");
    Test_Check(Core_Near(atan2(1.0, -1.0), 135.0) && Core_Near(atan2(-1.0, -1.0), -135.0) && Core_Near(atan2(0.0, 1.0), 0.0), "maths: atan2 uses both signs (docs: -180 to 180)");
    Test_Check(ASin(0.5) == asin(0.5) && ACos(0.5) == acos(0.5) && ATan(1.0) == atan(1.0) && ATan2(1.0, -1.0) == atan2(1.0, -1.0), "maths: ASin, ACos, ATan, ATan2 are the same natives");
    Test_Check(!Core_IsFinite(asin(2.0)), "maths: asin outside -1 to 1 is NaN");
    Test_Check(Core_Near(VectorSize(3.0, 4.0, 12.0), 13.0) && VectorSize(0.0, 0.0, 0.0) == 0.0 && Core_Near(VectorSize(-3.0, 0.0, 4.0), 5.0), "maths: VectorSize is the vector's length");
    return 1;
}
