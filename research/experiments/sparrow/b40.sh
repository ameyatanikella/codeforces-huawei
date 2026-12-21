set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/cedar_live.py && bash "$D"/compile.sh cedar_live; } || exit 1; { python3 "$D"/lapwing.py lapwing jacana chough && bash "$D"/compile.sh lapwing lapwing_min jacana jacana_min chough chough_min; } || exit 1
{ python3 "$D"/check.py lapwing && python3 "$D"/check.py jacana && python3 "$D"/check.py chough && python3 "$D"/lexcmp.py lapwing jacana chough; } || exit 1
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min'
bash "$D"/b43a.sh > "$B"/b43a.log 2>&1 || echo "check b43a.log before using Rowan"
arms="$base cedar_live:0 cedar_live:1 cedar_live:2 cedar_live:3 cedar_live:4 cedar_live:8 cedar_live:16 cedar_live:32 cedar_live:64 cedar_live:96 cedar_live:128 cedar_live:256 cedar_live:512 cedar_live:1024 cedar_live:2048 cedar_live:4096 cedar_live:8192 cedar_live:16384 cedar_live:32768 cedar_live:65536 cedar_live:131072 cedar_live:262144 cedar_live:524288 cedar_live:1048576 cedar_live:2097152 cedar_live:132 cedar_live:136 cedar_live:224 cedar_live:260 cedar_live:264 cedar_live:352 cedar_live:516 cedar_live:520 cedar_live:608 cedar_live:1028 cedar_live:1032 cedar_live:1120 cedar_live:2052 cedar_live:2056 cedar_live:2144 cedar_live:4100 cedar_live:4104 cedar_live:4192 cedar_live:8196 cedar_live:8200 cedar_live:8288 cedar_live:384 cedar_live:640 cedar_live:1152 cedar_live:768 cedar_live:480 cedar_live:736 cedar_live:1376 cedar_live:864 cedar_live:2176 cedar_live:4224"
SEED=6549119 python3 "$D"/bench.py cedarP @"$B"/prairie 2 1.86 $arms
SEED=6771017 python3 "$D"/bench.py cedarT @"$B"/tundra 2 1.86 $arms
python3 "$D"/cedar_results.py cedarP cedarT
