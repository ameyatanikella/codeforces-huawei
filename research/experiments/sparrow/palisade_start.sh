set -eo pipefail
D=research/experiments/sparrow
python3 "$D"/palisade.py
bash "$D"/compile.sh palisade
python3 -u "$D"/palisade_test.py
