#!/usr/bin/env python3
"""Exercise production SQL templates in a disposable, socket-free MariaDB."""
import argparse
import ast
from pathlib import Path
import random
import re
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CONSTANTS = ROOT / "gamemodes/source/server/misc/constants.inc"
ADMIN_LEVEL = int(re.search(r"#define\s+ADMIN_LEVEL_ADMIN\s+\((\d+)\)", CONSTANTS.read_text())[1])
ACCOUNTS = ROOT / "gamemodes/source/player/accounts"
LITERAL = r'"(?:\\[\s\S]|[^"\\])*"'


def literal(source):
    return ast.literal_eval(source)


def template(filename, startswith):
    source = (ACCOUNTS / filename).read_text()
    patterns = re.findall(r"mysql_format\(Database_GetHandle\(\),\s*query,\s*sizeof\(query\),\s*(" + LITERAL + ")", source)
    matches = [literal(pattern) for pattern in patterns if literal(pattern).startswith(startswith)]
    if len(matches) != 1:
        raise ValueError(f"Expected exactly one {startswith!r} template in {filename}")
    return matches[0]


def escape(value):
    return str(value).replace("\\", "\\\\").replace("'", "\\'")


def render(pattern, *values):
    values = iter(values)

    def replace(match):
        value = next(values)
        return escape(value) if match[0] == "%e" else str(value)

    return re.sub(r"%[def]", replace, pattern)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--seed", type=int, default=723104)
    parser.add_argument("--cases", type=int, default=1000)
    args = parser.parse_args()
    if not 1 <= args.cases <= 10000:
        parser.error("cases must be between 1 and 10000")
    for command in ("mariadb-install-db", "mariadbd"):
        if not shutil.which(command):
            parser.error(f"{command} is required")
    rng = random.Random(args.seed)
    schema_source = (ACCOUNTS / "main.inc").read_text()
    schema = re.search(r"Database_Execute\(\s*(" + LITERAL + r")\s*\)", schema_source)
    if not schema:
        raise ValueError("Production account schema not found")
    schema = literal(schema[1])
    insert = template("player_register.inc", "INSERT INTO")
    promote = template("player_register.inc", "UPDATE")
    save = template("api.inc", "UPDATE `accounts` SET `admin`")
    password_update = template("api.inc", "UPDATE `accounts` SET `password`")
    last_login = template("player_login.inc", "UPDATE")
    lookup = template("main.inc", "SELECT `id`")
    load = template("player_login.inc", "SELECT *")
    password_load = template("api.inc", "SELECT `password`")
    password_hash = "$2b$04$" + "a" * 53
    statements = ["CREATE DATABASE basescript;", "USE basescript;",
                  "SET SESSION sql_mode='STRICT_ALL_TABLES';", schema + ";", schema + ";",
                  "CREATE TABLE assertions (ok INT NOT NULL CHECK (ok = 1));",
                  "CREATE TABLE login_readback (id INT, password CHAR(60));",
                  "CREATE TABLE password_readback (password CHAR(60));",
                  "CREATE TABLE account_readback LIKE accounts;"]
    assertions = 0
    for account_id in range(1, args.cases + 1):
        name = ("abcdefghijklmnopqrstuvwx" if account_id == 1 else
                f"p{account_id:06x}" + "".join(rng.choice("abCD09_%'\\[]") for _ in range(rng.randrange(18))))
        statements.append(render(insert, name, password_hash, 5000, 60) + ";")
        if account_id == 1:
            statements.append(render(promote, ADMIN_LEVEL) + ";")
            statements.append(f"INSERT INTO assertions SELECT (SELECT admin FROM accounts WHERE id=1)={ADMIN_LEVEL};")
            assertions += 1
        admin = rng.randrange(4)
        money, score = (rng.choice([-2147483648, 2147483647, rng.randint(-2147483648, 2147483647)]) for _ in range(2))
        skin = rng.choice([0, 60, 311])
        kills, deaths = rng.randrange(2147483648), rng.randrange(2147483648)
        x, y, z, angle = (round(rng.uniform(low, high), 4) for low, high in
                          [(-20000, 20000), (-20000, 20000), (-100, 10000), (0, 360)])
        interior = rng.randrange(19)
        statements.append(render(save, admin, money, score, skin, kills, deaths, x, y, z, angle, interior, account_id) + ";")
        changed_hash = "$2b$04$" + "b" * 53
        statements.append(render(password_update, changed_hash, account_id) + ";")
        statements.append(render(last_login, account_id) + ";")
        predicate = (f"id={account_id} AND name='{escape(name)}' AND password='{escape(changed_hash)}' "
                     f"AND admin={admin} AND money={money} AND score={score} AND skin={skin} "
                     f"AND kills={kills} AND deaths={deaths} AND interior={interior} "
                     f"AND ABS(pos_x-({x}))<0.01 AND ABS(pos_y-({y}))<0.01 "
                     f"AND ABS(pos_z-({z}))<0.01 AND ABS(pos_a-({angle}))<0.01 AND last_login IS NOT NULL")
        statements.append(f"INSERT INTO assertions SELECT (SELECT COUNT(*) FROM accounts WHERE {predicate})=1;")
        assertions += 1
        statements.append("INSERT INTO login_readback " + render(lookup, name) + ";")
        statements.append("INSERT INTO password_readback " + render(password_load, account_id) + ";")
        statements.append("INSERT INTO account_readback " + render(load, account_id) + ";")
    for table in ("accounts", "login_readback", "password_readback", "account_readback"):
        statements.append(f"INSERT INTO assertions SELECT COUNT(*)={args.cases} FROM {table};")
        assertions += 1

    with tempfile.TemporaryDirectory(prefix="basescript-sql-") as directory:
        work = Path(directory)
        data = work / "data"
        data.mkdir()
        init = subprocess.run(["mariadb-install-db", "--no-defaults", "--datadir=" + str(data),
                               "--auth-root-authentication-method=normal", "--skip-test-db"],
                              text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=30)
        if init.returncode:
            print(init.stdout)
            return 1

        def execute(sql):
            log = work / "error.log"
            offset = log.stat().st_size if log.exists() else 0
            result = subprocess.run(["mariadbd", "--no-defaults", "--datadir=" + str(data),
                                   "--bootstrap", "--skip-networking", "--log-error=" + str(work / "error.log")],
                                  input=sql + "\n", text=True, stdout=subprocess.PIPE,
                                  stderr=subprocess.STDOUT, timeout=30)
            if log.exists():
                result.stdout += log.read_bytes()[offset:].decode("utf-8", errors="replace")
            return result

        result = execute("\n".join(statements))
        if result.returncode:
            print(result.stdout[-6000:])
            print((work / "error.log").read_text()[-4000:])
            return 1
        # These failures must be enforced by the real schema, not by the fake transport.
        invalid = [
            ("assertion enforcement", "INSERT INTO assertions VALUES (0)", "4025"),
            ("duplicate name", render(insert, "abcdefghijklmnopqrstuvwx", password_hash, 5000, 60), "1062"),
            ("overlong name", render(insert, "x" * 25, password_hash, 5000, 60), "1406"),
            ("overlong hash", render(insert, "invalid_hash", "x" * 61, 5000, 60), "1406"),
        ]
        for description, query, code in invalid:
            result = execute("USE basescript;\nSET SESSION sql_mode='STRICT_ALL_TABLES';\n" + query + ";")
            if not result.returncode or code not in result.stdout:
                print(f"[SQL] FAIL: {description} did not produce expected database error {code}")
                print(result.stdout)
                return 1
            assertions += 1
        print(f"[SQL] PASS: seed={args.seed}, {args.cases} account round trips, {assertions} database assertions")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
