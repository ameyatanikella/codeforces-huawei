set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/resume_lagoon.py; { python3 "$D"/redstart.py redstart scaup cuckoo && bash "$D"/compile.sh redstart redstart_min scaup scaup_min cuckoo cuckoo_min; } || exit 1
{ python3 "$D"/check.py redstart && python3 "$D"/check.py scaup && python3 "$D"/check.py cuckoo && python3 "$D"/lexcmp.py redstart scaup cuckoo; } || exit 1
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min turnstone_min godwit_min teal_min gannet_min eider_min sanderling_min puffin_min stilt_min pochard_min fulmar_min razorbill_min coot_min egret_min drongo_min kiwi_min redstart_min scaup_min cuckoo_min starling_min dipper_min robin_min'
/usr/bin/caffeinate -i python3 "$D"/progress_build.py 63 kiwi starling dipper robin
names="$(cat "$B"/observe_arms.txt)"
study="dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r falcon_min redstart_min scaup_min cuckoo_min $names"
SEED=7109947 /usr/bin/caffeinate -i python3 "$D"/bench.py observeL @"$B"/lagoon 2 1.89 $study
python3 "$D"/progress_results.py observeL
SEED=7092814 /usr/bin/caffeinate -i python3 "$D"/bench.py observeM @"$B"/mesa 2 1.89 $study
python3 "$D"/progress_results.py observeL observeM
