set -eo pipefail
D=research/experiments/sparrow
python3 -u "$D"/parallel_swap.py build
python3 -u "$D"/parallel_swap.py test
