set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh skein
python3 -u "$D"/skein_test.py
