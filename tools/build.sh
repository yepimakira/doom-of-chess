#!/bin/bash
# usage: build.sh   -> build/engine.wasm (ordinary arithmetic), build/chess.wasm (all arithmetic replaced)
cd "$(dirname "$0")/.."; mkdir -p build/o
ls engine/*.c | xargs -P4 -n1 bash tools/cc1.sh
python3 -m ziglang c++ --target=wasm32-wasi -O3 -mcpu=generic+bulk_memory+simd128 -fno-exceptions -fno-rtti -Isrc -c src/gates.cpp -o build/o/gates.o || exit 1
python3 -m ziglang cc -g --target=wasm32-wasi -Os -mexec-model=reactor -Wl,--export-dynamic $(ls build/o/*.o) -o build/engine.wasm
ls -la build/engine.wasm
python3 tools/chessify.py build/engine.wasm build/chess.wasm
ls -la build/chess.wasm
