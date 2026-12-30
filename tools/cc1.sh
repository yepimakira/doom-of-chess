#!/bin/bash
o=build/o/$(basename "$1" .c).o; [ -f "$o" ] && [ ! "$1" -nt "$o" ] && exit 0
exec python3 -m ziglang cc --target=wasm32-wasi -Os -fno-vectorize -fno-slp-vectorize -fno-sanitize=all -mcpu=generic+bulk_memory+simd128 -Iengine -DDOOMGENERIC_RESX=320 -DDOOMGENERIC_RESY=200 -w -Wno-error=implicit-function-declaration -Wno-error=implicit-int -Wno-error=int-conversion -Wno-error=incompatible-pointer-types -c "$1" -o "$o"
