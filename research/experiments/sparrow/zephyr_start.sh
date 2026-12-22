set -e
D=research/experiments/sparrow
python3 "$D"/zephyr.py
bash "$D"/compile.sh zephyr
python3 -u "$D"/zephyr_pilot.py
