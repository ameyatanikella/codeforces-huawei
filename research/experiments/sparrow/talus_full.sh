set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 - <<'PY'
from pathlib import Path
b=Path('bin/sparrow')
z=(b/'talus.cpp').read_text()
assert z.count('||hits[k]%37')==1
s=z.replace('||hits[k]%37','')
p=b/'talusStrict.cpp'
if p.exists():assert p.read_text()==s
else:
 with p.open('x')as stream:stream.write(s)
PY
bash "$D"/compile.sh talusStrict
SEED=5342937 PANEL=1,2,3,5,6,7,9,11,13,14,15,17,18,21,22,24,25 python3 "$D"/bench.py talusFull @"$B"/broad 0 .81 kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min talusStrict:16384 talusStrict:16446 talusStrict:16925
python3 "$D"/talus_results.py talusFull
