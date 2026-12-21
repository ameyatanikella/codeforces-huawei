set -eu
d=research/experiments/landfall
python3 $d/endpoint_proof.py; python3 $d/measure.py shoreproof:bin/stride/shoreproof.cpp
while [ ! -s $d/land_first.csv ];do sleep 1;done
python3 $d/four.py land_replay coast50 1.7 track:shoreproof-cpu
