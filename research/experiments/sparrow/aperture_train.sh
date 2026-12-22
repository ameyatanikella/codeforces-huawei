set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh aperture
g++-16 -Wall -O3 -march=native -std=c++23 "$D"/aperture_fit.cpp -o "$B"/aperture_fit
python3 "$D"/aperture_data.py north south
"$B"/aperture_fit "$D"/aperture_north.lst "$D"/aperture_south.lst |tee "$D"/aperture_fit.txt
