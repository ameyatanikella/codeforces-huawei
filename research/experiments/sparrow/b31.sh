set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/spray.py && bash "$D"/compile.sh spray; } || exit 1
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min ruff_min loon_min scoter_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min dunlin_min'
arms="$base spray:0 spray:1 spray:2 spray:3 spray:4 spray:5 spray:6 spray:7 spray:8 spray:9 spray:10 spray:11 spray:12 spray:13 spray:14 spray:15 spray:16 spray:17 spray:18 spray:19 spray:20 spray:21 spray:22 spray:23 spray:256 spray:34 spray:38 spray:46 spray:50 spray:514 spray:518 spray:526 spray:530 spray:1026 spray:1030 spray:1038 spray:1042 spray:2050 spray:2054 spray:2062 spray:2066 spray:8194 spray:8198 spray:8206 spray:8210 spray:16386 spray:16390 spray:16398 spray:16402"
SEED=4109913 python3 "$D"/bench.py sprayB @"$B"/broad 2 1.8 $arms
SEED=4113208 python3 "$D"/bench.py sprayX @"$B"/mixed 0 1.8 $arms
SEED=4116503 python3 "$D"/bench.py sprayI @"$B"/indigo 0 1.8 $arms
SEED=4119798 python3 "$D"/bench.py sprayA @"$B"/alpine 2 1.8 $arms
