#!/bin/bash
set -euo pipefail
export BINDIR=/tmp/ic23
test -f "$BINDIR/proto" || cp "$BINDIR/v23" "$BINDIR/proto"
bash validate_final.sh
python3 new_seeds.py
python3 shift.py 3 8
python3 axes.py 79382 6
python3 bench.py confirm.csv 2 v20,v22,v23,proto 12345 "$BINDIR"/proxy[4567]/*.in "$BINDIR"/world3/*/*.in "$BINDIR"/axes79382/*/*.in
python3 stats.py confirm.csv
python3 bench.py standard.csv full v20,v22,v23 12345 ../research_v20/bench_shadow_holdout/*.in
python3 stats.py standard.csv
for a in v20 v23;do
 python3 measure.py "$a" ../../tests/tests/cost_500.in
done |tee maxrss.log
/usr/bin/time -l /tmp/ic23/v23 < ../../tests/tests/cost_500.in >/tmp/ic23/t.out 2>time.log || :
/tmp/ic23/score ../../tests/tests/cost_500.in /tmp/ic23/t.out >>time.log
