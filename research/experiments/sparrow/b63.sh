set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/maturity.py bunting redwing brant && bash "$D"/compile.sh bunting bunting_min redwing redwing_min brant brant_min; } || exit 1
{ python3 "$D"/check.py bunting && python3 "$D"/check.py redwing && python3 "$D"/check.py brant && python3 "$D"/lexcmp.py bunting redwing brant; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min dovekie_min grackle_min warbler_min bunting_min redwing_min brant_min gull_min barbet_min munia_min pochard_min sanderling_min puffin_min coot_min fulmar_min razorbill_min egret_min drongo_min kiwi_min starling_min dipper_min robin_min redstart_min scaup_min cuckoo_min myna_min macaw_min thrush_min jay_min bittern_min manakin_min lorikeet_min jacamar_min whimbrel_min swan_min goldcrest_min ibisbill_min spoonbill_min hawfinch_min eagle_min ibis_min kite_min ruff_min crane_min auk_min petrel_min plume_min skua_min grebe_min avocet_min redpoll_min murre_min loon_min scoter_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min turnstone_min godwit_min eider_min gannet_min teal_min stilt_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
arms="$base cove:8192 cove:0 cove:1 cove:2 cove:4 cove:8 cove:16 cove:32 cove:64 cove:65 cove:96 cove:1120 cove:1088 cove:2144 cove:128 cove:256 cove:512 cove:4160 cove:4192 cove:5216 cove:4161"
SEED=7431343 python3 "$D"/bench.py coveB @"$B"/birch 2 1.86 $arms
SEED=7736731 python3 "$D"/bench.py coveS @"$B"/spruce 2 1.86 $arms
python3 "$D"/cove_results.py coveS coveB|tee "$D"/cove50.txt
arms='bunting_min redwing_min brant_min kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min dovekie_min grackle_min warbler_min cove:8192 cove:0 cove:1 cove:2 cove:4 cove:8 cove:16 cove:32 cove:64 cove:65 cove:96 cove:1120 cove:1088 cove:2144 cove:128 cove:256 cove:512 cove:4160 cove:4192 cove:5216 cove:4161'
SEED=7681469 python3 "$D"/bench.py coveP @"$B"/prairie 0 1.86 $arms
SEED=7236407 python3 "$D"/bench.py coveL @"$B"/lagoon 1 1.86 $arms
python3 "$D"/cove_results.py coveS coveB coveP coveL |tee "$D"/cove100.txt
