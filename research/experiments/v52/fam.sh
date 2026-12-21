#!/bin/bash
# usage: fam.sh TAG BIN "ENV=.." -> research/experiments/v52/fam/TAG.csv  (case,seed,points)
# Headroom family p03/p10/p23 (12 cases) x seeds 1..3 at ROUTE_TL=2.0, 6 parallel jobs.
TAG=$1; BIN=$2; ENVS=$3
D=/Users/ameya/Downloads/files; C=$D/bin/cf_local/cases/s1217a; S=$D/bin/scorer
O=$D/research/experiments/v52/fam; mkdir -p $O; W=$(mktemp -d)
for f in $(ls $C | grep -E '^p(03|10|23)_' | sed 's/\.in$//'); do for r in 1 2 3; do echo "$f $r"; done; done |
 xargs -P6 -n2 sh -c "env $ENVS ROUTE_RNG=\$1 ROUTE_TL=2.0 $BIN < $C/\$0.in > $W/\$0_\$1.out"
echo "case,seed,points" > $O/$TAG.csv
for o in $W/*.out; do b=$(basename $o .out); f=${b%_*}; r=${b##*_}; echo "$f,$r,$($S $C/$f.in $o | awk '/points/{print $2}')" >> $O/$TAG.csv; done
rm -rf $W
python3 - "$O" "$TAG" <<'P'
import csv,sys,statistics as st
O,t=sys.argv[1],sys.argv[2]
def L(x): return {(r['case'],r['seed']):float(r['points'] or 0) for r in csv.DictReader(open(f'{O}/{x}.csv'))}
a=L(t)
try: b=L('base')
except FileNotFoundError: b=a
d=[a[k]-b[k] for k in a]; per={}
for (c,s),v in a.items(): per.setdefault(c[:3],[]).append(v-b[(c,s)])
print(f"{t:14s} mean/case {st.mean(d):+.4f}  SE {st.pstdev(d)/len(d)**.5:.4f}  "+' '.join(f'{p}:{st.mean(v):+.3f}' for p,v in sorted(per.items())))
P
