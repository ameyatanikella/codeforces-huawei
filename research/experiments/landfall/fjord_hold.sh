set -eu
d=research/experiments/landfall
while [ ! -s $d/newgains.csv ];do sleep 2;done
python3 $d/four.py fjord_B ice50 1.7 tempo:temporelease-cpu fjord:fjordfinal-cpu
python3 $d/paired_cpu.py tidehold fjord/tempo/fjord_B:fjord_B fjord/tempo/fjord_A:fjord_A,fjord_B:fjord_B
python3 $d/audit.py fjord_B
date
