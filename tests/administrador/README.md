# SPARTACO — managed extreme root (specialized)

New independent test discovered by the existing universal workflow. No changes to core, auditor, original stress or workflow. Default target: 20,000,000,000 radicand bits. Other even targets can be supplied explicitly.

For b=2k, floor(sqrt(2^b−1))=2^k−1: the lower square is <= the radicand and the next square is 2^b. The provider materializes the exact root as little-endian binary segment files, including a partial final byte if required. This is not a general GMP root benchmark and does not materialize the radicand. The original stress remains the control.

T-CCAC calculates maximum admitted payload bytes from observed RAM, disk and CPU. T-ACIC selects, admits, executes, commits, validates, releases and reobserves. The model accounts for explicit payload and one filesystem I/O block, not total RSS, allocator overhead, page cache, metadata or a kernel reservation. The permit is cooperative within this serial test only. No TCRC exists in this repository snapshot. A physical failure remains possible; no result is fabricated.

Each checkpoint records the segment endpoints and identity. Files are synced before checkpoint publication, directory synced after rename. Recovery checks all committed payload bytes and metadata; this rereads evidence, not mathematical computation. No guarantee against malicious storage modification or concurrent external writers. The shell lock excludes cooperating runs. Results remain in results/stress_managed on the current machine; hosted runner teardown destroys them unless separately exported. No artifact upload is introduced.

Smoke: explicit RAM grant of one I/O block plus three bytes, 130-bit radicand, three segments, restart and independent Python isqrt comparison. This grant is a test condition, not a fixed domain or production limit. Extreme default may fit in one segment; no artificial splitting is imposed. The output at 20G is 1,250,000,000 bytes. The test does not assert a speedup or general root continuity.

Run: `bash tests/auditor_stress_managed/run.sh` or supply even bit counts. Original test remains `bash tests/auditor_stress/run.sh root ...`.
