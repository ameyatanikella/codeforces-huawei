#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
arm=${1:?candidate}
test "$(tail -1 ../v37/"${arm}"_proof.log)" = 'Panel candidate passed'
python3 candidate_next37.py "$arm" --verify
sample=../research_v20/bench_shadow_holdout/shh_03_N497.in
exe="$D/packed_$arm"
test -x "$exe"
test "$exe" -nt "$D/v37/$arm.cpp"
out="$D/v37/$arm.peak.out"
log="../v37/${arm}_peak.log"
/usr/bin/time -l "$exe" <"$sample" >"$out" 2>"$log"
head -5 "$log"
"$D/score" "$sample" "$out" >"$D/v37/$arm.peak.score"
grep 'valid: yes' "$D/v37/$arm.peak.score"
grep 'points:' "$D/v37/$arm.peak.score"
python3 - "$log" <<'PY'
import re,sys
from pathlib import Path
s=Path(sys.argv[1]).read_text()
peak=int(re.search(r'(\d+)\s+maximum resident set size',s).group(1))
wall=float(re.search(r'([0-9.]+) real',s).group(1))
assert 0<peak<=256*1024**2 and 0<wall<5.0,(peak,wall)
PY
echo 'Release validation passed'
