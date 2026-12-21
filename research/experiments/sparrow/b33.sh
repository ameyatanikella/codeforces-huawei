set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/flock.py && bash "$D"/compile.sh flock; } || exit 1
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min ruff_min loon_min scoter_min wigeon_min guillemot_min curlew_min dunlin_min'
arms="$base flock:0 flock:1 flock:2 flock:4 flock:8 flock:16 flock:32 flock:64 flock:128 flock:256 flock:512 flock:1024 flock:2048 flock:4096 flock:8192 flock:16384 flock:32768 flock:65536 flock:131072 flock:262144 flock:524288 flock:1048576 flock:2097152 flock:4194304 flock:8388608 flock:33554432 flock:67108864 flock:134217728 flock:66 flock:72 flock:2112 flock:8256 flock:65600 flock:130 flock:136 flock:2176 flock:8320 flock:65664 flock:258 flock:264 flock:2304 flock:8448 flock:65792 flock:514 flock:520 flock:2560 flock:8704 flock:66048 flock:580 flock:642 flock:769 flock:104 flock:524328 flock:32802 flock:4196352"
SEED=3518864 python3 "$D"/bench.py flockB @"$B"/broad 2 1.72 $arms
SEED=4290307 python3 "$D"/bench.py flockX @"$B"/mixed 1 1.72 $arms
SEED=5061750 python3 "$D"/bench.py flockT @"$B"/tundra 2 1.72 $arms
SEED=5833193 python3 "$D"/bench.py flockP @"$B"/prairie 2 1.72 $arms
