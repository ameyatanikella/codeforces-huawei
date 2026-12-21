set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
true
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r osprey_min shrike_min goshawk_min peregrine_min oriole_min siskin_min linnet_min harrier_min falcon_min ruff_min dunlin_min'
SEED=170419 python3 "$D"/bench.py spanA @"$B"/indigo 0 2.40 $base spinnaker@14 spinnaker:r@14 v36d@14 v38_original@14 v38_original:r@14 osprey_min@14 peregrine_min@14 goshawk_min@14 harrier_min@14 falcon_min@14 ruff_min@14 dunlin_min@14 kagu_min@14
arms="$base estuary:32768 estuary:1 estuary:2 estuary:4 estuary:8 estuary:16 estuary:32 estuary:64 estuary:128 estuary:256 estuary:512 estuary:1024 estuary:2048 estuary:4096 estuary:8192 estuary:16384 estuary:65536 estuary:131072 estuary:262144 estuary:1026 estuary:2112 estuary:32770 estuary:32772 estuary:131080 estuary:131074 estuary:131073"
SEED=478402 python3 "$D"/bench.py estuaryB @"$B"/broad 1 1.65 $arms
SEED=478402 python3 "$D"/bench.py estuaryX @"$B"/mixed 2 1.65 $arms
arms='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r rook_min lark_min talon_min raven_min hawk_min kestrel_min merlin_min osprey_min shrike_min compass:0 compass:1 compass:2 compass:4 compass:8 compass:16 compass:32 compass:64 compass:128 compass:384 compass:512 compass:1024 compass:2048 compass:4096 compass:8192 compass:16384 compass:32768 compass:65536 compass:131072 compass:262144 compass:1312 compass:1296 compass:17312 compass:65540 compass:66560 harrier_min falcon_min ruff_min dunlin_min'
SEED=130384 python3 "$D"/bench.py compassB @"$B"/broad 0 1.32 $arms
SEED=130384 python3 "$D"/bench.py compassX @"$B"/mixed 1 1.32 $arms
arms="$base aim:7 aim:255 aimH:7 aimH:255 escrow:0 escrow:1 escrow:2 escrow:3 escrow:7 escrow:11 escrow:19 escrow:35 escrow:67 escrow:131 escrow:256 escrow:259 escrow:257 escrow:258 escrow:768 escrow:771 escrow:1280 escrow:1283 escrow:2304 escrow:2307 escrow:2819 escrow:4099"
SEED=941376 python3 "$D"/bench.py escrowT @"$B"/heath 01 1.51 $arms
arms="$base aim:7 aimH:7 zipper:65536 zipper:0 zipper:1 zipper:2 zipper:4 zipper:8 zipper:16 zipper:32 zipper:64 zipper:128 zipper:256 zipper:512 zipper:1024 zipper:2048 zipper:4096 zipper:8192 zipper:16384 zipper:131072 zipper:262144 zipper:524288 zipper:1048576 zipper:2097152 zipper:4259840 zipper:12648448 zipper:4194304 zipper:1056768 zipper:655360 zipper:147456 zipper:1049088"
SEED=575012 python3 "$D"/bench.py zipperB @"$B"/broad 1 1.8 $arms
SEED=575012 python3 "$D"/bench.py zipperX @"$B"/mixed 0 1.8 $arms
