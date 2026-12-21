set -eu
python3 two.py
g++ -std=c++20 -O3 -march=native checktwo.cpp -o "$BINDIR/double"
printf 'arm,file,N,firsts,probes,bestPair,i,k,l,x,y,z\n' > paired_census.csv
for i in ../research_v20/bench_shadow_holdout/*.in;do
 b=$(basename "$i" .in)
 for a in v20 v25;do
  printf "%s,%s," "$a" "$b" >>paired_census.csv
  "$BINDIR/double" "${1:-/tmp/ic25/orders}/${b}_$a.out" <"$i" >>paired_census.csv
 done
done
python3 - <<'PY'
import csv
r=list(csv.DictReader(open('paired_census.csv')))
for a in ['v20','v25']:
 z=[x for x in r if x['arm']==a];print(a,len(z),sum(int(x['firsts'])for x in z),sum(int(x['probes'])for x in z),sum(float(x['bestPair'])>1e-9 for x in z),sum(float(x['bestPair']) for x in z))
PY
