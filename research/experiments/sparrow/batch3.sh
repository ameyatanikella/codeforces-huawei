set -e
D=research/experiments/sparrow
B=bin/sparrow
SHRINK=290 python3 "$D"/release.py sparrow
bash "$D"/compile.sh sparrow sparrow_min loop
python3 "$D"/check.py sparrow
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py loopB loop .50 0 1 2 3 6 11 18 22
python3 "$D"/probe.py loopM loop .45 1 3 6
python3 "$D"/bench.py scheck @"$B"/broad 2 2.0 spinnaker spinnaker:r v36d v38_original v38_original:r sparrow_min
