set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh torque
python3 -u "$D"/torque_test.py
