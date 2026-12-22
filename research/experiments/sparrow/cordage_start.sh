set -eo pipefail
D=research/experiments/sparrow
python3 -u "$D"/cordage_screen.py choice
python3 -u "$D"/cordage.py build
bash "$D"/compile.sh cordage
python3 -u "$D"/cordage_screen.py pilot
python3 -u "$D"/cordage_screen.py dev
python3 -u "$D"/cordage_screen.py reserve
