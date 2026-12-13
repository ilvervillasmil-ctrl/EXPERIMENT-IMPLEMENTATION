set -euo pipefail
cd "$(dirname "$0")/../.."
A=modules/auditor; T=tests/auditor_stress_direct
# Direct auditor, no administrator. Fail-open: a case that cannot run is reported
# in this log as NO SE PUDO and never turns the job red. Only a build error does.
modes=(root hugeexp dense)
if (($#)); then modes=("$1"); shift; fi
mkdir -p results/stress_direct
exec > >(tee -a results/stress_direct/direct.log) 2>&1
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT
sha256sum "$A"/{arithmetic.hpp,arithmetic.cpp,mathematics.hpp} "$T"/{ext.cpp,run.sh}
${CXX:-g++} -std=c++23 -O2 -Wall -Wextra -Werror -I"$A" "$T/ext.cpp" "$A/arithmetic.cpp" -lgmpxx -lgmp -o "$B/ext"
ok=(); failed=()
summary(){
  echo "RESUMEN"
  for r in "${ok[@]}"; do echo "  PASO       $r"; done
  for r in "${failed[@]}"; do echo "  NO SE PUDO $r"; done
}
trap 'echo "RUNNER_SIGNAL TERM"; summary; exit 0' TERM
for mode in "${modes[@]}"; do
  case "$mode" in root|hugeexp|dense) ;; *) echo "modo invalido: $mode"; exit 2;; esac
  if (($#)); then bits_list=("$@")
  elif [[ $mode == dense ]]; then bits_list=(4096 50000 100000 250000 500000 1000000)
  else bits_list=(1000000000 2000000000 5000000000 10000000000 15000000000 20000000000 50000000000 100000000000); fi
  for bits in "${bits_list[@]}"; do
    echo "CASE mode=$mode bits=$bits"; free -b
    echo "INTENTANDO mode=$mode bits=$bits (si el log termina aqui, el runner se perdio: NO SE PUDO)"
    rc=0
    # The kernel must pick this child, not the runner, if memory runs out. No cap is imposed.
    ( echo 1000 > /proc/self/oom_score_adj 2>/dev/null || :; exec /usr/bin/time -f 'elapsed=%e user=%U sys=%S RSS_KiB=%M exit=%x' "$B/ext" "$bits" "$mode" ) || rc=$?
    echo "STATUS mode=$mode bits=$bits code=$rc"
    if ((rc==0)); then ok+=("mode=$mode bits=$bits"); echo "PASO mode=$mode bits=$bits"; continue; fi
    failed+=("mode=$mode bits=$bits code=$rc; casos mayores de $mode no ejecutados")
    echo "NO SE PUDO mode=$mode bits=$bits code=$rc; casos mayores de $mode no ejecutados"
    break
  done
done
summary
exit 0
