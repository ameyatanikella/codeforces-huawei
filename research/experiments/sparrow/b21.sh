set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ bash "$D"/compile.sh cairn shoal fence; } || exit 1
{ true; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r osprey_min shrike_min goshawk_min peregrine_min harrier_min falcon_min ruff_min dunlin_min'
arms="$base cairn:0 cairn:1 cairn:2 cairn:4 cairn:8 cairn:16 cairn:32 cairn:64 cairn:128 cairn:256 cairn:512 cairn:1024 cairn:2048 cairn:4096 cairn:8192 cairn:16384 cairn:32768 cairn:65536 cairn:132 cairn:130 cairn:160 cairn:2064 cairn:8208 cairn:8224 cairn:8320 cairn:16416 cairn:16512 cairn:73728"
SEED=244098 python3 "$D"/bench.py cairnB @"$B"/broad 0 1.61 $arms
SEED=244098 python3 "$D"/bench.py cairnX @"$B"/mixed 1 1.61 $arms
arms="$base triangle:32768 triangle:0 triangle:1 triangle:2 triangle:4 triangle:8 triangle:16 triangle:32 triangle:64 triangle:128 triangle:256 triangle:512 triangle:1024 triangle:2048 triangle:4096 triangle:8192 triangle:65536 triangle:131072 triangle:196608 triangle:212992 triangle:278528 triangle:262144 triangle:524288 triangle:589824 triangle:426242 triangle:196610 triangle:196612 triangle:196640 triangle:721408 triangle:196864"
SEED=226732 python3 "$D"/bench.py triangleB @"$B"/broad 2 1.61 $arms
SEED=226732 python3 "$D"/bench.py triangleX @"$B"/mixed 3 1.61 $arms
arms="$base strand:1 strand:0 strand:2 strand:4 strand:6 strand:10 strand:14 strand:18 strand:22 strand:32 strand:64 strand:130 strand:258 strand:514 strand:518 strand:1030 strand:1158 strand:2050 strand:2054"
SEED=339271 python3 "$D"/bench.py strandB @"$B"/broad 0 1.61 $arms
SEED=339271 python3 "$D"/bench.py strandX @"$B"/mixed 1 1.61 $arms
arms="$base hop:1048576 hop:32768 hop:0 hop:1 hop:2 hop:4 hop:8 hop:16 hop:32 hop:64 hop:192 hop:208 hop:72 hop:24 hop:88 hop:17 hop:18 hop:20 hop:34 hop:36 hop:1024 hop:2048 hop:516"
SEED=731850 python3 "$D"/bench.py hopB @"$B"/broad 1 1.57 $arms
SEED=731850 python3 "$D"/bench.py hopX @"$B"/mixed 2 1.57 $arms
arms="$base shoal:0 shoal:1 shoal:2 shoal:4 shoal:8 shoal:16 shoal:32 shoal:64 shoal:128 shoal:256 shoal:512 shoal:1024 shoal:2048 shoal:4096 shoal:8192 shoal:16384 shoal:16386 shoal:1026 shoal:1040 shoal:4112 shoal:5120 shoal:6144 shoal:8208 shoal:16400"
SEED=673315 python3 "$D"/bench.py shoalB @"$B"/broad 0 1.5 $arms
SEED=673315 python3 "$D"/bench.py shoalX @"$B"/mixed 3 1.5 $arms
arms="$base linnet_min fence:1048576 fence:0 fence:1 fence:2 fence:4 fence:8 fence:16 fence:32 fence:64 fence:128 fence:256 fence:512 fence:1024 fence:2048 fence:4096 fence:8192 fence:16384 fence:32768 fence:65536 fence:131072 fence:262144 fence:524288"
SEED=825658 python3 "$D"/bench.py fenceB @"$B"/broad 2 1.64 $arms
SEED=825658 python3 "$D"/bench.py fenceX @"$B"/mixed 1 1.64 $arms
