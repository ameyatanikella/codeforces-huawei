set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/tile.py && python3 "$D"/flock.py && bash "$D"/compile.sh tile flock flockTest; } || exit 1
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min ruff_min loon_min scoter_min wigeon_min guillemot_min curlew_min dunlin_min'
REF=studyLagoon GROUP="$B"/lagoon ARM=ruff_min python3 "$D"/probe.py flockAudit flockTest .13 0 1 2 4 8
SEED=444892 PANEL=1,2,4,6,10,14,15,18,21,23 python3 "$D"/bench.py flockSmoke @"$B"/indigo 0 .52 $base flock:16777216 flock:16779264 flock:16777344 flock:16777480 flock:20971520
arms="$base tile:0 tile:1 tile:2 tile:4 tile:8 tile:16 tile:32 tile:64 tile:128 tile:256 tile:512 tile:1024 tile:2048 tile:4096 tile:8192 tile:16384 tile:32768 tile:65536 tile:131072 tile:262144 tile:524288 tile:1048576 tile:2097152 tile:4194304 tile:8388608 tile:16777216 tile:67108864 tile:5 tile:9 tile:33 tile:65 tile:513 tile:1025 tile:2049 tile:4097 tile:16385 tile:65537 tile:131073 tile:2097153 tile:4194305 tile:8388609 tile:130 tile:18 tile:68 tile:136 tile:144 tile:640 tile:17408 tile:4112 tile:81920 tile:69632"
SEED=51884293 python3 "$D"/bench.py tileT @"$B"/tundra 1 1.75 $arms
SEED=52163104 python3 "$D"/bench.py tileP @"$B"/prairie 1 1.75 $arms
SEED=52441915 python3 "$D"/bench.py tileC @"$B"/canyon 1 1.75 $arms
SEED=52720726 python3 "$D"/bench.py tileL @"$B"/lagoon 2 1.75 $arms
