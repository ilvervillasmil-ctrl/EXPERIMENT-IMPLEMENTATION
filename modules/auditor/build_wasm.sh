#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
: "${GMP_WASM_PREFIX:?Se necesita GMP compilado para Emscripten}"
rustc --edition=2021 --crate-name core_pinza --target wasm32-unknown-unknown --crate-type=cdylib \
  -C panic=abort -O ../../core/administrador_responsabilidades.rs -o core_pinza.wasm
em++ -std=c++23 -O3 -fexceptions -DEXPERIMENT_CORE_PINZA arithmetic.cpp \
  -I"$GMP_WASM_PREFIX/include" -L"$GMP_WASM_PREFIX/lib" -lgmpxx -lgmp \
  --no-entry --js-library core_import.js -sMODULARIZE=1 -sEXPORT_NAME=createAuditor \
  -sENVIRONMENT=worker -sWASM_BIGINT=1 -sALLOW_MEMORY_GROWTH=1 \
  -sEXPORTED_FUNCTIONS='["_auditor_call","_malloc","_free"]' \
  -sEXPORTED_RUNTIME_METHODS='["lengthBytesUTF8","stringToUTF8","UTF8ToString"]' -o auditor_wasm.js
