set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/orchard_math.py && python3 "$D"/orchard.py && bash "$D"/compile.sh orchard; } || exit 1; { python3 "$D"/whimbrel.py whimbrel swan goldcrest && bash "$D"/compile.sh whimbrel whimbrel_min swan swan_min goldcrest goldcrest_min; } || exit 1
{ python3 "$D"/check.py whimbrel && python3 "$D"/check.py swan && python3 "$D"/check.py goldcrest && python3 "$D"/lexcmp.py whimbrel swan goldcrest; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min turnstone_min godwit_min teal_min gannet_min eider_min sanderling_min puffin_min stilt_min pochard_min fulmar_min razorbill_min coot_min egret_min drongo_min kiwi_min whimbrel_min swan_min goldcrest_min starling_min dipper_min robin_min redstart_min scaup_min cuckoo_min myna_min macaw_min dunlin_min thrush_min jay_min bittern_min gull_min barbet_min munia_min manakin_min lorikeet_min jacamar_min'
bash "$D"/talus_probe.sh > "$B"/talus_probe.log 2>&1 || { tail -12 "$B"/talus_probe.log; echo "check talus"; }
SEED=9787451 PANEL=1,2,5,6,7,8,9,11,13,14,15,16,18,20 python3 "$D"/bench.py orchardTest @"$B"/broad 0 .68 $base orchard:65536 orchard:65537 orchard:65538 orchard:65540 orchard:65552 orchard:65600 orchard:65664 orchard:66048 orchard:66570 orchard:67584 orchard:69632 orchard:73728 orchard:73768 orchard:81920
python3 "$D"/orchard_results.py orchardTest
arms="$base orchard:32768 orchard:0 orchard:2048 orchard:4096 orchard:1 orchard:2049 orchard:4097 orchard:2 orchard:2050 orchard:4098 orchard:4 orchard:2052 orchard:4100 orchard:8 orchard:2056 orchard:4104 orchard:16 orchard:2064 orchard:4112 orchard:32 orchard:2080 orchard:4128 orchard:64 orchard:2112 orchard:4160 orchard:128 orchard:2176 orchard:4224 orchard:256 orchard:2304 orchard:4352 orchard:512 orchard:2560 orchard:4608 orchard:1024 orchard:3072 orchard:5120 orchard:1034 orchard:3082 orchard:5130 orchard:8192 orchard:10240 orchard:12288 orchard:8232 orchard:10280 orchard:12328 orchard:16384 orchard:18432 orchard:20480"
SEED=9903725 python3 "$D"/bench.py orchardC @"$B"/canyon 0 1.87 $arms
SEED=9986555 python3 "$D"/bench.py orchardT @"$B"/tundra 1 1.87 $arms
python3 "$D"/orchard_results.py orchardC orchardT
