set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
if ! grep -q '8000 exact comparisons' "$B"/skylift_probe.log && ! test -e "$D"/liftCheck.csv; then
  bash "$D"/skylift_probe.sh >> "$B"/skylift_probe.log 2>&1
fi
grep '8000 exact comparisons' "$B"/skylift_probe.log
python3 "$D"/skylift_match.py
bash "$D"/compile.sh skyliftMatch
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min gallinule_min skyliftMatch'
SEED=4403971 python3 "$D"/bench.py liftSameB @"$B"/broad 1 1.89 $base
SEED=3576411 python3 "$D"/bench.py liftSameW @"$B"/willow 2 1.89 $base
python3 "$D"/skylift_match.py liftSameB liftSameW
