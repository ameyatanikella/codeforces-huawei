set -e
D=research/experiments/sparrow
python3 "$D"/terrace.py
bash "$D"/compile.sh terrace
python3 -u "$D"/coast.py
python3 -u "$D"/terrace_test.py
