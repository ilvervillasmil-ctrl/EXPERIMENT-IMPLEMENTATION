#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
mkdir -p build
cxx=${CXX:-g++}
flags=(-std=c++23 -O2 -fPIC -Imodules/auditor)
libs=(-lgmpxx -lgmp -lcrypto)
shared=(-shared -o build/libauditor.so)
exe=build/auditor
case "$(uname -s)" in
 Darwin*)
    gmp=$(brew --prefix gmp)
    ssl=$(brew --prefix openssl@3)
    flags+=(-I"$gmp/include" -I"$ssl/include")
    libs=("$gmp/lib/libgmpxx.a" "$gmp/lib/libgmp.a" "$ssl/lib/libcrypto.a")
    shared=(-dynamiclib -o build/libauditor.dylib);;
 MINGW*|MSYS*)
    shared=(-shared -Wl,--export-all-symbols,--out-implib,build/libauditor.dll.a -o build/auditor.dll)
    exe=build/auditor.exe;;
esac
tmp=$(mktemp -d build/obj.XXXXXXXX)
trap 'rm -rf "$tmp"' EXIT
for src in arithmetic auditor; do
    "$cxx" "${flags[@]}" -c "modules/auditor/$src.cpp" -o "$tmp/$src.o"
done
"$cxx" "${shared[@]}" "$tmp"/*.o "${libs[@]}"
"$cxx" "${flags[@]}" modules/auditor/main.cpp "$tmp"/*.o "${libs[@]}" -o "$exe"
