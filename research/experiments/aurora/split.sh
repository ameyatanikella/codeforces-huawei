set -eu
d=research/experiments/aurora
python3 $d/lab.py forkroot aurora fix bill cap continuity fast sundial regret fork
python3 $d/lab.py forktip aurora fix bill cap continuity fast sundial regret fork deep
python3 $d/measure.py forkroot:bin/stride/forkroot.cpp forktip:bin/stride/forktip.cpp
WORKERS=9 python3 $d/four.py splits dev50 1.7 capstan:capstan2-cpu root:forkroot-cpu tip:forktip-cpu
python3 $d/paired_cpu.py splits_evidence root/capstan/splits:splits tip/capstan/splits:splits
