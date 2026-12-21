#!/bin/bash
set -eu
export BINDIR="${BINDIR:-/tmp/ic21}"
ulimit -s 8192 || true
test $(find "$BINDIR"/hold[5678]/ -name '*.in'|wc -l) = 100
python3 bench.py blind.csv 2 v20,v21 12345 "$BINDIR"/hold[5678]/*.in
python3 report.py blind.csv
python3 audit.py blind.csv blind
python3 bench.py stress.csv 2 v20,v21 12345 ../../tests/{tests3,tests_hard,tests_fp}/*.in
python3 report.py stress.csv
python3 evidence.py
