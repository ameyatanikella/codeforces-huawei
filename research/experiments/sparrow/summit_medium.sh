set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
arms='courser_min sunbird_min kinglet_min roller_min kagu_min kagu_min:r v38_original v38_original:r v36d spinnaker'
SEED=6495117 python3 "$D"/bench.py summitMedium @"$B"/bandMedium2 012 .4 $arms
python3 - <<'PY'
from pathlib import Path
import csv
data=list(csv.DictReader(Path('research/experiments/sparrow/summitMedium.csv').open()))
assert len(data)==750 and min(float(r['points'])for r in data)>0
print('All 750 legal')
PY
