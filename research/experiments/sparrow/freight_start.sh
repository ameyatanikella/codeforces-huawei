set -eo pipefail
D=research/experiments/sparrow
python3 "$D"/freight_verify.py
bash "$D"/compile.sh freight
python3 -u "$D"/freight_test.py
