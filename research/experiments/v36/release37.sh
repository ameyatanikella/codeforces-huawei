#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study"
export S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
arm=${1:-match37}
export arm
python3 candidate37.py "$arm" --verify
cmp "$D/$arm.cpp" "$D/v37/readable_$arm.cpp"
for std in 20 23;do
 target=v37trial
 if [[ "$std" == 23 ]];then target=v37trial23;fi
 g++ -O3 -march=native "-std=c++$std" -Wall "$D/v37/$arm.cpp" -o "$D/$target"
done
g++ -O3 -march=native -std=c++20 -Wall "$D/$arm.cpp" -o "$D/v37read"
for sample in ../../tests/ex/*.in;do
 for version in v37trial v37trial23 v37read;do
   target="$D/check37_${version}_$(basename "$sample")"
   "$D/$version" <"$sample" >"$target.out" 2>"$target.err"
   test ! -s "$target.err"
   "$D/score" "$sample" "$target.out" >"$target.score"
   grep 'valid: yes' "$target.score"
   grep 'points:' "$target.score"
   cmp "$D/check37_v37trial_$(basename "$sample").out" "$target.out"
 done
done
python3 exact36.py "tiny_$arm" v37trial v37trial23 v37read
python3 - <<'PY'
from pathlib import Path
import csv,collections,os
outs=collections.defaultdict(list)
for row in csv.DictReader(open('tiny_'+os.environ['arm']+'.csv')):outs[row['test']].append(row['sha256'])
assert len(outs)==120 and all(len(v)==3 and len(set(v))==1 for v in outs.values())
print('All 120 tiny solution files were byte-identical in both compact modes and the readable build.')
D=Path(os.environ['D'])
old=Path('audit36.cpp').read_text()
needle=' N=n;lo.resize(n);'
assert old.count(needle)==1
(D/'audit37.cpp').write_text(old.replace(needle,' for(int a=0;a<n;a++)fill_n(contacts.extra[a],n,0.);\n'+needle))
PY
g++ -O2 -march=native -std=c++20 -DTESTING36 -DPACKED_FIELDS -DSOLVER="\"$D/$arm.cpp\"" "$D/audit37.cpp" -o "$D/audit37"
"$D/audit37"
wc -lc "$D/v37/$arm.cpp"
shasum -a 256 "$D/v37/$arm.cpp" "$D/$arm.cpp"
sample=../research_v20/bench_shadow_holdout/shh_03_N497.in
/usr/bin/time -l "$D/v37trial" <"$sample" >"$D/v37peak.out" 2>"../v37/${arm}_peak.log"
head -5 "../v37/${arm}_peak.log"
"$D/score" "$sample" "$D/v37peak.out" >"$D/v37peak.score"
grep 'valid: yes' "$D/v37peak.score"
grep 'points:' "$D/v37peak.score"
echo "Release validation passed"
