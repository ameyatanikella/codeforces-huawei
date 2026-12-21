set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh finch finch_min kite echo splice loom
python3 "$D"/check.py finch
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min finch_min splice:1 splice:40 loom:0 loom:1 loom:4 loom:16 loom:128 loom:512 loom:1024 loom:1537'
SEED=87016223 python3 "$D"/bench.py spliceB @"$B"/broad 0 1.35 $arms
SEED=87016223 python3 "$D"/bench.py spliceX @"$B"/mixed 2 1.35 $arms
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min finch_min kite:1 kite:2 kite:4 kite:10 kite:26 kite:43 kite:64 kite:138 kite:394 kite:427 kite:514 kite:1027 echo:1 echo:3 echo:5 echo:17 echo:65 echo:129 echo:257 echo:513 echo:1024 echo:3072'
SEED=1867393 python3 "$D"/bench.py songB @"$B"/broad 01 1.22 $arms
SEED=1867393 python3 "$D"/bench.py songX @"$B"/mixed 23 1.22 $arms
