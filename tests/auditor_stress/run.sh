#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."

# ╔══════════════════════════════════════════════════════╗
# ║ 01. UNIVERSAL EXPERIMENTAL EXECUTION                 ║
# ║     EJECUCIÓN EXPERIMENTAL UNIVERSAL                 ║
# ╚══════════════════════════════════════════════════════╝

if (($# == 0)); then
    status=0

    for modality in root hugeexp fermat dense; do
        echo "BEGIN EXPERIMENT: $modality"

        if bash "$0" "$modality"; then
            echo "COMPLETED: $modality"
        else
            rc=$?
            echo "INTERRUPTED: $modality status=$rc"
            status=1
        fi
    done

    exit "$status"
fi

mode="$1"
shift

case "$mode" in root|hugeexp|fermat|dense) ;; *) exit 2;; esac
if (($#==0)); then
  if [[ $mode == dense ]]; then set -- 4096 50000 100000 250000 500000 1000000
  else set -- 1000000000 2000000000 5000000000 10000000000 15000000000 20000000000 50000000000 100000000000; fi
fi
mkdir -p results/stress
exec > >(tee "results/stress/$mode.log") 2>&1
ulimit -c 0
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT
A=modules/auditor; T=tests/auditor_stress
${CXX:-g++} --version
uname -a; lscpu; free -b
for f in memory.max memory.current memory.events memory.swap.max cpu.max; do
  if [[ -r /sys/fs/cgroup/$f ]]; then echo "$f=$(cat /sys/fs/cgroup/$f)"; fi
done
sha256sum "$A"/{arithmetic.hpp,arithmetic.cpp,mathematics.hpp} "$T"/ext.cpp "$T"/run.sh
${CXX:-g++} -std=c++23 -O2 -Wall -Wextra -Werror -I"$A" "$T/ext.cpp" "$A/arithmetic.cpp" -lgmpxx -lgmp -o "$B/ext"
for bits in "$@"; do
  echo "CASE mode=$mode bits=$bits"
  rc=0
  /usr/bin/time -f 'elapsed=%e user=%U sys=%S RSS_KiB=%M exit=%x' "$B/ext" "$bits" "$mode" || rc=$?
  echo "STATUS mode=$mode bits=$bits code=$rc"
  if [[ -r /sys/fs/cgroup/memory.events ]]; then cat /sys/fs/cgroup/memory.events; fi
  if ((rc!=0)); then echo "FRONTIER_OBSERVED mode=$mode bits=$bits code=$rc; larger cases not executed"; exit "$rc"; fi
done
echo "ALL_REQUESTED_CASES_COMPLETED mode=$mode"
