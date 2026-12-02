#!/usr/bin/env sh
# Builds dist/neufoxs-omp-test-bench.zip: everything a server owner needs, with
# the gamemode already compiled. Usage: .github/package.sh <version> [commit]
set -eu
cd "$(dirname "$0")/.."
version="${1:-local}"
commit="${2:-$(git rev-parse HEAD 2>/dev/null || echo unknown)}"
name="neufoxs-omp-test-bench"
stage="dist/$name"

rm -rf dist
mkdir -p "$stage"

# Build info for the query rules (server/build). Only release builds get one.
mkdir -p dist/build_info
short=$(printf '%.7s' "$commit")
built=$(date -u '+%Y-%m-%d %H:%M UTC')
printf '#define BUILD_TAG "%s"\n#define BUILD_COMMIT "%s"\n#define BUILD_DATE "%s"\n' \
    "$version" "$short" "$built" > dist/build_info/build_info.inc

# Compile with warnings as errors, straight into the staging folder.
mkdir -p "$stage/gamemodes"
LD_LIBRARY_PATH="$PWD/qawno" ./qawno/pawncc "$PWD/gamemodes/basescript.pwn" \
    -Dgamemodes \
    -i"$PWD/dist/build_info" \
    -i"$PWD/gamemodes/source/dependencies" \
    -i"$PWD/qawno/include" \
    -o"$PWD/$stage/gamemodes/basescript.amx" \
    '-;+' '-(+' '-d3' '-Z+' -E

# And every filterscript (config.json loads them by name).
mkdir -p "$stage/filterscripts"
for script in filterscripts/*.pwn; do
    [ -e "$script" ] || continue
    LD_LIBRARY_PATH="$PWD/qawno" ./qawno/pawncc "$PWD/$script" \
        -i"$PWD/gamemodes/source/dependencies" \
        -i"$PWD/qawno/include" \
        -o"$PWD/$stage/filterscripts/$(basename "$script" .pwn).amx" \
        '-;+' '-(+' '-d3' '-Z+' -E
done

# Everything tracked in git except development-only files.
git ls-files -z | tr '\0' '\n' | grep -v -E '^(\.github/|tests/|deploy/|\.vscode/|\.gitattributes$|\.gitignore$|CONTRIBUTING\.md$)' |
while IFS= read -r file; do
    mkdir -p "$stage/$(dirname "$file")"
    cp -p "$file" "$stage/$file"
done

# Works out of the box with a default local MySQL / XAMPP (root, no password).
cp mysql.ini.example "$stage/mysql.ini"
printf '%s\n%s\n' "$version" "$commit" > "$stage/VERSION.txt"

test -s "$stage/gamemodes/basescript.amx"
test -s "$stage/filterscripts/npc_trains.amx"
test -s "$stage/filterscripts/creator.amx"
test -s "$stage/filterscripts/tdstudio.amx"
(cd dist && zip -qr -9 "$name.zip" "$name")
echo "Built dist/$name.zip ($(du -h "dist/$name.zip" | cut -f1))"
