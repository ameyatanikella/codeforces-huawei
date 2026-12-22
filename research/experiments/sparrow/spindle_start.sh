set -e
D=research/experiments/sparrow
python3 "$D"/spindle.py
bash "$D"/compile.sh spindle
python3 -u "$D"/doublerose.py build
python3 -u "$D"/doublerose.py test
python3 -u "$D"/spindle_test.py
