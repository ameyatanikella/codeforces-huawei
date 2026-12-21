set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/rowan_live.py && bash "$D"/compile.sh rowan_live; } || exit 1; bash "$D"/wind_build.sh > "$B"/wind_build.log 2>&1 || echo "Check wind_build.log"; { python3 "$D"/gannet.py gannet eider && bash "$D"/compile.sh gannet gannet_min eider eider_min; } || exit 1
{ python3 "$D"/check.py gannet && python3 "$D"/check.py eider && python3 "$D"/lexcmp.py gannet eider; } || exit 1
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min gannet_min eider_min turnstone_min godwit_min teal_min'
if [ -e "$B"/windready ];then
SEED=5234792 PANEL=1,2,4,6,10,13,16,19,21,23,24 python3 "$D"/bench.py windTest @"$B"/mixed 1 .52 dunlin_min dunlin_min:r spinnaker v36d v38_original v38_original:r windbreak:48 windbreak:16
python3 "$D"/wind_results.py windTest || echo "Check windTest diagnostics"
fi
arms="$base rowan_live:0 rowan_live:2050 rowan_live:2060 rowan_live:1 rowan_live:2 rowan_live:3 rowan_live:4 rowan_live:5 rowan_live:6 rowan_live:7 rowan_live:8 rowan_live:9 rowan_live:10 rowan_live:11 rowan_live:12 rowan_live:17 rowan_live:18 rowan_live:19 rowan_live:21 rowan_live:24 rowan_live:26 rowan_live:27 rowan_live:28 rowan_live:33 rowan_live:34 rowan_live:35 rowan_live:37 rowan_live:40 rowan_live:42 rowan_live:43 rowan_live:44 rowan_live:66 rowan_live:75 rowan_live:130 rowan_live:139 rowan_live:258 rowan_live:267 rowan_live:514 rowan_live:523 rowan_live:1026 rowan_live:1035"
SEED=7113503 python3 "$D"/bench.py rowanP @"$B"/prairie 1 1.88 $arms
SEED=7327338 python3 "$D"/bench.py rowanT @"$B"/tundra 1 1.88 $arms
python3 "$D"/rowan_results.py rowanP rowanT
