set -eu
export BINDIR=/tmp/ic27
python3 mechanism.py
g++ -std=c++20 -O3 -march=native "$BINDIR/trace.cpp" -o "$BINDIR/probe"
python3 bench.py mechanism.csv 1.55 v20,v26b,probe 12345 $(python3 cases.py 31)
python3 - <<'PY'
import csv
x=list(csv.DictReader(open('mechanism.csv')))
assert len(x)==105 and all(r['valid']=='1'for r in x)
y=[list(map(int,r['log'].split()))for r in x if r['arm']=='probe']
print('opened closed strict records demotions failed ordinary wins')
print([sum(z) for z in zip(*y)])
print('cases with any events', [sum(a>0 for a in z) for z in zip(*y)])
PY
