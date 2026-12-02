#!/usr/bin/env python3
"""Every native in the bundled includes must be exercised by a test.

A native counts as covered when its name is called in a module's tests.inc
(or tests_*.inc)
or in tests/*.inc / tests/*.pwn. Natives that can't be tested without a
real game client go in tests/coverage_allow/<area>.txt with a reason.

  python3 tests/coverage.py            fail on uncovered natives
  python3 tests/coverage.py --report   list coverage per include file
"""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
INCLUDES = ROOT / "qawno/include"
ALLOW = ROOT / "tests/coverage_allow"  # one <area>.txt per area: "Native reason"
# The open.mp includes plus the Pawn core libraries they build on.
FILES = sorted({p.name for p in INCLUDES.glob("omp_*.inc")} |
               {"core.inc", "float.inc", "string.inc", "time.inc", "file.inc", "args.inc", "console.inc"})
NATIVE = re.compile(r"^\s*native\s+(?:[A-Za-z_][A-Za-z0-9_]*:)?([A-Za-z_][A-Za-z0-9_]*)\s*\(", re.M)
CALL = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(")
# `native NewName(...) = OldName;` declares two spellings of one server native.
ALIAS = re.compile(r"^\s*native\s+(?:[A-Za-z_][A-Za-z0-9_]*:)?([A-Za-z_][A-Za-z0-9_]*)\s*\([^;]*?\)\s*=\s*([A-Za-z_][A-Za-z0-9_]*)\s*;", re.M | re.S)


def aliases():
    """Groups of names that are the same server native (deprecated spellings)."""
    pairs = []
    # The bundled includes, plus local names modules declare for a native
    # (e.g. `native Mod_Native(...) = RealNative;` to reach a deprecated spelling).
    paths = [INCLUDES / name for name in FILES] + list((ROOT / "gamemodes/source").rglob("*.inc"))
    for path in paths:
        if path.is_file():
            source = re.sub(r"/\*.*?\*/|//[^\n]*", "", path.read_text(errors="replace"), flags=re.S)
            pairs += ALIAS.findall(source)
    group = {}
    for a, b in pairs:
        merged = group.get(a, {a}) | group.get(b, {b})
        for member in merged:
            group[member] = merged
    return group


def natives():
    found = {}
    for name in FILES:
        path = INCLUDES / name
        if path.is_file():
            # Skip comments: the includes' Pawno native lists ("native # Core();")
            # are section headings, not natives.
            source = re.sub(r"/\*.*?\*/|//[^\n]*", "", path.read_text(errors="replace"), flags=re.S)
            for native in NATIVE.findall(source):
                if not native.startswith("_"):
                    found.setdefault(native, name)
    return found


def tested():
    # tests.inc, plus tests_*.inc files a module splits its tests into.
    sources = list((ROOT / "gamemodes/source").rglob("tests.inc")) + list((ROOT / "gamemodes/source").rglob("tests_*.inc"))
    sources += list((ROOT / "tests").glob("*.inc")) + list((ROOT / "tests").glob("*.pwn"))
    names = set()
    for path in sources:
        # Strip strings first (so a test description never counts as a call), then comments.
        text = re.sub(r'"(?:\\.|[^"\\\n])*"', '""', path.read_text(errors="replace"))
        text = re.sub(r"//[^\n]*|/\*.*?\*/", "", text, flags=re.S)
        names |= set(CALL.findall(text))
    return names


def allowed():
    entries = {}
    for path in sorted(ALLOW.glob("*.txt")):
        for line in path.read_text().splitlines():
            line = line.strip()
            if line and not line.startswith("#"):
                name, _, reason = line.partition(" ")
                entries[name] = reason.strip()
    return entries


def main():
    all_natives, covered, allow = natives(), tested(), allowed()
    # Testing one spelling of a native covers its other spellings.
    for members in aliases().values():
        if members & covered:
            covered |= members
    missing = sorted((f, n) for n, f in all_natives.items() if n not in covered and n not in allow)
    stale = sorted(n for n in allow if n not in all_natives or n in covered)
    no_reason = sorted(n for n, reason in allow.items() if not reason)

    if "--report" in sys.argv:
        for name in FILES:
            in_file = [n for n, f in all_natives.items() if f == name]
            if in_file:
                done = sum(n in covered for n in in_file)
                skipped = sum(n in allow and n not in covered for n in in_file)
                print(f"{name:22} {done:4}/{len(in_file):<4} tested  {skipped:3} allowed")

    problems = 0
    if missing:
        problems += len(missing)
        print(f"coverage: {len(missing)} native(s) not used by any test:")
        for file, name in missing[:60]:
            print(f"  {file}: {name}")
        if len(missing) > 60:
            print(f"  ... and {len(missing) - 60} more")
    if stale:
        problems += len(stale)
        print("coverage: remove from tests/coverage_allow/ (tested now, or not a native):")
        for name in stale:
            print(f"  {name}")
    if no_reason:
        problems += len(no_reason)
        print("coverage: give a reason in tests/coverage_allow/ for:", ", ".join(no_reason))
    if problems:
        return 1
    print(f"coverage: OK ({len(all_natives) - len(allow)} of {len(all_natives)} natives tested, {len(allow)} allowed)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
