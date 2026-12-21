set -eu
d=research/experiments/landfall
python3 $d/debts.py
python3 $d/measure.py wake:bin/stride/wake.cpp eddy:bin/stride/eddy.cpp
while [ ! -s $d/rankgains.csv ];do sleep 2;done
python3 $d/four.py flow_A coast50 1.7 tempo:temporelease-cpu wake:wake-cpu eddy:eddy-cpu
python3 $d/paired_cpu.py flowgains wake/tempo/flow_A:flow_A eddy/tempo/flow_A:flow_A
