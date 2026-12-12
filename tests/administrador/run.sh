set -euo pipefail
cd "$(dirname "$0")/../.."
# [01] Native instruments / Instrumentos nativos: no changes to core or auditor.
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT
rustup toolchain install stable --profile minimal
rustc +stable --version
A=modules/auditor
sha256sum core/administrador_responsabilidades.rs "$A"/{arithmetic.hpp,arithmetic.cpp,mathematics.hpp} tests/auditor_stress/ext.cpp
${CXX:-g++} -std=c++23 -O2 -Wall -Wextra -Werror -I"$A" tests/auditor_stress/ext.cpp "$A/arithmetic.cpp" -lgmpxx -lgmp -o "$B/ext"
rustc +stable --edition=2021 -O tests/administrador/experiment.rs -o "$B/experiment"
"$B/experiment" "$B/ext" "$@"
