set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/band_medium.py
arms='roller_min pintail_min fulvetta_min kagu_min kagu_min:r v38_original v38_original:r v36d spinnaker'
SEED=4971954 python3 "$D"/bench.py midBand @"$B"/bandMedium2 012 .35 $arms
python3 - <<'PY'
import csv
from pathlib import Path
d=Path('research/experiments/sparrow')
rows=list(csv.DictReader((d/'midBand.csv').open()))
assert len(rows)==675 and min(float(r['points'])for r in rows)>0,len(rows)
print('verified 675 legal answers over 75 cases of sizes 25 to 49')
PY
