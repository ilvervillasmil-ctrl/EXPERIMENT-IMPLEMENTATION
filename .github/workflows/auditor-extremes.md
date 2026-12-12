
name: SPARTACO Universal Test Runner

on:
  push:
  workflow_dispatch:

permissions:
  contents: read

jobs:

  # ╔══════════════════════════════════════════════════════╗
  # ║ 01. UNIVERSAL TEST DISCOVERY                        ║
  # ║     DESCUBRIMIENTO UNIVERSAL DE PRUEBAS              ║
  # ╚══════════════════════════════════════════════════════╝

  discovery:
    runs-on: ubuntu-latest

    outputs:
      matrix: ${{ steps.discover.outputs.matrix }}
      available: ${{ steps.discover.outputs.available }}

    steps:
      - uses: actions/checkout@v6

      - name: Discover all test units
        id: discover
        shell: bash
        run: |
          python3 - <<'PY'
          import json
          import os
          from pathlib import Path

          root = Path("tests")

          scripts = sorted(
              str(path)
              for path in root.rglob("run.sh")
              if path.is_file() and not path.is_symlink()
          )

          matrix = {
              "include": [
                  {
                      "name": str(Path(script).parent),
                      "script": script
                  }
                  for script in scripts
              ]
          }

          with open(os.environ["GITHUB_OUTPUT"], "a") as output:
              output.write("matrix=" + json.dumps(matrix) + "\n")
              output.write(
                  "available=" + str(bool(scripts)).lower() + "\n"
              )

          print("Discovered test units:", len(scripts))

          for script in scripts:
              print("TEST:", script)
          PY

  # ╔══════════════════════════════════════════════════════╗
  # ║ 02. INDEPENDENT TEST EXECUTION                      ║
  # ║     EJECUCIÓN INDEPENDIENTE DE PRUEBAS                ║
  # ╚══════════════════════════════════════════════════════╝

  execute:
    needs: discovery

    if: needs.discovery.outputs.available == 'true'

    name: ${{ matrix.name }}

    runs-on: ubuntu-latest

    strategy:
      fail-fast: false
      matrix: ${{ fromJSON(needs.discovery.outputs.matrix) }}

    steps:
      - uses: actions/checkout@v6

      # ╔══════════════════════════════════════════════════╗
      # ║ 03. COMMON INSTRUMENTATION                     ║
      # ║     INSTRUMENTACIÓN COMÚN                       ║
      # ╚══════════════════════════════════════════════════╝

      - name: Install common dependencies
        run: |
          sudo apt-get update
          sudo apt-get install -y g++ libgmp-dev time

      # ╔══════════════════════════════════════════════════╗
      # ║ 04. PHYSICAL ENVIRONMENT                       ║
      # ║     ENTORNO FÍSICO                              ║
      # ╚══════════════════════════════════════════════════╝

      - name: Physical environment
        run: |
          uname -a
          lscpu
          free -b
          g++ --version

      # ╔══════════════════════════════════════════════════╗
      # ║ 05. EXPERIMENTAL EXECUTION                     ║
      # ║     EJECUCIÓN EXPERIMENTAL                      ║
      # ╚══════════════════════════════════════════════════╝

      - name: Execute discovered test
        shell: bash
        env:
          TEST_SCRIPT: ${{ matrix.script }}
        run: |
          echo "Executing: $TEST_SCRIPT"
          bash "$TEST_SCRIPT"
