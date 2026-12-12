#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
A=modules/auditor; T=tests/auditor_stress
if [[ ${1:-} == --build ]]; then
  ${CXX:-g++} -std=c++23 -O2 -Wall -Wextra -Werror -I"$A" "$T/ext.cpp" "$A/arithmetic.cpp" -lgmpxx -lgmp -o "$2"
  exit
fi
mode=${1:-root}; if (($#)); then shift; fi
case "$mode" in root|hugeexp|fermat|dense) ;; *) exit 2;; esac
if (($#==0)); then set -- 20000000000; if [[ $mode == dense ]]; then set -- 4096 50000; fi; fi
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
  if ((rc!=0)); then status=$rc; break; fi
done
exit "$status"
