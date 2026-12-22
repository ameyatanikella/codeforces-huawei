set -eo pipefail
D=research/experiments/sparrow
python3 "$D"/firelight.py budgerigar waxbill parakeet
python3 "$D"/firelight_trial.py
