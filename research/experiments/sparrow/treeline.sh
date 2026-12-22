set -eo pipefail
python3 research/experiments/sparrow/treeline.py build
D=research/experiments/sparrow
bash "$D"/compile.sh glacier
python3 "$D"/glacier_screen.py
python3 "$D"/treeline.py 0 1
