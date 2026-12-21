set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/manakin.py manakin lorikeet jacamar && bash "$D"/compile.sh manakin manakin_min lorikeet lorikeet_min jacamar jacamar_min; } || exit 1
{ python3 "$D"/check.py manakin && python3 "$D"/check.py lorikeet && python3 "$D"/check.py jacamar && python3 "$D"/lexcmp.py manakin lorikeet jacamar; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min manakin_min lorikeet_min jacamar_min gull_min barbet_min munia_min'
bash "$D"/all_splits.sh > "$B"/all_splits.log 2>&1 || { tail -8 "$B"/all_splits.log; echo "check splits"; }
bash "$D"/brass_probe.sh > "$B"/brass_probe.log 2>&1 || { tail -10 "$B"/brass_probe.log; echo "check brass"; }
bash "$D"/cove_probe.sh > "$B"/cove_probe.log 2>&1 || { tail -10 "$B"/cove_probe.log; echo "check cove"; }
common='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min manakin_min lorikeet_min jacamar_min barrier:8192 barrier:4 barrier:260 barrier:132 barrier:388 barrier:128 barrier:140 barrier:396 barrier:0 barrier:12 barrier:262 barrier:390 barrier:261 barrier:389 barrier:452 barrier:276 barrier:292'
SEED=9198402 python3 "$D"/bench.py barrierW @"$B"/willow 2 1.87 $common
SEED=9174593 python3 "$D"/bench.py barrierA @"$B"/aspen 2 1.87 $common
python3 "$D"/barrier_results.py barrierW barrierA
SEED=8594457 python3 "$D"/bench.py barrierV @"$B"/vale 2 1.87 $common
SEED=8699147 python3 "$D"/bench.py barrierI @"$B"/indigo 2 1.87 $common
python3 "$D"/barrier_results.py barrierW barrierA barrierV barrierI|tee "$D"/barrier100.txt
