set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/pendulum.py
bash "$D"/compile.sh pendulum
base="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min spoonbill_min"
SEED=6724327 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py pendulumCheck @"$B"/broad 1 .77 $base pendulum:32768 pendulum:32769 pendulum:32770 pendulum:32772 pendulum:32777 pendulum:32778 pendulum:32780 pendulum:33281 pendulum:33282
python3 "$D"/pendulum_results.py pendulumCheck
