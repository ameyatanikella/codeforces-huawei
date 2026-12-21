set -e
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/rook.py
python3 "$D"/recipes.py
python3 "$D"/carrier.py
bash "$D"/compile.sh recipes carrier rook rook_min aggressive other3
python3 "$D"/check.py rook
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py carrB carrier .52 256 257 260 264 267 280 292 312 332 386
GROUP=bin/sparrow/mixed REF=mix1 python3 "$D"/probe.py carrX carrier .43 256 260 264 280 292
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min aggressive recipes:2 recipes:4 recipes:7 recipes:15 recipes:17 recipes:49 recipes:65 recipes:193 recipes:263 recipes:519 other3'
python3 "$D"/bench.py recB @"$B"/broad 01 2 $arms
python3 "$D"/bench.py recX @"$B"/mixed 13 2 $arms
