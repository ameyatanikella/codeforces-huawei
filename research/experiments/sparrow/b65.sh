set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/census_audit.py && g++-16 -O3 -std=c++23 -march=native "$B"/census_audit.cpp -o "$B"/census_audit && "$B"/census_audit && python3 "$D"/census.py && bash "$D"/compile.sh census; } || exit 1; { python3 "$D"/waxwing.py waxwing tinamou auklet && bash "$D"/compile.sh waxwing waxwing_min tinamou tinamou_min auklet auklet_min; } || exit 1
{ python3 "$D"/check.py waxwing && python3 "$D"/check.py tinamou && python3 "$D"/check.py auklet && python3 "$D"/lexcmp.py waxwing tinamou auklet; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min waxwing_min tinamou_min auklet_min manakin_min lorikeet_min jacamar_min whimbrel_min swan_min goldcrest_min ibisbill_min spoonbill_min hawfinch_min'
study='waxwing_min tinamou_min auklet_min kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min'
bash "$D"/reservoir_probe.sh > "$B"/reservoir_probe.log 2>&1 || { tail -14 "$B"/reservoir_probe.log; echo "check reservoir"; }
bash "$D"/basalt_probe.sh > "$B"/basalt_probe.log 2>&1 || { tail -12 "$B"/basalt_probe.log; echo "check basalt"; }
bash "$D"/confluence_probe.sh > "$B"/confluence_probe.log 2>&1 || { tail -18 "$B"/confluence_probe.log; echo "check confluence"; }
bash "$D"/latch_probe.sh > "$B"/latch_probe.log 2>&1 || { tail -12 "$B"/latch_probe.log; echo "check latch"; }
SEED=2449512 PANEL=2,3,6,7,9,15,19,22,23,24,25 python3 "$D"/bench.py censusCheck @"$B"/broad 1 .63 $study census:32768 census:32773 census:32775 census:32789 census:33127 census:33413 census:34309
python3 "$D"/census_results.py censusCheck
arms="$study census:0 census:1 census:2 census:3 census:4 census:5 census:7 census:8 census:9 census:13 census:21 census:36 census:37 census:39 census:69 census:129 census:261 census:293 census:512 census:513 census:1024 census:1028 census:1029 census:1061"
SEED=8312457 python3 "$D"/bench.py censusT @"$B"/tundra 0 1.89 $arms
SEED=4958469 python3 "$D"/bench.py censusD @"$B"/dune 0 1.89 $arms
python3 "$D"/census_results.py censusT censusD|tee "$D"/census50.txt
SEED=8735591 python3 "$D"/bench.py censusH @"$B"/heath 1 1.89 $arms
SEED=8479721 python3 "$D"/bench.py censusL @"$B"/lagoon 2 1.89 $arms
python3 "$D"/census_results.py censusT censusD censusH censusL|tee "$D"/census100.txt
