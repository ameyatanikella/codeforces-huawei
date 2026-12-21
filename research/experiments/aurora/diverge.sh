set -eu
d=research/experiments/aurora
python3 $d/lab.py bearing7 aurora fix bill cap fork deep
python3 $d/lab.py spur7 aurora fix bill cap continuity fast sundial regret fork deep discrepancy
python3 $d/lab.py sound7 aurora fix bill cap fork deep discrepancy
python3 $d/measure.py bearing7:bin/stride/bearing7.cpp spur7:bin/stride/spur7.cpp sound7:bin/stride/sound7.cpp
WORKERS=9 python3 $d/four.py diverge blind50 1.7 compass:compass-cpu tip:forktip-cpu bearing:bearing7-cpu sound:sound7-cpu spur:spur7-cpu
python3 $d/paired_cpu.py divergence bearing/compass/diverge:diverge bearing/tip/diverge:diverge sound/compass/diverge:diverge sound/tip/diverge:diverge spur/tip/diverge:diverge spur/compass/diverge:diverge tip/compass/diverge:diverge
