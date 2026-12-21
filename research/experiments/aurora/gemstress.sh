set -eu
d=research/experiments/aurora
python3 $d/gemstats.py
clang++ -std=c++23 -O3 -march=native bin/stride/gemcount.cpp -o bin/stride/gemocc
clang++ -std=c++23 -O3 -march=native bin/stride/gemwall.cpp -o bin/stride/gemwall
while [ ! -s $d/tidal_evidence.csv ];do sleep 2;done
python3 $d/four.py gemguard bills 4.0 gem:gemwall
python3 $d/four.py gem_cliffs cliffs 1.7 gem:gemwall
python3 $d/four.py gem_density edges2 1.6 gem:gemwall
python3 $d/meridian_limits.py gem
python3 $d/four.py gemcount tidal50 1.7 gem:gemocc
python3 $d/gemstats.py gemcount
