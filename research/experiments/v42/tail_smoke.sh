#!/bin/bash
set -eu
D=research/experiments/v42
R=research/results/v42
python3 - <<'PY'
import time,sys
sys.path.insert(0,'research/experiments/v42')
from panel import competing
while competing():time.sleep(3)
PY
bash "$D"/smoke.sh tail >"$R"/tail_smoke.log
tail -10 "$R"/tail_smoke.log
