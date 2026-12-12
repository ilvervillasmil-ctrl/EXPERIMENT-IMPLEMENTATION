#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
A=modules/auditor; T=tests/auditor_stress; G=core/administrador_responsabilidades.rs
if [[ ${1:-} == --build ]]; then
  ${CXX:-g++} -std=c++23 -O2 -Wall -Wextra -Werror -I"$A" "$T/ext.cpp" "$A/arithmetic.cpp" -lgmpxx -lgmp -o "$2"
  exit
fi
# Default: administered by the original AARC core (core/administrador_responsabilidades.rs).
# --direct: the historical unadministered control, same instrument, same magnitudes.
direct=0
if [[ ${1:-} == --direct ]]; then direct=1; shift; fi
if (($#==0)); then
  status=0
  for mode in root hugeexp dense; do
    if ((direct)); then bash "$T/run.sh" --direct "$mode" || status=1; else bash "$T/run.sh" "$mode" || status=1; fi
  done
  exit "$status"
fi
mode=$1; shift
case "$mode" in root|hugeexp|dense) ;; *) exit 2;; esac
if (($#==0)); then
  if [[ $mode == dense ]]; then set -- 4096 50000 100000 250000 500000 1000000
  else set -- 1000000000 2000000000 5000000000 10000000000 15000000000 20000000000 50000000000 100000000000; fi
fi
mkdir -p results/stress
exec > >(tee -a "results/stress/$mode.log") 2>&1
printf 'RUN %s direct=%s\n' "$(date -u +%FT%TZ)" "$direct"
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
sha256sum "$A"/{arithmetic.hpp,arithmetic.cpp,mathematics.hpp} "$G" "$T"/{ext.cpp,run.sh,experiment.rs,observation.rs}
bash "$T/run.sh" --build "$B/ext"
if ((!direct)); then
  rustup toolchain install stable --profile minimal
  rustc +stable --edition=2021 -O "$T/experiment.rs" -o "$B/experiment"
  # Independent check of the administered path before any extreme case.
  S=$(mktemp -d "$PWD/results/stress/smoke.XXXXXXXX")
  "$B/experiment" "$B/ext" "$S/root" root 131
  python3 - "$S/root" <<'PYTEST'
import pathlib, sys, math
p=pathlib.Path(sys.argv[1])
def read(name):
    data=(p/name).read_bytes()
    count=int.from_bytes(data[:8],sys.byteorder)
    assert count>0 and (len(data)-8)%count==0
    width=(len(data)-8)//count
    assert width in (4,8)
    return sum(int.from_bytes(data[8+i*width:8+(i+1)*width],sys.byteorder) << (8*width*i) for i in range(count))
assert read('n.raw')==(1<<131)-1
assert read('r.raw')==math.isqrt((1<<131)-1)
assert (p/'checkpoint-4').is_file()
print('PASS administered root equals independent isqrt')
PYTEST
  if SPARTACO_TEST_RAM_GRANT=1 "$B/experiment" "$B/ext" "$S/reject" root 131 > "$S/reject.log" 2>&1; then
    echo 'ERROR: insufficient grant admitted'; exit 1
  fi
  grep 'SUSPENDED frontier=0' "$S/reject.log"
  rm -rf "$S"
fi
status=0
set -m  # each case in its own process group, so a TERM reaches every descendant
for bits in "$@"; do
  echo "CASE mode=$mode bits=$bits direct=$direct"; snapshot
  if ((direct)); then
    ( echo 1000 > /proc/self/oom_score_adj 2>/dev/null || :; exec /usr/bin/time -f 'elapsed=%e user=%U sys=%S RSS_KiB=%M exit=%x' "$B/ext" "$bits" "$mode" ) &
  else
    O=$(mktemp -d "$PWD/results/stress/case.XXXXXXXX")
    ( echo 1000 > /proc/self/oom_score_adj 2>/dev/null || :; exec "$B/experiment" "$B/ext" "$O/$mode-$bits" "$mode" "$bits" "$B/observed" ) &
  fi
  pid=$!
  trap 'echo "RUNNER_SIGNAL TERM"; snapshot; kill -TERM -- "-$pid" 2>/dev/null || :; wait "$pid" || :; exit 143' TERM
  rc=0; wait "$pid" || rc=$?
  trap - TERM
  snapshot; echo "STATUS mode=$mode bits=$bits direct=$direct code=$rc"
  if ((rc!=0)); then status=$rc; echo "FRONTIER_OBSERVED mode=$mode bits=$bits code=$rc; larger cases not executed"; break; fi
  if ((!direct)); then rm -rf "$O"; fi
done
exit "$status"
