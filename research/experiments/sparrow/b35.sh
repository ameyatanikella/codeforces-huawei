set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/crescent.py && bash "$D"/compile.sh crescent; } || exit 1
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min ruff_min loon_min scoter_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min dunlin_min'
SEED=446578 PANEL=1,2,4,6,7,10,14,15,18,21,23 python3 "$D"/bench.py crescentTest @"$B"/lagoon 0 .43 $base crescent:16777216 crescent:16779264 crescent:17305600 crescent:20979712 crescent:17047552
arms="$base crescent:0 crescent:1 crescent:2 crescent:4 crescent:8 crescent:16 crescent:32 crescent:64 crescent:128 crescent:256 crescent:512 crescent:1024 crescent:2048 crescent:4096 crescent:8192 crescent:16384 crescent:32768 crescent:65536 crescent:524288 crescent:1048576 crescent:2097152 crescent:2049 crescent:2050 crescent:2056 crescent:2112 crescent:2560 crescent:34816 crescent:133120 crescent:264192 crescent:4196352 crescent:8423424 crescent:4458496 crescent:4097 crescent:4098 crescent:4104 crescent:4160 crescent:4608 crescent:36864 crescent:135168 crescent:266240 crescent:4198400 crescent:8425472 crescent:4460544 crescent:130 crescent:129 crescent:132 crescent:80 crescent:524800 crescent:1049088"
SEED=132498147 python3 "$D"/bench.py crescentB @"$B"/broad 1 1.81 $arms
SEED=132503079 python3 "$D"/bench.py crescentX @"$B"/mixed 2 1.81 $arms
