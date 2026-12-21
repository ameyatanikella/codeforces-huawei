set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/stoop.py ibis kite && bash "$D"/compile.sh spectrum ibis ibis_min kite kite_min basin basinProbe fringeProbe && g++-16 -O3 -std=c++23 "$D"/fringe_test.cpp -o "$B"/fringe_test; } || exit 1
{ python3 "$D"/check.py ibis && python3 "$D"/check.py kite && python3 "$D"/lexcmp.py ibis kite; } || exit 1
base='falcon_min falcon_min:r spinnaker spinnaker:r v36d v38_original v38_original:r kestrel_min osprey_min peregrine_min linnet_min eagle_min rhythm:1 rhythm:2 rhythmH:1 rhythmH:2 harrier_min ibis_min kite_min'
"$B"/fringe_test > "$B"/fringe_correct.log
python3 "$D"/fringe_audit.py collect > "$B"/fringe_audit.res
python3 "$D"/basin_prediction.py collect > "$B"/basin_pred.res
hold="$base aim:7 aimH:63 aimH:511 incline:11 incline:8 incline:5 incline:512 incline:32768 incline:2048"
SEED=8923531 python3 "$D"/bench.py inclineA @"$B"/alpine 3 2.25 $hold
SEED=8923643 python3 "$D"/bench.py inclineH @"$B"/heath 2 2.25 $hold
arms="$base spectrum:0 spectrum:1 spectrum:2 spectrum:3 spectrum:4 spectrum:5 spectrum:6 spectrum:7 spectrum:8 spectrum:9 spectrum:10 spectrum:11 spectrum:12 spectrum:13 spectrum:14 spectrum:15 spectrum:16 spectrum:17 spectrum:18 spectrum:19 spectrum:20 spectrum:21 spectrum:22 spectrum:23 spectrum:24 spectrum:25 spectrum:26 spectrum:27 spectrum:28 spectrum:29 spectrum:30 spectrum:31"
SEED=1302457 python3 "$D"/bench.py spectrumB @"$B"/broad 1 1.74 $arms
SEED=1302594 python3 "$D"/bench.py spectrumX @"$B"/mixed 1 1.74 $arms
SEED=1302731 python3 "$D"/bench.py spectrumI @"$B"/indigo 2 1.74 $arms
SEED=1302868 python3 "$D"/bench.py spectrumA @"$B"/alpine 2 1.74 $arms
