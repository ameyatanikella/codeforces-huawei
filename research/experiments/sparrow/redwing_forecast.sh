set -eo pipefail
D=research/experiments/sparrow
python3 -u "$D"/forecast_next.py run firstFlight redwing pratincole
