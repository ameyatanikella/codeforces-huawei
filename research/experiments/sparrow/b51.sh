set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/resin.py && bash "$D"/compile.sh resin; } || exit 1; { python3 "$D"/kagu.py kagu myna macaw && bash "$D"/compile.sh kagu kagu_min myna myna_min macaw macaw_min; } || exit 1
{ python3 "$D"/check.py kagu && python3 "$D"/check.py myna && python3 "$D"/check.py macaw && python3 "$D"/lexcmp.py kagu myna macaw; } || exit 1
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min turnstone_min godwit_min teal_min gannet_min eider_min sanderling_min puffin_min stilt_min pochard_min fulmar_min razorbill_min coot_min kagu_min myna_min macaw_min egret_min drongo_min kiwi_min starling_min dipper_min robin_min redstart_min scaup_min cuckoo_min'
bash "$D"/stow_probe.sh > "$B"/stow_probe.log 2>&1 || { tail -8 "$B"/stow_probe.log; echo "stow audit needs review"; }
SEED=8095738 PANEL=1,2,4,5,8,9,13,16,17,20,21,23,25 python3 "$D"/bench.py resinTest @"$B"/broad 1 .67 $base resin:4096 resin:4097 resin:4098 resin:4100 resin:4104 resin:4111 resin:4127 resin:4143 resin:6152 resin:6159 resin:5128 resin:4615
python3 "$D"/resin_results.py resinTest
arms="$base resin:8192 resin:0 resin:16 resin:32 resin:1 resin:17 resin:33 resin:2 resin:18 resin:34 resin:4 resin:20 resin:36 resin:7 resin:23 resin:39 resin:8 resin:24 resin:40 resin:9 resin:25 resin:41 resin:15 resin:31 resin:47 resin:72 resin:88 resin:104 resin:79 resin:95 resin:111 resin:1032 resin:1048 resin:1064 resin:1039 resin:1055 resin:1071 resin:2056 resin:2072 resin:2088 resin:2063 resin:2079 resin:2095 resin:256 resin:512 resin:263 resin:519 resin:207"
SEED=8107148 python3 "$D"/bench.py resinA @"$B"/alpine 3 1.87 $arms
SEED=8211867 python3 "$D"/bench.py resinH @"$B"/heath 3 1.87 $arms
python3 "$D"/resin_results.py resinA resinH
