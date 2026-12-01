#!/usr/bin/env sh
# Compiles gamemodes/basescript.pwn into gamemodes/basescript.amx (Linux).
cd "$(dirname "$0")" || exit 1
LD_LIBRARY_PATH="$PWD/qawno" ./qawno/pawncc "$PWD/gamemodes/basescript.pwn" \
    -Dgamemodes \
    -i"$PWD/gamemodes/source/dependencies" \
    -i"$PWD/qawno/include" \
    '-;+' '-(+' '-d3' '-Z+'
