#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
A=modules/auditor; T=tests/auditor_stress
if [[ ${1:-} == --build ]]; then
  ${CXX:-g++} -std=c++23 -O2 -Wall -Wextra -Werror -I"$A" "$T/ext.cpp" "$A/arithmetic.cpp" -lgmpxx -lgmp -o "$2"
  exit
fi
if (($#==0)); then
  status=0
  for mode in root hugeexp fermat dense; do
    bash "$T/run.sh" "$mode" || status=1
  done
  exit "$status"
fi
mode=$1; shift
case "$mode" in root|hugeexp|fermat|dense) ;; *) exit 2;; esac
if (($#==0)); then
  if [[ $mode == dense ]]; then set -- 4096 50000 100000 250000 500000 1000000
  else set -- 1000000000 2000000000 5000000000 10000000000 15000000000 20000000000 50000000000 100000000000; fi
fi
mkdir -p results/stress
exec > >(tee -a "results/stress/$mode.log") 2>&1
printf 'RUN %s\n' "$(date -u +%FT%TZ)"
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT
snapshot(){
  free -b
  local rel dir f
  rel=$(awk -F: '$1==0 {print $3}' /proc/self/cgroup)
  dir="/sys/fs/cgroup${rel%/}"
  while [[ $dir == /sys/fs/cgroup* ]]; do
    for f in memory.current memory.max memory.events memory.swap.current memory.swap.max; do
      if [[ -r $dir/$f ]]; then printf '%s/%s: ' "$dir" "$f"; tr '\n' ' ' < "$dir/$f"; echo; fi
    done
    [[ $dir == /sys/fs/cgroup ]] && break
    dir=$(dirname "$dir")
  done
}
sha256sum "$A"/{arithmetic.hpp,arithmetic.cpp,mathematics.hpp} "$T"/{ext.cpp,run.sh}
bash "$T/run.sh" --build "$B/ext"
status=0
for bits in "$@"; do
  echo "CASE mode=$mode bits=$bits"; snapshot
  /usr/bin/time -f 'elapsed=%e user=%U sys=%S RSS_KiB=%M exit=%x' "$B/ext" "$bits" "$mode" &
  pid=$!
  trap 'echo "RUNNER_SIGNAL TERM"; snapshot; kill -TERM "$pid" 2>/dev/null || :; wait "$pid" || :; exit 143' TERM
  rc=0; wait "$pid" || rc=$?
  trap - TERM
  snapshot; echo "STATUS mode=$mode bits=$bits code=$rc"
  if ((rc!=0)); then status=$rc; echo "FRONTIER_OBSERVED mode=$mode bits=$bits code=$rc; larger cases not executed"; break; fi
done
exit "$status"
