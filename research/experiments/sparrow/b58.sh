set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/stow.py && bash "$D"/compile.sh stow; } || exit 1
true
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min turnstone_min godwit_min teal_min gannet_min eider_min sanderling_min puffin_min stilt_min pochard_min fulmar_min razorbill_min coot_min kagu_min myna_min macaw_min egret_min drongo_min kiwi_min starling_min dipper_min robin_min redstart_min scaup_min cuckoo_min'
arms="$base stow:8192 stow:0 stow:1 stow:2 stow:4 stow:8 stow:16 stow:32 stow:64 stow:1024 stow:2048 stow:4096 stow:2049 stow:2050 stow:4098 stow:128 stow:129 stow:130 stow:132 stow:136 stow:144 stow:160 stow:192 stow:384 stow:385 stow:386 stow:640 stow:641 stow:642 stow:644 stow:896 stow:897 stow:898 stow:2176 stow:4224 stow:6274"
SEED=2759810 python3 "$D"/bench.py stowW @"$B"/willow 1 1.87 $arms
python3 "$D"/stow_results.py stowW
SEED=2952944 python3 "$D"/bench.py stowA @"$B"/aspen 1 1.87 $arms
python3 "$D"/stow_results.py stowW stowA
