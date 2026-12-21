set -eu
python3 census.py
g++ -std=c++20 -O3 -march=native checkcuts.cpp -o "$BINDIR/cuts"
printf 'arm,file,N,rotation,valid3,exchange,valid4,best3,best4\n' > census.csv
for i in ../research_v20/bench_shadow_holdout/*.in;do
 b=$(basename "$i" .in)
 for a in v20 v25; do
  printf "%s,%s," "$a" "$b" >>census.csv
  "$BINDIR/cuts" "${1:-/tmp/ic25/orders}/${b}_$a.out" <"$i" >>census.csv
 done
done
python3 sumcuts.py
