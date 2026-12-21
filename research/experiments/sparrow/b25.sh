set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ bash "$D"/compile.sh flint amber spool; } || exit 1
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min crane_min harrier_min eagle_min linnet_min falcon_min ruff_min dunlin_min'
checks="$base spool:67108864 spool:67108869 spool:67108932 spool:67108996 spool:67108884 spool:100663300"
PANEL=1,3,5,7,9,11,13,15,17,19,21,23,25 SEED=582247 python3 "$D"/bench.py spoolCheck @"$B"/heath 1 .75 $checks
arms="$base flint:0 flint:1 flint:2 flint:4 flint:8 flint:16 flint:32 flint:64 flint:128 flint:256 flint:512 flint:1024 flint:2048 flint:4096 flint:8192 flint:16384 flint:32768 flint:65536 flint:131072 flint:262144 flint:524288 flint:1048576 flint:2097152 flint:4194304 flint:8388608 flint:16777216 flint:9 flint:20 flint:72 flint:1032 flint:16392 flint:32776 flint:131080 flint:262152 flint:1048584 flint:1048600 flint:1056800 flint:1049600 flint:1049608 flint:4194312 flint:8388616 flint:16777224"
SEED=3182011 python3 "$D"/bench.py flintB @"$B"/broad 2 1.56 $arms
SEED=3182116 python3 "$D"/bench.py flintX @"$B"/mixed 0 1.56 $arms
arms="$base amber:0 amber:1 amber:2 amber:4 amber:8 amber:16 amber:32 amber:64 amber:128 amber:256 amber:512 amber:1024 amber:2048 amber:4096 amber:8192 amber:16384 amber:65536 amber:131072 amber:262144 amber:524288 amber:1048576 amber:2097152 amber:4194304 amber:8388608 amber:9 amber:257 amber:260 amber:264 amber:520 amber:1032 amber:4104 amber:8196 amber:8200 amber:65540 amber:65544 amber:65568 amber:65792 amber:66560 amber:73728 amber:73736 amber:131080 amber:139264 amber:1114112 amber:4259840"
SEED=3198364 python3 "$D"/bench.py amberB @"$B"/broad 0 1.56 $arms
SEED=3198469 python3 "$D"/bench.py amberX @"$B"/mixed 1 1.56 $arms
arms="$base spool:0 spool:1 spool:2 spool:4 spool:8 spool:16 spool:32 spool:64 spool:128 spool:256 spool:512 spool:1024 spool:2048 spool:4096 spool:8192 spool:16384 spool:32768 spool:65536 spool:131072 spool:262144 spool:524288 spool:1048576 spool:2097152 spool:4194304 spool:8388608 spool:16777216 spool:33554432 spool:5 spool:6 spool:9 spool:10 spool:18 spool:20 spool:66 spool:68 spool:80 spool:130 spool:132 spool:144 spool:514 spool:1026 spool:1040 spool:8194 spool:16386 spool:180224 spool:8388610 spool:16777218 spool:33554434"
SEED=3214717 python3 "$D"/bench.py spoolB @"$B"/broad 1 1.56 $arms
SEED=3214822 python3 "$D"/bench.py spoolX @"$B"/mixed 2 1.56 $arms
