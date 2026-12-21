#!/bin/bash
set -euo pipefail
export BINDIR=/tmp/ic23
python3 bench.py final.csv 2 v20,v22,v23 12345 /tmp/ic23/proxy*/*.in /tmp/ic23/world2/*/*.in
python3 report.py final.csv
python3 bench.py full.csv full v20,v22,v23 12345 ../research_v20/bench_shadow_holdout/*.in
python3 report.py full.csv
for a in v20 v23;do
 python3 measure.py "$a" ../../tests/tests/cost_500.in
done |tee memory.log
/usr/bin/time -l /tmp/ic23/v23 < ../../tests/tests/cost_500.in >/tmp/ic23/t.out 2>kernel.log || :
/tmp/ic23/score ../../tests/tests/cost_500.in /tmp/ic23/t.out >>kernel.log
