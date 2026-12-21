set -eu
d=research/experiments/aurora
while [ ! -s $d/coast_evidence.csv ];do sleep 2;done
python3 $d/shorehold.py
WORKERS=9 python3 $d/four.py tidal tidal50 1.7 gem:gemtest-cpu tip:forktip-cpu compass:compass-cpu reef:reef-cpu cove:cove-cpu
python3 $d/paired_cpu.py tidal_evidence gem/compass/tidal:tidal gem/tip/tidal:tidal reef/gem/tidal:tidal cove/gem/tidal:tidal reef/tip/tidal:tidal cove/tip/tidal:tidal reef/compass/tidal:tidal cove/compass/tidal:tidal gem/tip/gem_A:leveltest,gem_B:verifygate,tidal:tidal gem/compass/gem_A:leveltest,gem_B:verifygate,tidal:tidal
