set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/glissade_audit.py
python3 "$D"/glissade.py
g++-16 -march=native -O3 -std=c++23 "$B"/glissadeAudit.cpp -o "$B"/glissadeAudit
"$B"/glissadeAudit
bash "$D"/compile.sh glissade
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min gallinule_min'
SEED=3971527 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py glideCheck @"$B"/broad 1 1.64 $base glissade:0 glissade:1 glissade:3 glissade:5 glissade:9 glissade:17 glissade:33 glissade:65 glissade:69 glissade:129 glissade:257 glissade:513 glissade:1025 glissade:2049
python3 "$D"/glissade_results.py glideCheck
