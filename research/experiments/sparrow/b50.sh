set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/bond_math.py && python3 "$D"/bond.py && bash "$D"/compile.sh bond; } || exit 1; { python3 "$D"/starling.py starling dipper robin && bash "$D"/compile.sh starling starling_min dipper dipper_min robin robin_min; } || exit 1
{ python3 "$D"/check.py starling && python3 "$D"/check.py dipper && python3 "$D"/check.py robin && python3 "$D"/lexcmp.py starling dipper robin; } || exit 1
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min turnstone_min godwit_min teal_min gannet_min eider_min sanderling_min puffin_min stilt_min pochard_min starling_min dipper_min robin_min fulmar_min razorbill_min coot_min egret_min drongo_min kiwi_min'
SEED=9084367 PANEL=1,3,4,6,9,10,12,13,15,17,20,23 python3 "$D"/bench.py bondTest @"$B"/mesa 2 .64 $base bond:65536 bond:65538 bond:65568 bond:65572 bond:65602 bond:65668 bond:65796 bond:66052 bond:66561 bond:68610 bond:67266
python3 "$D"/bond_results.py bondTest
arms="$base bond:131072 bond:16 bond:144 bond:528 bond:2050 bond:2178 bond:2116 bond:3073 bond:0 bond:2 bond:4 bond:32 bond:34 bond:36 bond:64 bond:66 bond:68 bond:128 bond:130 bond:132 bond:256 bond:258 bond:260 bond:512 bond:514 bond:516 bond:1024 bond:1026 bond:1028 bond:384 bond:386 bond:388 bond:576 bond:578 bond:580 bond:1025 bond:513 bond:129"
SEED=9264621 python3 "$D"/bench.py bondC @"$B"/canyon 1 1.9 $arms
SEED=9482165 python3 "$D"/bench.py bondL @"$B"/lagoon 1 1.9 $arms
python3 "$D"/bond_results.py bondC bondL
