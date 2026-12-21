set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/barrier_math.py
python3 "$D"/barrier.py
bash "$D"/compile.sh barrier
refs="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min"
SEED=8483275 PANEL=6,7,8,9,10,11,12,13,14,15,16,17,18,21,23,25 python3 "$D"/bench.py barrierCheck @"$B"/broad 2 .65 $refs barrier:8192 barrier:4096 barrier:4097 barrier:4101 barrier:4105 barrier:4109 barrier:4116 barrier:4132 barrier:4225 barrier:4229 barrier:4237 barrier:4485 barrier:4493
python3 "$D"/barrier_results.py barrierCheck
SEED=8466891 python3 "$D"/bench.py barrierShort @"$B"/mesa 1 .79 $refs barrier:8192 barrier:0 barrier:4 barrier:12 barrier:132 barrier:140 barrier:260 barrier:388 barrier:389
python3 "$D"/barrier_results.py barrierShort
