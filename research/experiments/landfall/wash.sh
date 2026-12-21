set -eu
d=research/experiments/landfall
python3 $d/measure.py wash:bin/stride/wash.cpp
python3 research/experiments/aurora/robustset.py salt50 316858749170
cp bin/stride/salt50/manifest.json $d/salt50.json
python3 $d/four.py salt_A salt50 1.7 tempo:temporelease-cpu eddy:eddyfinal-cpu wash:wash-cpu
python3 $d/paired_cpu.py washresults wash/tempo/salt_A:salt_A eddy/tempo/salt_A:salt_A wash/eddy/salt_A:salt_A
python3 $d/audit.py salt_A fixed_twice
