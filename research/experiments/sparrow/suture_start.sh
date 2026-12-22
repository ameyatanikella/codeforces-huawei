set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh suture
python3 "$D"/suture_trial.py
