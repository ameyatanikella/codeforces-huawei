set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
arms='spinnaker spinnaker:r v36d v38_original v38_original:r peregrine_min osprey_min goshawk_min ladder'
SEED=342851 python3 "$D"/bench.py ladderB @"$B"/broad 12 1.62 $arms
SEED=342851 python3 "$D"/bench.py ladderX @"$B"/mixed 01 1.62 $arms
"$B"/stairs "$B"/ladderB/*.samples -- "$B"/ladderX/*.samples >"$D"/stairsB.dat
"$B"/stairs "$B"/ladderX/*.samples -- "$B"/ladderB/*.samples >"$D"/stairsX.dat
