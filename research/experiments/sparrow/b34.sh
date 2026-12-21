set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/pinwheel.py && bash "$D"/compile.sh pinwheel; } || exit 1
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min ruff_min loon_min scoter_min wigeon_min guillemot_min curlew_min dunlin_min'
SEED=7448159 PANEL=1,2,4,6,10,14,15,18,21,23 python3 "$D"/bench.py wheelSmoke @"$B"/indigo 1 .46 $base pinwheel:134217728 pinwheel:134217744 pinwheel:134217730 pinwheel:402653184
arms="$base pinwheel:0 pinwheel:1 pinwheel:2 pinwheel:4 pinwheel:8 pinwheel:16 pinwheel:32 pinwheel:64 pinwheel:128 pinwheel:256 pinwheel:512 pinwheel:1024 pinwheel:2048 pinwheel:4096 pinwheel:8192 pinwheel:16384 pinwheel:32768 pinwheel:65536 pinwheel:131072 pinwheel:262144 pinwheel:524288 pinwheel:1048576 pinwheel:2097152 pinwheel:4194304 pinwheel:8388608 pinwheel:16777216 pinwheel:33554432 pinwheel:67108864 pinwheel:268435456 pinwheel:536870912 pinwheel:17 pinwheel:18 pinwheel:20 pinwheel:528 pinwheel:67108880 pinwheel:33 pinwheel:34 pinwheel:36 pinwheel:544 pinwheel:67108896 pinwheel:524289 pinwheel:524290 pinwheel:524292 pinwheel:524800 pinwheel:67633152 pinwheel:268435457 pinwheel:268435458 pinwheel:268435460 pinwheel:268435968 pinwheel:335544320 pinwheel:82 pinwheel:2097666 pinwheel:4194320 pinwheel:2056 pinwheel:16777232"
SEED=81189311 python3 "$D"/bench.py wheelI @"$B"/indigo 2 1.77 $arms
SEED=81464444 python3 "$D"/bench.py wheelL @"$B"/lagoon 1 1.77 $arms
SEED=81739577 python3 "$D"/bench.py wheelT @"$B"/tundra 0 1.77 $arms
SEED=82014710 python3 "$D"/bench.py wheelP @"$B"/prairie 0 1.77 $arms
