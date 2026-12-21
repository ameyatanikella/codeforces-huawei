set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/skylift.py audit pilot
g++-16 -std=c++23 -O3 -march=native "$B"/skylift_audit.cpp -o "$B"/skylift_audit
bash "$D"/compile.sh skylift
"$B"/skylift_audit
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min gallinule_min'
SEED=5574093 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py liftCheck @"$B"/broad 2 1.64 $base skylift:0 skylift:1 skylift:4 skylift:6 skylift:8 skylift:32 skylift:64 skylift:128 skylift:256 skylift:512 skylift:513 skylift:518 skylift:576 skylift:640 skylift:1024 skylift:1152
python3 "$D"/skylift_results.py liftCheck
