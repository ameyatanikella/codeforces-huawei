set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ bash "$D"/compile.sh tower prism dispatch; } || exit 1
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min ruff_min dunlin_min'
arms="$base dispatch:536870912 dispatch:536870914 dispatch:536870916 dispatch:536870952 dispatch:537919488 dispatch:603979780 dispatch:537133058 dispatch:805306369"
SEED=9136178 PANEL=1,3,5,7,9,11,13,15,17,19,21,23,25 python3 "$D"/bench.py dispatchCheck @"$B"/mixed 3 0.84 $arms
arms="$base prism:33587200 prism:33587205 prism:33587281 prism:33603585 prism:1107329024 prism:167804936 prism:302022661"
SEED=9136291 PANEL=1,3,5,7,9,11,13,15,17,19,21,23,25 python3 "$D"/bench.py prismCheck @"$B"/heath 2 0.81 $arms
arms="$base tower:0 tower:1 tower:2 tower:4 tower:8 tower:16 tower:32 tower:64 tower:128 tower:256 tower:512 tower:1024 tower:2048 tower:4096 tower:8192 tower:16384 tower:32768 tower:65536 tower:131072 tower:262144 tower:524288 tower:1048576 tower:2097152 tower:4194304 tower:8388608 tower:16777216 tower:33554432 tower:67108864 tower:134217728 tower:268435456 tower:5 tower:17 tower:18 tower:20 tower:34 tower:36 tower:66 tower:68 tower:72 tower:260 tower:320 tower:580 tower:1088 tower:2128 tower:4160 tower:16388 tower:32772 tower:65540 tower:1048580 tower:1048640 tower:2097156 tower:2097220 tower:268435460 tower:268435520"
SEED=9136517 python3 "$D"/bench.py towerB @"$B"/broad 1 1.66 $arms
SEED=9136630 python3 "$D"/bench.py towerX @"$B"/mixed 1 1.66 $arms
arms="$base dispatch:0 dispatch:1 dispatch:2 dispatch:4 dispatch:8 dispatch:16 dispatch:32 dispatch:64 dispatch:128 dispatch:256 dispatch:512 dispatch:1024 dispatch:2048 dispatch:4096 dispatch:8192 dispatch:16384 dispatch:32768 dispatch:65536 dispatch:131072 dispatch:262144 dispatch:524288 dispatch:1048576 dispatch:2097152 dispatch:4194304 dispatch:8388608 dispatch:16777216 dispatch:33554432 dispatch:67108864 dispatch:134217728 dispatch:268435456 dispatch:17 dispatch:20 dispatch:34 dispatch:68 dispatch:72 dispatch:129 dispatch:130 dispatch:132 dispatch:136 dispatch:2050 dispatch:2114 dispatch:4098 dispatch:4100 dispatch:4164 dispatch:8194 dispatch:32784 dispatch:32832 dispatch:32898 dispatch:1048640 dispatch:4194306 dispatch:67108866 dispatch:268435522"
SEED=9136856 python3 "$D"/bench.py dispatchB @"$B"/broad 1 1.71 $arms
SEED=9136969 python3 "$D"/bench.py dispatchX @"$B"/mixed 1 1.71 $arms
arms="$base prism:0 prism:1 prism:5 prism:17 prism:65 prism:512 prism:1025 prism:4097 prism:16385 prism:4194304 prism:16777216 prism:67108881 prism:134217728 prism:268435456 prism:1073741824 prism:1073741841 prism:1140850689"
SEED=9137195 python3 "$D"/bench.py prismB @"$B"/broad 2 1.68 $arms
SEED=9137308 python3 "$D"/bench.py prismX @"$B"/mixed 2 1.68 $arms
