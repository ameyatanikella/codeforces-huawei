set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh gate guide merlin merlin_min lane fiscal osprey osprey_min
python3 "$D"/check.py merlin && python3 "$D"/check.py osprey
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min lark_min talon_min raven_min hawk_min kestrel_min merlin_min osprey_min gate:0 gate:1 gate:2 gate:3 gate:4 gate:8 gate:64 gate:128 gate:256 gate:512 gate:520 gate:1024 gate:2048 gate:4096 gate:8192 gate:16384 gate:32768 gate:65536 gate:65537 gate:65538 gate:65539 gate:65540 gate:65544 gate:65546 gate:73728 gate:73730 gate:196608 gate:196610 gate:327680 gate:327682 gate:589824 gate:1114112'
SEED=884211 python3 "$D"/bench.py gateB @"$B"/broad 1 1.25 $arms
SEED=884211 python3 "$D"/bench.py gateX @"$B"/mixed 0 1.25 $arms
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min lark_min talon_min raven_min hawk_min kestrel_min merlin_min osprey_min guide:0 guide:1 guide:2 guide:4 guide:8 guide:16 guide:32 guide:64 guide:128 guide:256 guide:512 guide:1024 guide:2048 guide:4096 guide:8192 guide:16384 guide:32768 guide:258 guide:172 guide:404 guide:1056 guide:32800 guide:33824'
SEED=709481 python3 "$D"/bench.py guidingB @"$B"/broad 2 1.27 $arms
SEED=709481 python3 "$D"/bench.py guidingX @"$B"/mixed 2 1.27 $arms
base='spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r lark_min merlin_min osprey_min'
arms="$base lane:0 lane:1 lane:2 lane:4 lane:8 lane:16 lane:32 lane:64 lane:192 lane:256 lane:258 lane:257 lane:770 lane:1282 lane:320 lane:448 lane:2048 lane:4096 lane:8192 lane:32768 lane:32832"
SEED=215651 PANEL=6,7,8,9,10,11,12,13,14,15,16,17,18,19,21,23,24,25 python3 "$D"/bench.py laneB @"$B"/broad 1 1.35 $arms
SEED=215651 python3 "$D"/bench.py laneX @"$B"/mixed 3 1.35 $arms
arms="$base fiscal:0 fiscal:1 fiscal:2 fiscal:4 fiscal:8 fiscal:16 fiscal:32 fiscal:64 fiscal:128 fiscal:256 fiscal:2048 fiscal:2560 fiscal:3072 fiscal:4096 fiscal:4608 fiscal:5120 fiscal:8192 fiscal:16384 fiscal:32768 fiscal:65536 fiscal:131072 fiscal:262400 fiscal:524544 fiscal:1048576 fiscal:2097152 fiscal:2097216"
SEED=356596 python3 "$D"/bench.py fiscalB @"$B"/broad 0 1.33 $arms
SEED=356596 python3 "$D"/bench.py fiscalX @"$B"/mixed 0 1.33 $arms
