
name: Auditor extreme reproducibility

on:
  push:
  workflow_dispatch:
    inputs:
      runner:
        description: 'ubuntu-latest or self-hosted (Linux)'
        default: ubuntu-latest
        required: true
        type: choice
        options: [ubuntu-latest, self-hosted]

permissions:
  contents: read

jobs:
  auditor:
    runs-on: ${{ inputs.runner || 'ubuntu-latest' }}

    steps:
      - uses: actions/checkout@v4

      - name: Install dependencies (hosted Linux)
        if: ${{ (inputs.runner || 'ubuntu-latest') == 'ubuntu-latest' }}
        run: sudo apt-get update && sudo apt-get install -y g++ libgmp-dev time

      - name: Run identical probes
        run: bash tests/auditor/run.sh

      - name: Publish report in job log
        if: always()
        run: cat results/report.log || true
