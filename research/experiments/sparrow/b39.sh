set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/wake.py && bash "$D"/compile.sh wake; } || exit 1; { python3 "$D"/fulmar.py fulmar razorbill coot && bash "$D"/compile.sh fulmar fulmar_min razorbill razorbill_min coot coot_min; } || exit 1
{ python3 "$D"/check.py fulmar && python3 "$D"/check.py razorbill && python3 "$D"/check.py coot && python3 "$D"/lexcmp.py fulmar razorbill coot; } || exit 1
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min turnstone_min godwit_min teal_min gannet_min eider_min stilt_min pochard_min fulmar_min razorbill_min coot_min sanderling_min puffin_min sparrow_min jackdaw_min rook_min martin_min swift_min finch_min lark_min talon_min crossbill_min nightjar_min raven_min hawk_min kestrel_min merlin_min osprey_min shrike_min peregrine_min goshawk_min oriole_min siskin_min linnet_min'
SEED=7442107 PANEL=1,4,7,9,10,13,16,17,20,21,23,24,25 python3 "$D"/bench.py wakeTest @"$B"/broad 2 .68 $base wake:4096 wake:4113 wake:4130 wake:4152 wake:4160 wake:4240 wake:4384 wake:4624 wake:5136
python3 "$D"/wake_results.py wakeTest
arms="$base wake:0 wake:16 wake:32 wake:48 wake:1 wake:17 wake:33 wake:49 wake:2 wake:18 wake:34 wake:50 wake:4 wake:20 wake:36 wake:52 wake:8 wake:24 wake:40 wake:56 wake:64 wake:80 wake:96 wake:112 wake:128 wake:144 wake:160 wake:176 wake:256 wake:272 wake:288 wake:304 wake:512 wake:528 wake:544 wake:560 wake:1024 wake:1040 wake:1056 wake:1072 wake:2048 wake:2064 wake:2080 wake:2096 wake:8192"
SEED=7671917 python3 "$D"/bench.py wakeF @"$B"/fjord 1 1.84 $arms
