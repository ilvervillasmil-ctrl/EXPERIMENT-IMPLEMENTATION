set -euo pipefail
cd "$(dirname "$0")/../.."
A=modules/auditor; T=tests/auditor_stress
if [[ ${1:-} == --build ]]; then
  ${CXX:-g++} -std=c++23 -O2 -Wall -Wextra -Werror -I"$A" "$T/ext.cpp" "$A/arithmetic.cpp" -lgmpxx -lgmp -o "$2"
  exit
fi

# Default execution is administered. Preserve the direct control explicitly.
if [[ ${1:-} == --managed ]]; then
  shift
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT
bash tests/auditor_stress/run.sh --build "$B/ext"
sha256sum core/administrador_responsabilidades.rs tests/auditor_stress/run.sh modules/auditor/{arithmetic.cpp,arithmetic.hpp,mathematics.hpp}
rustup toolchain install stable --profile minimal
rustc +stable --edition=2021 -O tests/auditor_stress/experiment.rs -o "$B/experiment"
sha256sum tests/auditor_stress/{experiment.rs,observation.rs} tests/auditor_stress/ext.cpp

run_mode(){
  local mode=$1; shift
  case "$mode" in root|hugeexp|fermat|dense) ;; *) return 2;; esac
  
  # Límites artificiales eliminados: generación dinámica de magnitudes (escala x2)
  if (($#==0)); then
    local start=1000000
    if [[ $mode == dense ]]; then start=4096; fi
    local bits_list=()
    for i in {1..40}; do
      bits_list+=("$start")
      start=$((start * 2))
      if (( start > 1000000000000 )); then break; fi
    done
    set -- "${bits_list[@]}"
  fi

  local bits rc=0
  for bits in "$@"; do
    echo "CASE managed mode=$mode bits=$bits"
    "$B/experiment" "$B/ext" "$OUT/$mode-$bits" "$mode" "$bits" || rc=$?
    echo "STATUS managed mode=$mode bits=$bits code=$rc"
    
    if ((rc==75)); then 
      echo "SUSPENDED_PHYSICAL mode=$mode bits=$bits; larger cases deferred"
      # Se retorna 75 (error controlado) en lugar de 0 para no falsificar un éxito
      return 75
    fi
    if ((rc!=0)); then 
      echo "FRONTIER_OBSERVED managed mode=$mode bits=$bits; larger cases not executed"
      return "$rc"
    fi
  done
}

mkdir -p results/stress/managed
OUT=$(mktemp -d "$PWD/results/stress/managed/run.XXXXXXXX")
mkdir -p "$OUT"
OUT=$(realpath "$OUT")
exec 9>"$OUT/.lock"
flock -n 9
"$B/experiment" "$B/ext" "$OUT/smoke" root 131
python3 - "$OUT/smoke" <<'PYTEST'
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
print('PASS independent exact root and final administrative receipt')
PYTEST

# Prueba negativa sintética aislada: inyecta 1 byte de RAM para forzar un rechazo.
# No se propaga al experimento principal (evita mezclar validación con investigación física).
reject_rc=0
AUDITOR_TEST_RAM_GRANT=1 "$B/experiment" "$B/ext" "$OUT/reject" root 131 > "$OUT/reject.log" 2>&1 || reject_rc=$?
test "$reject_rc" -eq 75
grep 'SUSPENDED frontier=0' "$OUT/reject.log"
test ! -e "$OUT/reject/n.raw"

status=0
if (($#)); then 
  run_mode "$@" || status=$?
else
  for mode in root hugeexp fermat dense; do run_mode "$mode" || status=$?; done
fi
exit "$status"

fi

if [[ ${1:-} != --direct ]]; then
  exec bash "$T/run.sh" --managed "$@"
fi
shift
if (($#==0)); then
  status=0
  for mode in root hugeexp fermat dense; do
    bash "$T/run.sh" --direct "$mode" || status=$?
  done
  exit "$status"
fi
mode=$1; shift
case "$mode" in root|hugeexp|fermat|dense) ;; *) exit 2;; esac

# Límites artificiales eliminados en modo directo
if (($#==0)); then
  local_start=1000000
  if [[ $mode == dense ]]; then local_start=4096; fi
  bits_list=()
  for i in {1..40}; do
    bits_list+=("$local_start")
    local_start=$((local_start * 2))
    if (( local_start > 1000000000000 )); then break; fi
  done
  set -- "${bits_list[@]}"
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
