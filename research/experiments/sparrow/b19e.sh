set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh freeport
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r osprey_min shrike_min goshawk_min peregrine_min oriole_min siskin_min linnet_min harrier_min falcon_min ruff_min dunlin_min'
SEED=680914 PANEL=1,3,5,7,9,11,13,15,17,19,21,23,25 python3 "$D"/bench.py portCheck @"$B"/mixed 3 .67 $base freeport:32768 freeport:32836 freeport:33796 freeport:557124 freeport:98368 zipper:32768 zipper:32784 zipper:32808
python3 "$D"/balancecheck.py test
arms='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min lark_min talon_min raven_min hawk_min kestrel_min merlin_min osprey_min shrike_min balance:32768 balance:1 balance:2 balance:4 balance:8 balance:16 balance:32 balance:64 balance:128 balance:256 balance:512 balance:1024 balance:2048 balance:4096 balance:8192 balance:202 balance:4368 balance:2312 balance:1033 harrier_min falcon_min ruff_min dunlin_min'
SEED=409322 python3 "$D"/bench.py pairedB @"$B"/broad 0 1.27 $arms
SEED=409322 python3 "$D"/bench.py pairedX @"$B"/mixed 1 1.27 $arms
arms='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r rook_min lark_min talon_min raven_min hawk_min kestrel_min merlin_min osprey_min shrike_min tunnel:32768 tunnel:1 tunnel:2 tunnel:4 tunnel:8 tunnel:16 tunnel:32 tunnel:32832 tunnel:128 tunnel:256 tunnel:257 tunnel:260 tunnel:320 tunnel:321 tunnel:324 tunnel:384 tunnel:33152 tunnel:448 harrier_min falcon_min ruff_min dunlin_min'
SEED=913245 PANEL=6,7,8,9,10,11,12,13,14,15,16,17,18,21,23,24,25 python3 "$D"/bench.py tunnelB @"$B"/broad 2 1.31 $arms
SEED=913245 python3 "$D"/bench.py tunnelX @"$B"/mixed 2 1.31 $arms
arms='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r merlin_min osprey_min shrike_min auction:0 auction:1 auction:2 auction:4 auction:8 auction:16 auction:32 auction:128 auction:256 auction:512 auction:1024 auction:2048 auction:4096 auction:8192 auction:16384 auction:32768 auction:65536 auction:131072 auction:262144 auction:524288 auction:1048576 auction:3145728 auction:5242880 auction:7340032 auction:5242944 auction:32776 auction:98816 harrier_min falcon_min ruff_min dunlin_min'
SEED=944832 python3 "$D"/bench.py auctionB @"$B"/broad 1 1.5 $arms
SEED=944832 python3 "$D"/bench.py auctionX @"$B"/mixed 0 1.5 $arms
arms='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min merlin_min osprey_min shrike_min sieve:0 joint:0 joint:1 joint:2 joint:4 joint:8 joint:16 joint:32 joint:64 joint:128 joint:256 joint:512 joint:1024 joint:2048 joint:4096 joint:8192 joint:66 joint:68 joint:130 joint:132 joint:1026 joint:1154 joint:1156 joint:2052 joint:2116 joint:8708 harrier_min falcon_min ruff_min dunlin_min'
SEED=434754 python3 "$D"/bench.py jointB @"$B"/broad 2 1.6 $arms
SEED=434754 python3 "$D"/bench.py jointX @"$B"/mixed 2 1.6 $arms
arms="$base graft:0 graft:1 graft:2 graft:4 graft:8 graft:16 graft:32 graft:64 graft:128 graft:256 graft:512 graft:1024 graft:2048 graft:4096 graft:8192 graft:16384 graft:32768 graft:131072 graft:262144 graft:32770 graft:4098 graft:4128 graft:5120 graft:36864 graft:35840 graft:262146"
SEED=897250 python3 "$D"/bench.py graftB @"$B"/broad 1 1.39 $arms
SEED=897250 python3 "$D"/bench.py graftX @"$B"/mixed 0 1.39 $arms
arms="$base aim:7 aimH:7 freeport:0 freeport:1 freeport:2 freeport:4 freeport:8 freeport:16 freeport:32 freeport:64 freeport:128 freeport:256 freeport:512 freeport:1024 freeport:2048 freeport:4096 freeport:8192 freeport:16384 freeport:65536 freeport:131072 freeport:262144 freeport:524288 freeport:1048576 freeport:66 freeport:68 freeport:73 freeport:516 freeport:1028 freeport:1538 freeport:1540 freeport:4100 freeport:16386 freeport:65540 freeport:65544 freeport:262150 freeport:524292 freeport:524304 freeport:1052674"
SEED=105743 python3 "$D"/bench.py freeportB @"$B"/broad 1 1.62 $arms
SEED=105743 python3 "$D"/bench.py freeportX @"$B"/mixed 0 1.62 $arms
