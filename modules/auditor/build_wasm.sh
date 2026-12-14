#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
: "${GMP_WASM_PREFIX:?Indica la instalación GMP compilada para WebAssembly}"
: "${CORE_WASM_LIB:?Indica la biblioteca CORE (libcore.a) compilada para wasm32-unknown-emscripten}"
em++ -std=c++23 -O3 -fexceptions arithmetic.cpp "$CORE_WASM_LIB" \
 -I"$GMP_WASM_PREFIX/include" -L"$GMP_WASM_PREFIX/lib" -lgmpxx -lgmp \
 --no-entry -sMODULARIZE=1 -sEXPORT_NAME=createAuditor -sENVIRONMENT=worker \
 -sALLOW_MEMORY_GROWTH=1 -sEXPORTED_FUNCTIONS='["_auditor_call"]' \
 -sEXPORTED_RUNTIME_METHODS='["cwrap"]' -o auditor_wasm.js
