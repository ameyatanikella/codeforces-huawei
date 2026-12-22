set -eo pipefail
D=research/experiments/sparrow
python3 -u "$D"/outrigger.py publish
python3 "$D"/onward_test.py build
bash "$D"/compile.sh onward outrigger
python3 -u "$D"/onward_test.py audit
