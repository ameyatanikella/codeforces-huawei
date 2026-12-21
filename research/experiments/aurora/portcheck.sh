set -eu
d=research/experiments/aurora
python3 $d/pier.py
python3 $d/measure.py pier:bin/stride/pier.cpp
python3 $d/robustset.py harborhold50 584123048726
cp bin/stride/harborhold50/manifest.json $d/harborset.json
python3 $d/four.py portblind harborhold50 1.7 cove:cove-cpu keel:keel-cpu pier:pier-cpu gem:gemtest-cpu
python3 $d/paired_cpu.py portblind_evidence cove/gem/portblind:portblind keel/cove/portblind:portblind keel/cove/porttest:porttest,portblind:portblind pier/cove/portblind:portblind keel/gem/portblind:portblind pier/gem/portblind:portblind cove/gem/tidal:tidal,portblind:portblind
