set -eo pipefail
D=research/experiments/sparrow
python3 -u "$D"/audit117.py | tee "$D"/audit117_result.txt
python3 -u "$D"/transfer95.py
