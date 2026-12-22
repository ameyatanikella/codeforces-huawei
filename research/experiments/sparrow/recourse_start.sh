set -e
D=research/experiments/sparrow
python3 "$D"/recourse.py
bash "$D"/compile.sh recourse
python3 -u "$D"/recourse_pilot.py
