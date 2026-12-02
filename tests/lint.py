#!/usr/bin/env python3
"""Repository rules that the compiler can't check. CI runs this on every pull request."""
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "gamemodes/source"
ENTRY = SOURCE / "entry.inc"

# Modules from the original base script. The core scenarios in tests/ already
# cover them, so they don't need their own tests.inc. Every NEW module does.
LEGACY_MODULES = {
    "server/misc", "server/operation", "server/database", "server/vehicles",
    "player/variables", "player/accounts", "player/commands",
}

# Files that hold secrets or are build/runtime output. Never commit them.
FORBIDDEN = [
    (re.compile(r"(^|/)mysql\.ini$"), "database password file"),
    (re.compile(r"\.(amx|lst|asm)$"), "compiled output (CI compiles from source)"),
    (re.compile(r"(^|/)(log\.txt|crashinfo\.txt|bans\.json)$"), "server runtime file"),
    (re.compile(r"^logs/"), "server log"),
]

errors = []


def error(path, message):
    location = path.relative_to(ROOT).as_posix() if isinstance(path, Path) else path
    errors.append(f"{location}: {message}")


def tracked_files():
    try:
        result = subprocess.run(["git", "ls-files", "-z"], cwd=ROOT, capture_output=True, check=True)
    except (OSError, subprocess.CalledProcessError):
        return None
    return [name for name in result.stdout.decode().split("\0") if name]


def main():
    entry = ENTRY.read_text()
    included = []
    for match in re.finditer(r'^\s*#include\s+"(source/[^"]+)"', entry, re.M):
        target = ROOT / "gamemodes" / (match[1] + ".inc")
        if not target.is_file():
            error(ENTRY, f'#include "{match[1]}" points to a file that does not exist')
        if match[1].endswith("/main"):
            included.append(match[1][len("source/"):-len("/main")])

    modules = sorted(path.parent.relative_to(SOURCE).as_posix()
                     for area in ("server", "playground", "player")
                     for path in (SOURCE / area).glob("*/main.inc"))
    for module in modules:
        folder = SOURCE / module
        if module not in included:
            error(folder, "module folder is not listed in source/entry.inc (add its #include, or delete the folder)")
        if not (folder / "README.md").is_file():
            error(folder, "module needs a README.md explaining what it does and its functions")
        tests = folder / "tests.inc"
        if tests.is_file():
            if not re.search(r"^\s*hook\s+OnTestBench\s*\(\s*\)", tests.read_text(), re.M):
                error(tests, "tests.inc must contain `hook OnTestBench()` (see CONTRIBUTING.md)")
            elif "Test_Check(" not in tests.read_text():
                error(tests, "tests.inc must check something with Test_Check(...)")
        elif module not in LEGACY_MODULES:
            error(folder, "new modules need a tests.inc with at least one Test_Check (see CONTRIBUTING.md)")

    for path in SOURCE.rglob("*"):
        if not path.is_file() or "dependencies" in path.relative_to(SOURCE).parts:
            continue
        data = path.read_bytes()
        if path.suffix in (".inc", ".pwn", ".md"):
            if b"\r\n" in data:
                error(path, "uses Windows line endings (CRLF); save with LF")
            try:
                text = data.decode("utf-8")
            except UnicodeDecodeError:
                error(path, "is not valid UTF-8")
                continue
            for number, line in enumerate(text.splitlines(), 1):
                if re.match(r"\s*#pragma\s+(warning|disable)", line):
                    error(path, f"line {number}: don't silence compiler warnings, fix them")

    # The map editor (filterscripts/creator.pwn) keeps its maps in a world of
    # their own. Nothing else may put players, vehicles or NPCs in that world.
    creator = ROOT / "filterscripts/creator.pwn"
    if creator.is_file():
        match = re.search(r"^#define\s+CREATOR_VIRTUAL_WORLD\s+(\d+)", creator.read_text(), re.M)
        if not match or int(match[1]) == 0:
            error(creator, "must #define CREATOR_VIRTUAL_WORLD as a non-zero world")
        else:
            world = re.compile(r"(VirtualWorld|worldid|_VW\b|\bvw\b).*\b%s\b|\b%s\b.*(VirtualWorld|worldid|_VW\b|\bvw\b)" % (match[1], match[1]), re.I)
            for path in sorted([*SOURCE.rglob("*.inc"), *SOURCE.rglob("*.pwn"), *(ROOT / "filterscripts").glob("*.pwn"), *(ROOT / "tests").glob("*.pwn")]):
                if path == creator or "dependencies" in path.parts:
                    continue
                for number, line in enumerate(path.read_text(errors="replace").splitlines(), 1):
                    if world.search(line):
                        error(path, f"line {number}: virtual world {match[1]} belongs to the map editor (CREATOR_VIRTUAL_WORLD in filterscripts/creator.pwn)")

    files = tracked_files()
    if files is not None:
        for name in files:
            for pattern, reason in FORBIDDEN:
                if pattern.search(name):
                    error(name, f"must not be committed ({reason})")

    if errors:
        print(f"lint: {len(errors)} problem(s)")
        for line in errors:
            print("  " + line)
        return 1
    print(f"lint: OK ({len(modules)} modules, {sum((SOURCE / m / 'tests.inc').is_file() for m in modules)} with tests.inc)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
