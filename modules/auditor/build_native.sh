#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
mkdir -p build
cxx=${CXX:-g++}
flags=(-DEXPERIMENT_CORE_PINZA -std=c++23 -O2 -fPIC -Imodules/auditor)
tmp=$(mktemp -d build/obj.XXXXXXXX)
trap 'rm -rf "$tmp"' EXIT
rustc=${RUSTC:-rustc}
core="$tmp/libpinza_core.a"
"$rustc" --edition=2021 --crate-type=staticlib --crate-name administrador_responsabilidades -C relocation-model=pic -O core/administrador_responsabilidades.rs -o "$core"
libs=("$core" -lgmpxx -lgmp -ldl -lpthread -lm)
shared=(-shared -o build/libauditor.so)
exe=build/auditor
if [[ "${1:-}" == "--static" ]]; then
    [[ "$(uname -s)" == Linux ]] || { echo "Modo estático disponible en Linux" >&2; exit 2; }
    "$cxx" "${flags[@]}" -static modules/auditor/{arithmetic,main}.cpp "${libs[@]}" -o build/auditor-static
    exit 0
fi
case "$(uname -s)" in
 Darwin*)
    gmp=$(brew --prefix gmp)
    flags+=(-I"$gmp/include")
    libs=("$core" -framework Security -framework CoreFoundation -liconv "$gmp/lib/libgmpxx.a" "$gmp/lib/libgmp.a")
    shared=(-dynamiclib -o build/libauditor.dylib);;
 MINGW*|MSYS*)
    libs=("$core" -lgmpxx -lgmp -lws2_32 -luserenv -lntdll -lbcrypt -ladvapi32 -lkernel32 -lsynchronization)
    shared=(-shared -Wl,--export-all-symbols,--out-implib,build/libauditor.dll.a -o build/auditor.dll)
    exe=build/auditor.exe;;
esac
"$cxx" "${flags[@]}" -c modules/auditor/arithmetic.cpp -o "$tmp/arithmetic.o"
"$cxx" "${shared[@]}" "$tmp"/*.o "${libs[@]}"
"$cxx" "${flags[@]}" modules/auditor/main.cpp "$tmp"/*.o "${libs[@]}" -o "$exe"
