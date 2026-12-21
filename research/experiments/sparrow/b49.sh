set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/expense.py && bash "$D"/compile.sh expense; } || exit 1; { python3 "$D"/egret.py egret drongo kiwi && bash "$D"/compile.sh egret egret_min drongo drongo_min kiwi kiwi_min; } || exit 1
{ python3 "$D"/check.py egret && python3 "$D"/check.py drongo && python3 "$D"/check.py kiwi && python3 "$D"/lexcmp.py egret drongo kiwi; } || exit 1
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min skua_min grebe_min avocet_min murre_min redpoll_min loon_min scoter_min ruff_min wigeon_min guillemot_min curlew_min lapwing_min jacana_min chough_min turnstone_min godwit_min teal_min gannet_min eider_min stilt_min pochard_min fulmar_min razorbill_min coot_min sanderling_min puffin_min sparrow_min jackdaw_min rook_min martin_min swift_min finch_min lark_min talon_min crossbill_min nightjar_min raven_min hawk_min kestrel_min merlin_min osprey_min shrike_min peregrine_min goshawk_min oriole_min siskin_min linnet_min egret_min drongo_min kiwi_min'
SEED=9382425 PANEL=1,3,5,6,9,12,14,17,18,22,23,25 python3 "$D"/bench.py expenseTest @"$B"/canyon 1 .59 $base expense:65536 expense:65537 expense:65538 expense:65540 expense:65544 expense:65552 expense:65568 expense:65600 expense:66560 expense:73728 expense:82944 expense:81920 expense:77888 expense:98304
python3 "$D"/expense_results.py expenseTest
arms="$base wake:0 wake:16 wake:32 wake:48 wake:1 wake:17 wake:33 wake:49 wake:2 wake:18 wake:34 wake:50 wake:4 wake:20 wake:36 wake:52 wake:8 wake:24 wake:40 wake:56 wake:64 wake:80 wake:96 wake:112 wake:128 wake:144 wake:160 wake:176 wake:256 wake:272 wake:288 wake:304 wake:512 wake:528 wake:544 wake:560 wake:1024 wake:1040 wake:1056 wake:1072 wake:2048 wake:2064 wake:2080 wake:2096 wake:8192 expense:0 expense:1 expense:2 expense:4 expense:8 expense:16 expense:32 expense:64 expense:128 expense:256 expense:512 expense:1024 expense:2048 expense:4096 expense:8192 expense:9216 expense:12352 expense:17408 expense:16384 expense:32768 expense:41984 expense:132096 expense:263168"
SEED=7849987 python3 "$D"/bench.py wakeD @"$B"/dune 1 1.84 $arms
python3 "$D"/wake_results.py wakeF wakeD
python3 "$D"/expense_results.py wakeD
