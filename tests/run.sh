#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT
rustup toolchain install stable --profile minimal
rustc +stable --version
sha256sum core/administrador_responsabilidades.rs tests/auditor_stress_managed/{experiment.rs,observation.rs,run.sh}
rustc +stable --edition=2021 -O tests/auditor_stress_managed/experiment.rs -o "$B/experiment"
if (($# == 0)); then set -- 20000000000; fi
# Small independent differential and forced multi-segment test. The grant
# is an explicit experimental condition, not a production policy.
mkdir -p "$B/smoke/root-130"
block=$(stat -c %o "$B/smoke/root-130")
SPARTACO_TEST_RAM_GRANT=$((block+3)) "$B/experiment" "$B/smoke" 130
SPARTACO_TEST_RAM_GRANT=$((block+3)) "$B/experiment" "$B/smoke" 130
python3 - "$B/smoke/root-130" <<'PYTEST'
import pathlib,sys,math
p=pathlib.Path(sys.argv[1]); files=sorted(p.glob('root-*-*.bin'),key=lambda x:int(x.stem.split('-')[1]))
assert len(files)==3, files
assert int.from_bytes(b''.join(f.read_bytes() for f in files),'little')==math.isqrt((1<<130)-1)
print('PASS independent root and three committed segments')
PYTEST
mkdir -p results/stress_managed
# Prevent concurrent writers to the same checkpoint directory.
exec 9>results/stress_managed/.lock
flock -n 9
/usr/bin/time -f 'elapsed=%e user=%U sys=%S RSS_KiB=%M exit=%x' "$B/experiment" results/stress_managed "$@"
