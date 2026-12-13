#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
: "${GMP_WASM_PREFIX:?Indica la instalación GMP compilada para WebAssembly}"
em++ -std=c++23 -O3 -fexceptions arithmetic.cpp \
 -I"$GMP_WASM_PREFIX/include" -L"$GMP_WASM_PREFIX/lib" -lgmpxx -lgmp \
 --no-entry -sMODULARIZE=1 -sEXPORT_NAME=createAuditor -sENVIRONMENT=worker \
 -sALLOW_MEMORY_GROWTH=1 -sEXPORTED_FUNCTIONS='["_auditor_call"]' \
 -sEXPORTED_RUNTIME_METHODS='["cwrap"]' -o auditor_wasm.js
