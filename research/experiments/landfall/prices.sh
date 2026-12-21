set -eu
d=research/experiments/landfall
python3 $d/rank.py
python3 $d/measure.py azimuth:bin/stride/azimuth.cpp radar:bin/stride/radar.cpp
while [ ! -s $d/beamgains.csv ];do sleep 3;done
python3 $d/four.py rank_A coast50 1.7 tempo:temporelease-cpu azi:azimuth-cpu radar:radar-cpu
python3 $d/paired_cpu.py rankgains azi/tempo/rank_A:rank_A radar/tempo/rank_A:rank_A
