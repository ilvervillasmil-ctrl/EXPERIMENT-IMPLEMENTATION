#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
: "${GMP_WASM_PREFIX:?Indica la instalación GMP compilada para WebAssembly}"
# The bridge links the auditor's arithmetic (Integer, wire format) so that both
# authorities are the same sources used by the native build.
em++ -std=c++23 -O3 -fexceptions ttac_bridge.cpp ttac_motor.cpp ../auditor/arithmetic.cpp \
 -I"$GMP_WASM_PREFIX/include" -L"$GMP_WASM_PREFIX/lib" -lgmpxx -lgmp \
 --no-entry -sMODULARIZE=1 -sEXPORT_NAME=createTTAC -sENVIRONMENT=worker \
 -sALLOW_MEMORY_GROWTH=1 \
 -sEXPORTED_FUNCTIONS='["_ttac_scene","_ttac_call","_ttac_functions","_ttac_lab","_ttac_lab_ptr","_ttac_lab_len"]' \
 -sEXPORTED_RUNTIME_METHODS='["cwrap","HEAPU32"]' -o ttac_bridge.js
