#!/bin/bash
# Run from the project root after the larger comparisons.
set -euo pipefail
D=$PWD/bin/v47_study
export D
unset ROUTE_TL ROUTE_RNG
arm=$1
report_dir=${2:-v47}
cp "$D/scorer" "$D/score"
cd "research/results/$report_dir"
label=small
if [[ $report_dir != v47 || $arm != release ]];then label=small_"$arm";fi
python3 ../../experiments/v36/exact36.py "$label" v36d v38_original "$arm" "$arm"_readable
python3 - "$label" <<'PY'
import csv,collections,sys
orders=collections.defaultdict(set)
for r in csv.DictReader(open(sys.argv[1]+'.csv')):
 if r['arm'] not in ('v36d','v38_original'):orders[r['test']].add(r['sha256'])
assert len(orders)==120 and all(len(v)==1 for v in orders.values())
print('120 compact and readable orders agree.')
PY
