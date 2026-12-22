set -eo pipefail
D=research/experiments/sparrow
python3 -u "$D"/external_replay.py run
python3 -u "$D"/external_replay.py test
