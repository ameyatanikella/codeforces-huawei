set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
g++-16 -std=c++23 -march=native -O3 "$D"/fit.cpp -o "$B"/fit
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min lark_min talon_min teacher'
SEED=672611 python3 "$D"/bench.py trainB @"$B"/broad 01 1.40 $arms
SEED=672611 python3 "$D"/bench.py trainX @"$B"/mixed 23 1.40 $arms
"$B"/fit "$B"/trainB/*.samples -- "$B"/trainX/*.samples > "$D"/fitB.dat
"$B"/fit "$B"/trainX/*.samples -- "$B"/trainB/*.samples > "$D"/fitX.dat
