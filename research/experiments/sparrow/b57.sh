set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/quarry_math.py && python3 "$D"/quarry_audit.py && g++-16 -std=c++23 -O3 -march=native "$B"/quarry_audit.cpp -o "$B"/quarry_audit && "$B"/quarry_audit && python3 "$D"/quarry.py && bash "$D"/compile.sh quarry; } || exit 1; { python3 "$D"/thrush.py thrush jay bittern && bash "$D"/compile.sh thrush thrush_min jay jay_min bittern bittern_min; } || exit 1
{ python3 "$D"/check.py thrush && python3 "$D"/check.py jay && python3 "$D"/check.py bittern && python3 "$D"/lexcmp.py thrush jay bittern; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min turnstone_min godwit_min teal_min gannet_min eider_min sanderling_min puffin_min stilt_min pochard_min fulmar_min razorbill_min coot_min myna_min macaw_min egret_min drongo_min kiwi_min starling_min dipper_min robin_min redstart_min scaup_min cuckoo_min thrush_min jay_min bittern_min dunlin_min'
bash "$D"/barrier_probe.sh > "$B"/barrier_probe.log 2>&1 || { tail -8 "$B"/barrier_probe.log; echo "barrier check needs review"; }
python3 "$D"/willow.py
arms="$base quarry:8192 quarry:0 quarry:1 quarry:2 quarry:4 quarry:8 quarry:17 quarry:33 quarry:65 quarry:129 quarry:513 quarry:2048 quarry:2050 quarry:2051 quarry:2066 quarry:2082 quarry:2114 quarry:2178 quarry:256 quarry:260 quarry:264 quarry:268 quarry:396 quarry:12 quarry:140 quarry:2063 quarry:2079 quarry:2319 quarry:2447 quarry:2831"
SEED=6323381 python3 "$D"/bench.py quarryW @"$B"/willow 0 1.89 $arms
python3 "$D"/quarry_results.py quarryW
SEED=6594422 python3 "$D"/bench.py quarryA @"$B"/aspen 0 1.89 $arms
python3 "$D"/quarry_results.py quarryW quarryA
