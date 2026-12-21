set -eu
d=research/experiments/aurora
test ! -e "$d/meridianB.csv"
python3 $d/guardset.py
cp bin/stride/guard50/manifest.json $d/check.json
python3 - <<'PY'
from pathlib import Path
import json
d=Path('research/experiments/aurora')
a=[r for k in ('development','heldout','fresh','reserve','check')for r in json.loads((d/(k+'.json')).read_text())['cases']]
assert len(a)==250 and all(len(set(r[k] for r in a))==250 for k in ('seed','sha'))
PY
while [ ! -e "$d/reach_pair.csv" ]; do sleep 4; done
test "$(shasum -a 256 bin/stride/meridian.cpp|cut -d ' ' -f1)" = e239372df1310b8ca354c475de5380d41dd1d5c9320662bf6e2ef045b5d46750
WORKERS=9 python3 $d/four.py meridianB guard50 1.7 summit:summit-cpu repeat:summit-cpu v38:v38_original-cpu v36d:v36d-cpu compass:compass-cpu meridian:meridian-cpu
python3 $d/retry_cpu.py meridianB
python3 $d/paired_cpu.py meridian_evidence meridian/compass/meridianA_paired:sailtest meridian/summit+repeat/meridianA_paired:sailtest meridian/compass/meridianB_paired:meridianB_paired meridian/summit+repeat/meridianB_paired:meridianB_paired meridian/compass/meridianA_paired:sailtest,meridianB_paired:meridianB_paired meridian/summit+repeat/meridianA_paired:sailtest,meridianB_paired:meridianB_paired
