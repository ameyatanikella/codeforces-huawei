set -e
D=research/experiments/sparrow
python3 "$D"/yoke.py
bash "$D"/compile.sh yoke
python3 -u "$D"/yoke_test.py
