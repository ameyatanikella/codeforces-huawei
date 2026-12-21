set -eu
d=research/experiments/aurora
python3 $d/shores.py
python3 $d/measure.py reef:bin/stride/reef.cpp cove:bin/stride/cove.cpp
while [ ! -f $d/gem_evidence.csv ];do sleep 1;done
WORKERS=9 python3 $d/four.py coasts levelfresh50 1.7 reef:reef-cpu cove:cove-cpu
python3 $d/paired_cpu.py coast_evidence reef/tip/coasts:leveltest cove/tip/coasts:leveltest reef/gem/coasts:gem_A cove/gem/coasts:gem_A reef/compass/coasts:leveltest cove/compass/coasts:leveltest
