set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/ruff.py ruff && python3 "$D"/condor.py crane:11 && bash "$D"/compile.sh fringe harbor jetty ruff ruff_min crane crane_min prismProbe && g++-16 -O3 -std=c++23 "$D"/prism_test.cpp -o "$B"/prism_test; } || exit 1
{ python3 "$D"/check.py ruff && python3 "$D"/check.py crane && python3 "$D"/lexcmp.py ruff crane; } || exit 1
base='falcon_min falcon_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 ruff_min crane_min'
"$B"/prism_test > "$B"/prism_correct.log
python3 "$D"/prism_audit.py collect > "$B"/prism_audit.res
checks="$base fringe:33587200 fringe:33587201 fringe:33589253 fringe:33591296 fringe:37781521 fringe:41975825 fringe:33595409 fringe:33603585"
SEED=441820 PANEL=1,3,5,7,9,11,13,15,17,19,21,23,25 python3 "$D"/bench.py fringeCheck @"$B"/heath 0 .84 $checks
arms="$base harbor:0 harbor:1 harbor:2 harbor:4 harbor:8 harbor:16 harbor:32 harbor:64 harbor:128 harbor:256 harbor:512 harbor:1024 harbor:2048 harbor:4096 harbor:8192 harbor:16384 harbor:32768 harbor:65536 harbor:131072 harbor:262144 harbor:524288 harbor:1048576 harbor:2097152 harbor:4194304 harbor:8388608 harbor:16777216 harbor:33554432 harbor:67108864 harbor:134217728 harbor:268435456 harbor:536870912 harbor:257 harbor:513 harbor:2049 harbor:4097 harbor:16385 harbor:16386 harbor:1048577 harbor:1052672 harbor:1064960 harbor:268435457 harbor:268435458 harbor:268439552 harbor:268451840 harbor:269484032 harbor:536870913 harbor:536875008 harbor:537919488 harbor:67108865 harbor:67125248"
SEED=5147551 python3 "$D"/bench.py harborB @"$B"/broad 2 1.69 $arms
SEED=5147683 python3 "$D"/bench.py harborX @"$B"/mixed 2 1.69 $arms
