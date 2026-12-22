set -e
D=research/experiments/sparrow
for v in helmsman azimuth zephyr mantle;do python3 "$D"/$v.py;done
bash "$D"/compile.sh helmsman azimuth zephyr mantle
python3 -u "$D"/compass25.py
