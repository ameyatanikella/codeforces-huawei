set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh latcomp lattice
python3 -u "$D"/lattice_test.py
