set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh leash
python3 -u "$D"/leash_test.py
if ! bash "$D"/torque_start.sh >bin/sparrow/torque_start.log 2>&1;then echo "Check torque_start";fi
