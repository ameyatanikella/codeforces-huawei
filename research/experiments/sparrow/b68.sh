set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/talus_full.sh > "$B"/talusFull.log 2>&1 || { tail -12 "$B"/talusFull.log; exit 1; }; { python3 "$D"/talus.py ibisbill spoonbill hawfinch && bash "$D"/compile.sh ibisbill ibisbill_min spoonbill spoonbill_min hawfinch hawfinch_min; } || exit 1
{ python3 "$D"/check.py ibisbill && python3 "$D"/check.py spoonbill && python3 "$D"/check.py hawfinch && python3 "$D"/lexcmp.py ibisbill spoonbill hawfinch; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min ibisbill_min spoonbill_min hawfinch_min whimbrel_min swan_min goldcrest_min'
arms='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min ibisbill_min spoonbill_min hawfinch_min talus:0 talus:1 talus:2 talus:4 talus:8 talus:16 talus:24 talus:28 talus:29 talus:30 talus:62 talus:128 talus:158 talus:256 talus:286 talus:512 talus:513 talus:514 talus:541 talus:542'
bash "$D"/sorrel_probe.sh > "$B"/sorrel_probe.log 2>&1 || { tail -12 "$B"/sorrel_probe.log; echo "check sorrel"; }
bash "$D"/equinox_probe.sh > "$B"/equinox_probe.log 2>&1 || { tail -12 "$B"/equinox_probe.log; echo "check equinox"; }
SEED=6151433 python3 "$D"/bench.py talusF @"$B"/fjord 0 1.87 $arms
SEED=6572139 python3 "$D"/bench.py talusP @"$B"/prairie 2 1.87 $arms
python3 "$D"/talus_results.py talusF talusP|tee "$D"/talus50.txt
SEED=6772283 python3 "$D"/bench.py talusC @"$B"/canyon 1 1.87 $arms
SEED=8189151 python3 "$D"/bench.py talusT @"$B"/tundra 0 1.87 $arms
python3 "$D"/talus_results.py talusF talusP talusC talusT|tee "$D"/talus100.txt
