set -eu
d=research/experiments/aurora
python3 $d/lab.py fastroot aurora fix bill cap continuity fast sundial regret fork deep recent_root
python3 $d/lab.py rememberroot aurora fix bill cap continuity fast sundial regret fork deep remember
python3 $d/lab.py earlyroot aurora fix bill cap continuity fast sundial regret fork deep recycle
python3 $d/measure.py fastroot:bin/stride/fastroot.cpp rememberroot:bin/stride/rememberroot.cpp earlyroot:bin/stride/earlyroot.cpp
WORKERS=9 python3 $d/four.py roots dev50 1.7 tip:forktip-cpu recent:fastroot-cpu context:rememberroot-cpu early:earlyroot-cpu
python3 $d/paired_cpu.py roots_evidence recent/tip/roots:roots context/tip/roots:roots early/tip/roots:roots
