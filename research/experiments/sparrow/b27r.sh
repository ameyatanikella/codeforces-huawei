set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/vireo.py vireo auk && bash "$D"/compile.sh vireo vireo_min auk auk_min quill glenProbe && g++-16 -std=c++23 -O3 -march=native "$B"/quill_fit.cpp -o "$B"/quill_fit; } || exit 1
{ python3 "$D"/check.py vireo && python3 "$D"/check.py auk && python3 "$D"/lexcmp.py vireo auk; } || exit 1
base='ruff_min ruff_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min'
python3 "$D"/canyon.py
cross="$base ibis_min:r vireo_min:r falcon_min:r auk_min:r"
SEED=91523043 python3 "$D"/bench.py studyCanyon @"$B"/canyon 0 2.22 $cross
SEED=51873691 python3 "$D"/bench.py studyLagoon @"$B"/lagoon 0 2.22 $cross
REF=studyAlpine GROUP="$B"/alpine ARM=falcon_min PANEL=1,3,5,7,9,11,13,15,17,19,21,23,25 python3 "$D"/probe.py glenTest glenProbe .11 16777216 16777280 18874368 18874372 16842752
REF=studyAlpine GROUP="$B"/alpine ARM=falcon_min python3 "$D"/probe.py glenAlpine glenProbe .22 4194304 2097152 0 1 2 4 16 32 64 128 256 8320 32832 65600 2097153 2097156 10485760 2101248 2113536 2129920 2162688 2228224 2621440 3145728
REF=studyIndigo GROUP="$B"/indigo ARM=falcon_min python3 "$D"/probe.py glenIndigo glenProbe .22 4194304 2097152 0 1 2 4 16 32 64 128 256 8320 32832 65600 2097153 2097156 10485760 2101248 2113536 2129920 2162688 2228224 2621440 3145728
arms="$base quill"
SEED=42837891 python3 "$D"/bench.py quillC @"$B"/canyon 2 1.92 $arms
SEED=48376040 python3 "$D"/bench.py quillL @"$B"/lagoon 2 1.92 $arms
python3 "$D"/quill_fit.py collect
arms="$base basin:0 basin:1 basin:2 basin:4 basin:8 basin:16 basin:32 basin:64 basin:128 basin:256 basin:512 basin:1024 basin:2048 basin:4096 basin:8192 basin:16384 basin:32768 basin:65536 basin:131072 basin:262144 basin:524288 basin:1048576 basin:2097152 basin:4194304 basin:8388608 basin:16777216 basin:33554432 basin:67108864 basin:257 basin:258 basin:260 basin:264 basin:384 basin:4352 basin:8448 basin:16640 basin:33024 basin:65540 basin:393216 basin:786432 basin:2097408 basin:2359296 basin:4194560 basin:8388864 basin:16777472 basin:33554688 basin:67109120 basin:33587200 basin:8388612 basin:33558528"
SEED=5439275 python3 "$D"/bench.py basinB @"$B"/broad 1 1.64 $arms
SEED=5446666 python3 "$D"/bench.py basinX @"$B"/mixed 2 1.64 $arms
arms="$base fringe:0 fringe:1 fringe:2 fringe:4 fringe:8 fringe:16 fringe:32 fringe:64 fringe:128 fringe:256 fringe:512 fringe:1024 fringe:2048 fringe:4096 fringe:8192 fringe:16384 fringe:65536 fringe:131072 fringe:262144 fringe:524288 fringe:1048576 fringe:2097152 fringe:4194304 fringe:8388608 fringe:16777216 fringe:5 fringe:9 fringe:17 fringe:65 fringe:81 fringe:257 fringe:513 fringe:1025 fringe:2049 fringe:4097 fringe:8256 fringe:8193 fringe:16448 fringe:16385 fringe:16393 fringe:4194305 fringe:4194321 fringe:8388625 fringe:12582913 fringe:16777217"
SEED=5406102 python3 "$D"/bench.py fringeB @"$B"/broad 0 1.64 $arms
SEED=5413493 python3 "$D"/bench.py fringeX @"$B"/mixed 1 1.64 $arms
arms="$base jetty:0 jetty:1 jetty:2 jetty:4 jetty:8 jetty:16 jetty:32 jetty:64 jetty:128 jetty:256 jetty:512 jetty:1024 jetty:2048 jetty:4096 jetty:8192 jetty:16384 jetty:32768 jetty:65536 jetty:131072 jetty:262144 jetty:524288 jetty:1048576 jetty:2097152 jetty:4194304 jetty:8388608 jetty:16777216 jetty:33554432 jetty:67108864 jetty:6 jetty:12 jetty:18 jetty:20 jetty:24 jetty:66 jetty:130 jetty:258 jetty:514 jetty:4098 jetty:8194 jetty:16386 jetty:32770 jetty:131074 jetty:262146 jetty:524290 jetty:1048578 jetty:8388610 jetty:16777218 jetty:100663296 jetty:8389632"
SEED=5147844 python3 "$D"/bench.py jettyB @"$B"/broad 2 1.72 $arms
SEED=5148127 python3 "$D"/bench.py jettyX @"$B"/mixed 2 1.72 $arms
