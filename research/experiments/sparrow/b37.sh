set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/salmon.py && python3 "$D"/loon.py loon dunlin scoter && bash "$D"/compile.sh salmon loon loon_min dunlin dunlin_min scoter scoter_min; } || exit 1
{ python3 "$D"/check.py loon && python3 "$D"/check.py dunlin && python3 "$D"/check.py scoter && python3 "$D"/lexcmp.py loon dunlin scoter; } || exit 1
base='ruff_min ruff_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min dunlin_min scoter_min'
bash "$D"/gradient_close.sh || echo "check gradient_close before analysis"
python3 "$D"/fjord.py
bash "$D"/cedar_build.sh > "$B"/cedar_build.log 2>&1 || echo "check cedar_build.log before the Cedar trial"
arms="$base salmon:0 salmon:1 salmon:2 salmon:3 salmon:4 salmon:5 salmon:6 salmon:7 salmon:8 salmon:9 salmon:10 salmon:11 salmon:12 salmon:13 salmon:14 salmon:15 salmon:16 salmon:17 salmon:18 salmon:19 salmon:20 salmon:21 salmon:22 salmon:23 salmon:24 salmon:25 salmon:26 salmon:27 salmon:28 salmon:29 salmon:30 salmon:31 salmon:32 salmon:33 salmon:34 salmon:35 salmon:36 salmon:37 salmon:38 salmon:39 salmon:40 salmon:41 salmon:42 salmon:43 salmon:44 salmon:45 salmon:46 salmon:47 salmon:48"
SEED=3584158 python3 "$D"/bench.py salmonP @"$B"/prairie 1 1.88 $arms
SEED=3640017 python3 "$D"/bench.py salmonT @"$B"/tundra 1 1.88 $arms
