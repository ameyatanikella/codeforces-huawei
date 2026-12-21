set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/bow.py && bash "$D"/compile.sh bow; } || exit 1; { python3 "$D"/coucal.py coucal stork mallard && bash "$D"/compile.sh coucal coucal_min stork stork_min mallard mallard_min; } || exit 1
{ python3 "$D"/check.py coucal && python3 "$D"/check.py stork && python3 "$D"/check.py mallard && python3 "$D"/lexcmp.py coucal stork mallard; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min turnstone_min godwit_min teal_min gannet_min eider_min sanderling_min puffin_min stilt_min pochard_min coucal_min stork_min mallard_min fulmar_min razorbill_min coot_min egret_min drongo_min kiwi_min starling_min dipper_min robin_min redstart_min scaup_min cuckoo_min myna_min macaw_min dunlin_min thrush_min jay_min bittern_min gull_min barbet_min munia_min manakin_min lorikeet_min jacamar_min whimbrel_min swan_min goldcrest_min ibisbill_min spoonbill_min hawfinch_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
SEED=9488437 PANEL=1,2,4,6,9,10,12,15,16,19,22,24 python3 "$D"/bench.py bowTest @"$B"/canyon 0 .72 $base bow:65537 bow:65539 bow:65553 bow:65569 bow:65585 bow:65633 bow:65793 bow:67585 bow:69633 bow:73729 bow:81921 bow:84081
python3 "$D"/bow_results.py bowTest
arms="$base bow:0 bow:1 bow:3 bow:32768 bow:131072 bow:5 bow:9 bow:17 bow:33 bow:49 bow:65 bow:97 bow:113 bow:129 bow:257 bow:513 bow:1025 bow:2049 bow:4097 bow:8193 bow:16385 bow:16417 bow:16433 bow:18545 bow:8225 bow:4129 bow:2081 bow:37 bow:41 bow:545 bow:1057 bow:24689"
SEED=9563439 python3 "$D"/bench.py bowV @"$B"/vale 1 1.91 $arms
SEED=9747189 python3 "$D"/bench.py bowM @"$B"/mesa 1 1.91 $arms
python3 "$D"/bow_results.py bowV bowM
