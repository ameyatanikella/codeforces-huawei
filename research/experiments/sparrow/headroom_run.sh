set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
PANEL=1,2,3,4,5,6,8,10,12,14,16,17,18,19,20,21,23,25 SEED=3140198 BASE=dunlin_min python3 "$D"/bench.py roomTwice @"$B"/gully 0 6.78 dunlin_min dunlin_min:r kagu_min kagu_min:r v36d v38_original v38_original:r
