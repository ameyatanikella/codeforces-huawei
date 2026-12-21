set -eu
d=research/experiments/landfall
a=research/experiments/aurora
python3 $d/build.py
python3 $d/measure.py landfall:bin/stride/landfall.cpp
python3 $a/robustset.py coast50 9335422320719
cp bin/stride/coast50/manifest.json $d/coast50.json
python3 $d/four.py land_A coast50 1.7 tempo:temporelease-cpu land:landfall-cpu
python3 $d/paired_cpu.py land_first land/tempo/land_A:land_A
