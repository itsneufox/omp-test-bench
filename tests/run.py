#!/usr/bin/env python3
"""Compile and exercise production Pawn code in an isolated, offline open.mp VM."""
import argparse
import json
import os
from pathlib import Path
import re
import selectors
import shutil
import socket
import struct
import subprocess
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]
ENTRY = ROOT / "gamemodes/source/entry.inc"


def server_name():
    """SERVER_NAME from constants.inc, so renaming the server never breaks the smoke test."""
    constants = (ROOT / "gamemodes/source/server/misc/constants.inc").read_text()
    return re.search(r'#define\s+SERVER_NAME\s+"([^"]*)"', constants)[1]


def free_udp_port():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
        probe.bind(("127.0.0.1", 0))
        return probe.getsockname()[1]


def query_rules(port, timeout=3.0):
    """Ask the server for its rules the way a server browser does ('r' query)."""
    packet = b"SAMP" + bytes([127, 0, 0, 1]) + struct.pack("<H", port) + b"r"
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as client:
        client.settimeout(timeout)
        for _ in range(5):
            try:
                client.sendto(packet, ("127.0.0.1", port))
                data = client.recv(4096)
                break
            except (socket.timeout, ConnectionRefusedError):
                time.sleep(0.5)
        else:
            return None
    rules, offset = {}, 11
    count = struct.unpack_from("<H", data, offset)[0]
    offset += 2
    for _ in range(count):
        length = data[offset]
        name = data[offset + 1:offset + 1 + length].decode("latin-1")
        offset += 1 + length
        length = data[offset]
        rules[name] = data[offset + 1:offset + 1 + length].decode("latin-1")
        offset += 1 + length
    return rules


def module_tests():
    """Each module listed in entry.inc may ship a tests.inc; include them in load order."""
    found = []
    for match in re.finditer(r'^\s*#include\s+"source/([^"]+)/main"', ENTRY.read_text(), re.M):
        tests = ROOT / "gamemodes/source" / match[1] / "tests.inc"
        if tests.is_file():
            found.append(tests)
    return found


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--seed", type=int, default=723104)
    parser.add_argument("--iterations", type=int, default=10000)
    parser.add_argument("--qemu", action="store_true", help="Use qemu-i386 for the bundled 32-bit executables")
    parser.add_argument("--log", type=Path, help="Retain full server output")
    parser.add_argument("--smoke", action="store_true", help="Boot the unmodified production entry point with no database configured")
    args = parser.parse_args()
    if not 0 < args.seed <= 2147483647:
        parser.error("seed must be between 1 and 2147483647")
    if not 0 < args.iterations <= 1000000:
        parser.error("iterations must be between 1 and 1000000")
    emulator = [shutil.which("qemu-i386") or "qemu-i386"] if args.qemu else []
    with tempfile.TemporaryDirectory(prefix="basescript-fuzz-") as directory:
        work = Path(directory)
        (work / "gamemodes").mkdir()
        (work / "filterscripts").mkdir()
        (work / "scriptfiles").mkdir()
        (work / "components").mkdir()
        (work / "npcmodes").symlink_to(ROOT / "npcmodes")
        # The fuzz run needs no network listener: tests drive simulated players
        # inside the VM. The smoke test loads it on a localhost-only port so it
        # can query the server like a server browser.
        for component in (ROOT / "components" / "LINUX").rglob("*.so"):
            if component.name != "LegacyNetwork.so" or args.smoke:
                (work / "components" / component.name).symlink_to(component)
        for name in ("plugins", "log-core.so"):
            (work / name).symlink_to(ROOT / name)
        config = json.loads((ROOT / "config.json").read_text())
        config["pawn"]["main_scripts"] = ["fuzz"]
        # Filterscripts only run in the smoke test; the fuzz run stays deterministic.
        side_scripts = config["pawn"].get("side_scripts", [])
        config["pawn"]["side_scripts"] = side_scripts if args.smoke else []
        config["artwork"]["enable"] = False
        config["rcon"]["enable"] = False
        config["announce"] = False
        config["logging"]["enable"] = False
        query_port = None
        if not args.smoke:
            # Every module's tests run in the same tick and NPC_Destroy only frees
            # a slot on the next one, so the test run needs more bot slots than
            # production. The smoke test keeps the real config.
            config["max_bots"] = max(config.get("max_bots", 0), 40)
        if args.smoke:
            config["password"] = "smoke-password"
            query_port = free_udp_port()
            config["network"]["port"] = query_port
            config["network"]["bind"] = "127.0.0.1"
            config["enable_query"] = True
        (work / "config.json").write_text(json.dumps(config))
        # Generated include that pulls in every module's tests.inc (see CONTRIBUTING.md).
        tests = module_tests()
        # Pawn only includes one file called tests.inc, so the files are copied
        # into one include. #file and #line keep compiler errors pointing at
        # the real file and line.
        (work / "module_tests.inc").write_text("".join(
            '#include <pp_hooks>\n#line 0\n#file "%s"\n%s\n' % (path.as_posix(), path.read_text())
            for path in tests))
        if not args.smoke:
            print(f"[TEST] module test files: {len(tests)}")
            for path in tests:
                print(f"[TEST]   {path.relative_to(ROOT).as_posix()}")
        compiler_env = dict(os.environ, LD_LIBRARY_PATH=str(ROOT / "qawno"))
        compile_result = subprocess.run(
            emulator + [str(ROOT / "qawno/pawncc"), str(ROOT / ("gamemodes/basescript.pwn" if args.smoke else "tests/fuzz.pwn")),
                        "-Dgamemodes", "-i" + str(ROOT / "gamemodes"),
                        "-i" + str(ROOT / "gamemodes/source/dependencies"),
                        "-i" + str(ROOT / "qawno/include"),
                        "-i" + str(work),
                        "-o" + str(work / "gamemodes/fuzz.amx"),
                        "-;+", "-(+", "-d3", "-Z+", "-E",
                        "TEST_SEED=" + str(args.seed), "TEST_ITERATIONS=" + str(args.iterations)],
            cwd=ROOT, env=compiler_env, text=True, errors="replace", stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        print(compile_result.stdout, end="")
        if compile_result.returncode:
            return compile_result.returncode
        # Every filterscript must compile cleanly too, whether or not it's loaded.
        # Filterscripts share the gamemode's third-party includes (streamer, foreach).
        for script in sorted((ROOT / "filterscripts").glob("*.pwn")):
            result = subprocess.run(
                emulator + [str(ROOT / "qawno/pawncc"), str(script),
                            "-i" + str(ROOT / "gamemodes/source/dependencies"),
                            "-i" + str(ROOT / "qawno/include"),
                            "-o" + str(work / "filterscripts" / (script.stem + ".amx")),
                            "-;+", "-(+", "-d3", "-Z+", "-E"],
                cwd=ROOT, env=compiler_env, text=True, errors="replace", stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
            if result.returncode:
                print(result.stdout, end="")
                print(f"FAIL: {script.relative_to(ROOT).as_posix()} does not compile")
                return result.returncode
            print(f"[BUILD] {script.relative_to(ROOT).as_posix()}: OK")
        process = subprocess.Popen(emulator + [str(ROOT / "omp-server")], cwd=work,
                                   stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                   stderr=subprocess.STDOUT, text=True, errors="replace")
        prefix = ""
        loaded = server_name() + " loaded"
        try:
            if args.smoke:
                # Exercise a real gamemode restart, including OnGameModeExit,
                # and wait for the server's restart delay instead of guessing it.
                deadline = time.monotonic() + 30
                restarting = False
                with selectors.DefaultSelector() as selector:
                    selector.register(process.stdout, selectors.EVENT_READ)
                    while time.monotonic() < deadline and prefix.count(loaded) < 2:
                        if not selector.select(0.2):
                            if process.poll() is not None:
                                break
                            continue
                        chunk = os.read(process.stdout.fileno(), 65536)
                        if not chunk:
                            break
                        prefix += chunk.decode("utf-8", errors="replace")
                        if loaded in prefix and not restarting:
                            process.stdin.write("gmx\n")
                            process.stdin.flush()
                            restarting = True
                # Query after the restart, so the rules survived OnGameModeInit twice.
                rules = query_rules(query_port) if prefix.count(loaded) >= 2 else None
            output, _ = process.communicate("exit\n" if args.smoke else None, timeout=90)
            output = prefix + output
        except subprocess.TimeoutExpired:
            process.terminate()
            try:
                output, _ = process.communicate(timeout=5)
            except subprocess.TimeoutExpired:
                process.kill()
                output, _ = process.communicate()
            print("FAIL: test server timed out")
            print(output[-12000:])
            return 1
        if args.log:
            args.log.write_text(output)
        if args.smoke:
            checks = {
                "startup locked": "[SERVER] Locked: Starting" in output,
                "database failure locked": "[SERVER] Locked: Database offline" in output,
                "no unexpected unlock": "[SERVER] Unlocked." not in output,
                "configured password restored on gamemode exit": 'Setting server password to: "smoke-password"' in output,
                "gamemode restart completed": output.count(loaded) >= 2,
                "production entry point ran": loaded in output,
                "shell game tables created": re.search(r"\[SHELLGAME\] (\d+) of \1 tables created", output) is not None,
                "train NPCs joined (filterscripts/npc_trains)": output.count("[npc:join] TrainDriver") >= 5
                    if "filterscripts/npc_trains" in side_scripts else True,
                "map editor loaded (filterscripts/creator)": "Ultimate Creator v" in output
                    and "[creator] editor virtual world:" in output
                    if "filterscripts/creator" in side_scripts else True,
                # Its start-up self-test runs a simulated editor; see filterscripts/tdstudio.md
                "textdraw studio self-test passed (filterscripts/tdstudio)": re.search(r"\[TDSTUDIO\] Textdraw Studio .* self-test passed", output) is not None
                    if "filterscripts/tdstudio" in side_scripts else True,
                "query answers with build rules (server/build)": bool(rules)
                    and rules.get("build") == "dev" and "commit" in rules and "built" in rules,
                "textdraw limits from config.json applied": "Using custom textdraw limits: global {0}, player {1}.".format(
                    config["textdraw"]["global_limit"], config["textdraw"]["player_limit"]) in output if "textdraw" in config else True,
                "no runtime errors": not re.search(r"Run time error|AMX error|Failed to load|\[Error\]", output),
            }
            for description, passed in checks.items():
                print(f"[SMOKE] {'PASS' if passed else 'FAIL'}: {description}")
            if not all(checks.values()):
                print(output[-6000:])
                return 1
            return 0
        for line in output.splitlines():
            if "[TEST]" in line or "[debug]" in line or "[Error]" in line:
                print(line)
        passed = re.search(r"\[TEST\] PASS: (\d+) checks", output)
        if not passed or re.search(r"Run time error|AMX error|\[TEST\] FAIL", output):
            print(output[-6000:] if not passed else "Test failures detected")
            return 1
        return 0


if __name__ == "__main__":
    raise SystemExit(main())
