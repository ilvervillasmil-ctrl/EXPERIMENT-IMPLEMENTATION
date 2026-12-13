set -euo pipefail

cd -- "$(dirname -- "${BASH_SOURCE[0]}")"

: "${GMP_WASM_PREFIX:?Indica la instalación GMP compilada para WebAssembly}"

em++ \
    -std=c++23 \
    -O3 \
    -fexceptions \
    ttac_bridge.cpp \
    ttac_motor.cpp \
    -I"${GMP_WASM_PREFIX}/include" \
    -L"${GMP_WASM_PREFIX}/lib" \
    -lgmpxx \
    -lgmp \
    --no-entry \
    -sMODULARIZE=1 \
    -sEXPORT_NAME=createTTAC \
    -sENVIRONMENT=worker \
    -sALLOW_MEMORY_GROWTH=1 \
    -sEXPORTED_FUNCTIONS='["_ttac_scene"]' \
    -sEXPORTED_RUNTIME_METHODS='["cwrap"]' \
    -o ttac_native.js
