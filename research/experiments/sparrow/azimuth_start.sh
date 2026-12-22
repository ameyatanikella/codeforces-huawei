set -e
D=research/experiments/sparrow
python3 "$D"/azimuth.py
bash "$D"/compile.sh azimuth
python3 -u "$D"/azimuth_pilot.py
