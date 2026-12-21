set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/beam_meter.py
g++-16 -O3 -std=c++23 -march=native "$B"/beamMeter_min.cpp -o "$B"/beamMeter_min
echo 1|/usr/bin/time -p "$B"/beamMeter_min
