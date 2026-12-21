set -eu
d=research/experiments/landfall
python3 $d/frost.py
python3 $d/measure.py frost:bin/stride/frost.cpp frostproof:bin/stride/frostproof.cpp
while [ ! -s $d/flowgains.csv ];do sleep 2;done
python3 $d/four.py snow_A coast50 1.7 tempo:temporelease-cpu frost:frost-cpu proof:frostproof-cpu
python3 $d/paired_cpu.py snowgains frost/tempo/snow_A:snow_A proof/tempo/snow_A:snow_A
