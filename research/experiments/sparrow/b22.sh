set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ bash "$D"/compile.sh plover sextant crux; } || exit 1
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r osprey_min shrike_min goshawk_min peregrine_min oriole_min siskin_min linnet_min aim:7 aimH:7 harrier_min ibis_min kite_min crane_min falcon_min ruff_min dunlin_min'
arms="$base plover:0 plover:1 plover:2 plover:3 plover:4 plover:5 plover:6 plover:7 plover:8 plover:16 plover:32 plover:64 plover:128 plover:256 plover:512 plover:1024 plover:2048 plover:4096 plover:8192 plover:16384 plover:32768 plover:65536 plover:131072 plover:262144 plover:15 plover:23 plover:39 plover:71 plover:135 plover:263 plover:4103 plover:8199 plover:32775 plover:65543 plover:131079 plover:262151 plover:79 plover:143 plover:103 plover:12295"
SEED=239950 python3 "$D"/bench.py ploverB @"$B"/broad 2 1.59 $arms
SEED=239950 python3 "$D"/bench.py ploverX @"$B"/mixed 2 1.59 $arms
arms="$base sextant:0 sextant:1 sextant:2 sextant:4 sextant:8 sextant:16 sextant:32 sextant:64 sextant:128 sextant:384 sextant:512 sextant:1024 sextant:2048 sextant:4096 sextant:8192 sextant:16384 sextant:32768 sextant:65536 sextant:196608 sextant:262144 sextant:524288 sextant:1048576 sextant:640 sextant:896 sextant:576 sextant:8256 sextant:8704 sextant:24576 sextant:8320 sextant:73856 sextant:75776 sextant:1056768 sextant:1835008"
SEED=794011 python3 "$D"/bench.py sextantB @"$B"/broad 1 1.72 $arms
SEED=794011 python3 "$D"/bench.py sextantX @"$B"/mixed 3 1.72 $arms
arms="$base crux:0 crux:1 crux:2 crux:4 crux:8 crux:16 crux:32 crux:64 crux:128 crux:256 crux:512 crux:1024 crux:2048 crux:4096 crux:8192 crux:16384 crux:32768 crux:65536 crux:131072 crux:262144 crux:524288 crux:8388608 crux:8388612 crux:66 crux:513 crux:514 crux:516 crux:520 crux:528 crux:544 crux:576 crux:640 crux:768 crux:1536 crux:2560 crux:16896 crux:33280 crux:131584 crux:262656 crux:1049088 crux:2097664 crux:4194816 crux:8389120 crux:8389124 crux:8389384 crux:578"
SEED=514008 python3 "$D"/bench.py cruxB @"$B"/broad 2 1.57 $arms
SEED=514008 python3 "$D"/bench.py cruxX @"$B"/mixed 3 1.57 $arms
