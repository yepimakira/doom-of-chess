#!/bin/bash
cd "$(dirname "$0")/.."; python3 -m ziglang c++ --target=wasm32-wasi -O3 -mcpu=generic+simd128 -fno-exceptions -fno-rtti -mexec-model=reactor $1 src/gates.cpp -o ${2:-build/gates.wasm}
