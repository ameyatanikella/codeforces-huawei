set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ bash "$D"/compile.sh wicket flare flash bend archer eddy perch spark current; } || exit 1
{ true; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r osprey_min shrike_min goshawk_min peregrine_min harrier_min falcon_min ruff_min dunlin_min'
arms="$base eddy:0 eddy:1 eddy:2 eddy:4 eddy:8 eddy:16 eddy:32 eddy:64 eddy:128 eddy:256 eddy:512 eddy:2048 eddy:4096 eddy:8192 eddy:16384 eddy:32768 eddy:65536 eddy:131072 eddy:262144 eddy:524288 eddy:1048576 eddy:2097152 eddy:8196 eddy:8320 eddy:16388 eddy:16512 eddy:2621440 eddy:3145728 eddy:3670016"
SEED=982174 python3 "$D"/bench.py eddyB @"$B"/broad 1 1.55 $arms
SEED=982174 python3 "$D"/bench.py eddyX @"$B"/mixed 3 1.55 $arms
arms="$base perch:0 perch:1 perch:2 perch:4 perch:8 perch:16 perch:32 perch:64 perch:128 perch:256 perch:512 perch:1024 perch:2048 perch:4096 perch:8192 perch:16384 perch:32768 perch:65536 perch:131072 perch:262144 perch:2112 perch:6144 perch:16386 perch:16640 perch:16656 perch:65538 perch:66048 perch:69632"
SEED=697434 python3 "$D"/bench.py perchB @"$B"/broad 2 1.42 $arms
SEED=697434 python3 "$D"/bench.py perchX @"$B"/mixed 2 1.42 $arms
arms="$base spark:0 spark:1 spark:2 spark:4 spark:8 spark:16 spark:32 spark:64 spark:128 spark:256 spark:512 spark:1024 spark:2048 spark:4096 spark:8192 spark:16384 spark:32768 spark:65536 spark:131072 spark:262144 spark:524288 spark:1048576 spark:520 spark:576 spark:4608 spark:8704 spark:524544"
SEED=239866 python3 "$D"/bench.py sparkB @"$B"/broad 1 1.41 $arms
SEED=239866 python3 "$D"/bench.py sparkX @"$B"/mixed 1 1.41 $arms
arms="$base current:0 current:1 current:2 current:4 current:8 current:16 current:32 current:64 current:128 current:256 current:512 current:1024 current:2048 current:4096 current:8192 current:16384 current:32768 current:65536 current:131072 current:384 current:640 current:1280 current:2176 current:4224 current:8320 current:65664 current:65792 current:73728 current:73984"
SEED=828971 python3 "$D"/bench.py currentB @"$B"/broad 2 1.41 $arms
SEED=828971 python3 "$D"/bench.py currentX @"$B"/mixed 0 1.41 $arms
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min shrike_min sieve:0 harrier_min falcon_min ruff_min dunlin_min'
arms="$base wicket:0 wicket:1 wicket:2 wicket:4 wicket:8 wicket:16 wicket:32 wicket:64 wicket:128 wicket:256 wicket:512 wicket:1024 wicket:2048 wicket:4096 wicket:8192 wicket:16384 wicket:32768 wicket:65536 wicket:131072 wicket:513 wicket:4101 wicket:1025 wicket:3073 wicket:32832"
SEED=788361 PANEL=2,3,4,5,6,7,8,10,11,12,13,14,15,16,17,18,19,21,22,23,24,25 python3 "$D"/bench.py wicketB @"$B"/broad 0 1.43 $arms
SEED=788361 python3 "$D"/bench.py wicketX @"$B"/mixed 2 1.43 $arms
