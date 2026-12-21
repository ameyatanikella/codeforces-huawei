#!/bin/bash
set -euo pipefail
cp "$D/v35b" "$D/early"
bash release_b.sh
export WORKERS=4
bash validation_b.sh >validation_b.log 2>&1
python3 bench.py margin full shh v35b
python3 stats.py margin.csv confirm_b.csv stress_b.csv controlled_b.csv -d | tee margin.log
python3 results_b.py margin confirm_b stress_b controlled_b | tee rescore_b.log
