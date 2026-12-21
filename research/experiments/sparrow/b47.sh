set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/juniper_live.py && bash "$D"/compile.sh juniper_live; } || exit 1; { python3 "$D"/sanderling.py sanderling puffin && bash "$D"/compile.sh sanderling sanderling_min puffin puffin_min; } || exit 1
{ python3 "$D"/check.py sanderling && python3 "$D"/check.py puffin && python3 "$D"/lexcmp.py sanderling puffin; } || exit 1
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min turnstone_min godwit_min teal_min gannet_min eider_min sanderling_min puffin_min stilt_min pochard_min'
python3 "$D"/vale.py
SEED=9311489 PANEL=1,2,3,5,6,9,10,12,13,18,20,23,24 python3 "$D"/bench.py juniperTest @"$B"/mixed 2 .63 $base juniper_live:16385 juniper_live:16386 juniper_live:16389 juniper_live:16392 juniper_live:16395 juniper_live:16453 juniper_live:16459 juniper_live:16517 juniper_live:16901 juniper_live:17413 juniper_live:18437 juniper_live:24581 juniper_live:49157 juniper_live:81925
python3 "$D"/juniper_results.py juniperTest
arms="$base juniper_live:0 juniper_live:1 juniper_live:2 juniper_live:3 juniper_live:4 juniper_live:5 juniper_live:6 juniper_live:7 juniper_live:8 juniper_live:9 juniper_live:10 juniper_live:11 juniper_live:12 juniper_live:69 juniper_live:32773 juniper_live:65541 juniper_live:16389 juniper_live:21 juniper_live:27 juniper_live:37 juniper_live:43 juniper_live:133 juniper_live:139 juniper_live:261 juniper_live:267 juniper_live:517 juniper_live:523 juniper_live:1029 juniper_live:1035 juniper_live:2053 juniper_live:2059 juniper_live:4101 juniper_live:4107 juniper_live:8197 juniper_live:8203 juniper_live:18 juniper_live:20 juniper_live:22 juniper_live:24 juniper_live:26 juniper_live:28 juniper_live:34 juniper_live:36 juniper_live:38 juniper_live:40 juniper_live:42 juniper_live:44"
SEED=9529457 python3 "$D"/bench.py juniperV @"$B"/vale 0 1.88 $arms
SEED=9658325 python3 "$D"/bench.py juniperM @"$B"/mesa 0 1.88 $arms
python3 "$D"/juniper_results.py juniperV juniperM
