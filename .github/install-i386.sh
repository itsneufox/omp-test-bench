#!/usr/bin/env sh
# The bundled open.mp server, compiler and plugins are 32-bit Linux programs.
set -eu
sudo dpkg --add-architecture i386
sudo apt-get update -q
sudo apt-get install -y -q --no-install-recommends libc6:i386 libstdc++6:i386 libgcc-s1:i386 libatomic1:i386
