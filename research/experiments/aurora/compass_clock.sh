set -eu
d=research/experiments/aurora
while [ ! -s "$d/return_evidence.csv" ];do sleep 3;done
python3 $d/delays.py beforeclock:research/sources/former_names/solver_compass.cpp afterclock:bin/stride/waypoint2.cpp
WORKERS=9 python3 $d/four.py baseclock fresh50 1.7 compass:beforeclock-cpu waypoint:afterclock-cpu
python3 $d/paired_cpu.py baseclock_evidence waypoint/compass/baseclock:baseclock
