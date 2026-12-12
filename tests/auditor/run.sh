#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
mkdir -p results
exec > >(tee results/report.log) 2>&1
ulimit -c 0
CXX=${CXX:-g++}
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT
A=modules/auditor
T=tests/auditor
"$CXX" --version
uname -a
lscpu
free -b
for f in memory.max memory.current memory.swap.max cpu.max; do if [[ -r /sys/fs/cgroup/$f ]]; then echo "$f=$(cat /sys/fs/cgroup/$f)"; fi; done
sha256sum "$A"/{arithmetic.hpp,arithmetic.cpp,mathematics.hpp} "$T"/*.cpp
for t in ext check mem revision_test arithmetic_test; do
  "$CXX" -std=c++23 -O2 -Wall -Wextra -Werror -I"$A" "$T/$t.cpp" "$A/arithmetic.cpp" -lgmpxx -lgmp -o "$B/$t"
done
run(){ local rc=0; echo "CASE $*"; /usr/bin/time -f 'elapsed=%e user=%U sys=%S RSS_KiB=%M exit=%x' "$@" || rc=$?; echo "status=$rc"; return "$rc"; }
run "$B/arithmetic_test"
run "$B/revision_test"
run "$B/check"
if "$CXX" -std=c++23 -O2 -I"$A" "$T/link.cpp" "$A/arithmetic.cpp" -lgmpxx -lgmp -o "$B/link"; then echo 'RATIONAL_LINK=PASS'; else echo 'RATIONAL_LINK=FAIL'; fi
for mode in root hugeexp; do
 for bits in 1000000 10000000 100000000 1000000000; do run "$B/ext" "$bits" "$mode" || true; done
done
for bits in 256 4096 50000 100000 250000; do run "$B/ext" "$bits" fermat || true; done
# Isolated deliberate allocation failure, not an auditor limit.
(run bash -c 'ulimit -v 65536; exec "$1"' _ "$B/mem") || true
