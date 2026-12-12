
name: SPARTACO AARC - Administrator Tests

on:
  push:
    paths:
      - 'core/administrador_responsabilidades.rs'
      - '.github/workflows/administrador.yml'
  workflow_dispatch:

permissions:
  contents: read

jobs:
  administrador:
    runs-on: ubuntu-latest

    steps:
      - uses: actions/checkout@v6

      # 01. RUST INSTRUMENTATION
      #     INSTRUMENTACION RUST
      - name: Rust toolchain
        run: |
          rustup toolchain install stable --profile minimal
          rustc +stable --version

      # 02. SOURCE INTEGRITY
      #     INTEGRIDAD DEL CODIGO
      - name: Source SHA-256
        run: sha256sum core/administrador_responsabilidades.rs

      # 03. NATIVE TEST COMPILATION
      #     COMPILACION DE PRUEBAS
      - name: Compile embedded AARC tests
        run: |
          rustc +stable --edition=2021 --test \
            core/administrador_responsabilidades.rs \
            -o "$RUNNER_TEMP/aarc_tests"

      # 04. TEST DISCOVERY
      #     DESCUBRIMIENTO DE PRUEBAS
      - name: List embedded tests
        run: '"$RUNNER_TEMP/aarc_tests" --list'

      # 05. TEST EXECUTION
      #     EJECUCION DE PRUEBAS
      - name: Execute all AARC tests
        run: '"$RUNNER_TEMP/aarc_tests" --nocapture'
