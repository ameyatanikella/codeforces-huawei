set -eu
d=research/experiments/aurora
while [ ! -e "$d/early_density.csv" ] || [ "$(wc -l < "$d/early_density.csv")" -lt 65 ];do sleep 3;done
test "$(shasum -a 256 bin/stride/gateonly.cpp|cut -d ' ' -f1)" = 662b22ae7f8c3fb5ee50f68d67ba5e71ccc3e48a8e6d9c805355a3cca77e5156
python3 $d/robustset.py verify50 715560342911
cp bin/stride/verify50/manifest.json "$d/verifyset.json"
python3 - <<'PY'
from pathlib import Path
import json
d=Path('research/experiments/aurora')
a=[r for k in ('development','heldout','fresh','reserve','check','prospect','forkset','levelset','verifyset')for r in json.loads((d/(k+'.json')).read_text())['cases']]
assert len(a)==450 and all(len(set(r[k]for r in a))==450 for k in ('seed','sha'))
PY
WORKERS=9 python3 $d/four.py verifygate verify50 1.7 compass:compass-cpu tip:forktip-cpu gate:gateonly-cpu
python3 $d/paired_cpu.py gate_evidence gate/tip/leveltest:leveltest gate/tip/verifygate:verifygate gate/compass/verifygate:verifygate gate/tip/leveltest:leveltest,verifygate:verifygate gate/compass/leveltest:leveltest,verifygate:verifygate tip/compass/leveltest:leveltest,verifygate:verifygate
