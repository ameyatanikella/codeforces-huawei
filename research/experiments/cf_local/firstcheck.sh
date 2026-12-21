#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
app=../../tools/cf_local.py
D="${CF_LOCAL_DIR:-$(cd ../../.. && pwd)/bin/cf_local}"
python3 check_harness.py native 20 >nativeQA.log 2>&1
python3 "$app" probe --engine native --std 20 --reps 3 >probe20.log 2>&1
cat probe20.log
python3 "$app" build v4 v6 v10 v17 v17q v17d v20 v26b v27b --mode sim >controls.log
python3 - <<'PY'
from catalog import *
d=json.loads((CF/'families_first.json').read_text())
d['profiles']=[d['profiles'][idx]for idx in (0,1,32,115,234,297)]
write_json(CF/'tiny_scenarios.json',d)
PY
python3 "$app" generate "$D/cases/smoke" --suite tiny_scenarios.json --seed 19364154 --siblings 1
python3 "$app" check "$D/cases/smoke" --deep
python3 "$app" run v4 v6 v10 v17 v17q v17d v26b --tag smoke20tracked --inputs "$D/cases/smoke" --share sample --workers 3 --block-cases 2
python3 "$app" verify smoke20 --workers 3
python3 "$app" verify smoke20tracked --workers 3
python3 "$app" compare smoke20tracked --arms v26b --output "$D/qa/smoke20tracked"
mkdir -p "$D/qa/examples"
cp ../../tests/ex/*.in "$D/qa/examples/"
python3 ../../tools/bench.py "$D/qa/examples" --variants base,full --workers 2 --tl .1
python3 ../../tools/bench.py ../../tests/ex --versions v36,v36b --tag legacyTest --workers 2 --tl .1
python3 "$app" verify legacyTest
python3 negative.py legacyTest
