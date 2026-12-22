set -e
D=research/experiments/sparrow
python3 "$D"/rewind.py
bash "$D"/compile.sh rewind_lab
python3 -u "$D"/rewind_pilot.py
