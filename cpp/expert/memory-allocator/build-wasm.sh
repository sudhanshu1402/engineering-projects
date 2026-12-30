#!/bin/sh
set -eu
"${ZIG:-zig}" c++ -target wasm32-freestanding -std=c++17 -Oz -nostdlib -ffreestanding \
  -fno-exceptions -fno-rtti -Wl,--no-entry -Wl,--strip-all \
  -Wl,--export=reserve -Wl,--export=release -Wl,--export=blockCount \
  -Wl,--export=blockSize -Wl,--export=isFree wasm.cc -o "${1:-allocator.wasm}"
