set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/curlew.py wigeon guillemot curlew && bash "$D"/compile.sh wigeon wigeon_min guillemot guillemot_min curlew curlew_min; } || exit 1
{ python3 "$D"/check.py wigeon && python3 "$D"/check.py guillemot && python3 "$D"/check.py curlew && python3 "$D"/lexcmp.py wigeon guillemot curlew; } || exit 1
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min wigeon_min guillemot_min curlew_min ruff_min'
arms="$base salmon:0 salmon:1 salmon:2 salmon:3 salmon:4 salmon:5 salmon:6 salmon:7 salmon:8 salmon:9 salmon:10 salmon:11 salmon:12 salmon:13 salmon:14 salmon:15 salmon:16 salmon:17 salmon:18 salmon:19 salmon:20 salmon:21 salmon:22 salmon:23 salmon:24 salmon:25 salmon:26 salmon:27 salmon:28 salmon:29 salmon:30 salmon:31 salmon:32 salmon:33 salmon:34 salmon:35 salmon:36 salmon:37 salmon:38 salmon:39 salmon:40 salmon:41 salmon:42 salmon:43 salmon:44 salmon:45 salmon:46 salmon:47 salmon:48"
SEED=3695876 python3 "$D"/bench.py salmonF @"$B"/fjord 0 1.88 $arms
SEED=3751735 python3 "$D"/bench.py salmonD @"$B"/dune 0 1.88 $arms
