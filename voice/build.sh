#!/bin/sh
# Builds web/voice.wasm: SVOX Pico (Apache-2.0, see NOTICE) with its German voice, callable from JavaScript.
# Runs on Ubuntu 24.04 with deb-src enabled: apt install dpkg-dev emscripten libttspico-data
set -eu
here=$(cd "$(dirname "$0")" && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
apt-get source svox
lib=$(echo "$work"/svox-*/pico/lib)
cp /usr/share/pico/lang/de-DE_ta.bin /usr/share/pico/lang/de-DE_gl0_sg.bin "$here"/lang.S .
emcc -c lang.S -o lang.o
emcc -O2 -w -I"$lib" -c "$here"/pico_web.c -o pico_web.o
emcc -O2 -w -Dfopen=pico_fopen -I"$lib" "$lib"/*.c pico_web.o lang.o -o "$here"/../web/voice.wasm \
  --no-entry -s STANDALONE_WASM=1 -s ALLOW_MEMORY_GROWTH=1
chmod 644 "$here"/../web/voice.wasm
