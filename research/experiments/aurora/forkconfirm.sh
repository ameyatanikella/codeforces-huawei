set -eu
d=research/experiments/aurora
test "$(shasum -a 256 bin/stride/forktip.cpp|cut -d ' ' -f1)" = 0e3ae28fc0fa847a348b015f7865510a84f347f52a064a579e7689732930172e
python3 $d/robustset.py fork50 514126920503
cp bin/stride/fork50/manifest.json "$d/forkset.json"
python3 - <<'PY'
from pathlib import Path
import json
d=Path('research/experiments/aurora')
a=[r for k in ('development','heldout','fresh','reserve','check','prospect','forkset')for r in json.loads((d/(k+'.json')).read_text())['cases']]
assert len(a)==350 and all(len(set(r[k]for r in a))==350 for k in ('seed','sha'))
PY
WORKERS=9 python3 $d/four.py forkfresh fork50 1.7 summit:summit-cpu repeat:summit-cpu v38:v38_original-cpu v36d:v36d-cpu waypoint:waypoint2-cpu capstan:capstan2-cpu tip:forktip-cpu
python3 $d/paired_cpu.py fork_evidence tip/capstan/splits:splits tip/capstan/forkfresh:forkfresh tip/capstan/splits:splits,forkfresh:forkfresh tip/waypoint/forkfresh:forkfresh tip/summit+repeat/forkfresh:forkfresh
