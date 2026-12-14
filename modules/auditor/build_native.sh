#!/usr/bin/env bash
# Native AUDITOR. CORE is linked in: the auditor never runs without its administrator.
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.."
: "${CORE_NATIVE_LIB:=build/libcore.a}"
[[ -f "$CORE_NATIVE_LIB" ]] || { echo "Falta CORE nativo: $CORE_NATIVE_LIB" >&2; exit 1; }
CXX="${CXX:-g++}"
EXTRA=()
if [[ "$(uname -s)" == Darwin ]]; then
  GMP="$(brew --prefix gmp)"
  EXTRA+=(-I"$GMP/include" -L"$GMP/lib")
fi
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*) SYSTEM_LIBS=(-lws2_32 -luserenv -lntdll -lbcrypt) ;;
  Darwin)               SYSTEM_LIBS=() ;;
  *)                    SYSTEM_LIBS=(-ldl -lpthread) ;;
esac
mkdir -p build
"$CXX" -std=c++23 -O2 "${EXTRA[@]}" \
  modules/auditor/main.cpp modules/auditor/arithmetic.cpp "$CORE_NATIVE_LIB" \
  -lgmpxx -lgmp "${SYSTEM_LIBS[@]}" -o build/auditor
