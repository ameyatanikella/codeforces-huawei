set -eo pipefail
D=research/experiments/sparrow
python3 -u "$D"/solstice.py reserve
python3 "$D"/fresh_pair.py solsticeF1 solsticeF2 solsticeF3 solsticeF4
