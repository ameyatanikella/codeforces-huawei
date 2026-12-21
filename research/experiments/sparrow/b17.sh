set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh twin reply shrike shrike_min sieve gauze snare cirrus dart
python3 "$D"/check.py shrike
SEED=884211 python3 "$D"/restore.py gateB2 gateB 0 21
base='spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r merlin_min osprey_min shrike_min'
SEED=963185 python3 "$D"/bench.py firstCD @"$B"/broad 2 .59 $base cirrus:65537 cirrus:65793 cirrus:65552 dart:65536 dart:65544 dart:66056
arms="$base sieve:0 sieve:1 sieve:2 sieve:4 sieve:8 sieve:16 sieve:32 sieve:64 sieve:128 sieve:256 sieve:512 sieve:1024 sieve:2048 sieve:4096 sieve:8192 sieve:16384 sieve:32768 sieve:65536 sieve:131072 sieve:262144 sieve:524288 sieve:1048576 sieve:2097152 sieve:4194304 sieve:8388608 gauze:0 gauze:1 gauze:2 gauze:64 gauze:65536 snare:0 snare:2 snare:64"
SEED=877507 python3 "$D"/bench.py sieveB @"$B"/broad 0 1.4 $arms
SEED=877507 python3 "$D"/bench.py sieveX @"$B"/mixed 1 1.4 $arms
arms='spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r merlin_min osprey_min shrike_min twin:0 twin:1 twin:2 twin:4 twin:8 twin:16 twin:32 twin:64 twin:128 twin:256 twin:512 twin:1024 twin:2048 twin:4096 twin:8192 twin:16384 twin:32768 twin:65536 twin:131072 twin:262144 twin:524288 twin:8480 twin:1032 twin:519 twin:528 twin:16640 twin:16896 twin:66049 twin:66052 twin:66064 twin:73728 twin:98816'
SEED=547316 python3 "$D"/bench.py twinB @"$B"/broad 1 1.54 $arms
SEED=547316 python3 "$D"/bench.py twinX @"$B"/mixed 2 1.54 $arms
arms='spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r merlin_min osprey_min shrike_min reply:0 reply:4 reply:5 reply:6 reply:12 reply:14 reply:20 reply:28 reply:36 reply:68 reply:132 reply:256 reply:768 reply:1280 reply:2304 reply:2306 reply:4352 reply:8448 reply:268 reply:270 reply:4364 reply:12544'
SEED=744859 python3 "$D"/bench.py replyB @"$B"/broad 2 1.41 $arms
SEED=744859 python3 "$D"/bench.py replyX @"$B"/mixed 3 1.41 $arms
