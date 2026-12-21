set -eu
export BINDIR=/tmp/ic27
python3 build_bound.py
g++ -std=c++20 -O3 -march=native /tmp/ic27/bounds.cpp -o /tmp/ic27/bounds
echo 'name,N,points,independent,joined,cost,B,minCostRelaxed,sumRegret' > bounds.csv
for f in ../research_v20/bench_shadow_holdout/*.in; do
 t=$(basename "$f" .in)
 printf '%s,' "$t" >> bounds.csv
 /tmp/ic27/bounds /tmp/ic27/orders/${t}_v27.out < "$f" >>bounds.csv
done
python3 - <<'PY'
import csv
a=list(csv.DictReader(open("bounds.csv")))
assert len(a)==25
print({k:sum(float(x[k])for x in a)for k in ('points','independent','joined')})
PY
