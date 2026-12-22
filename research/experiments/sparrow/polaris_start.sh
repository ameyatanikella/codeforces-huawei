set -e
D=research/experiments/sparrow
python3 "$D"/polaris.py
bash "$D"/compile.sh polaris
python3 -u "$D"/polaris_pilot.py
