set -e
D=research/experiments/sparrow
python3 "$D"/cutline.py
bash "$D"/compile.sh cutline
python3 -u "$D"/cutline_pilot.py
