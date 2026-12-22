set -eu
D=research/experiments/arcflow
python3 $D/fragment.py
clang++ -march=native -std=c++23 -O3 research/sources/former_names/solver_fragment.cpp -o bin/fragment
for f in bin/cf_local/cases/s1217a/*s00*.in;do
 echo "$(basename "$f" .in) $(SEEDCHECK=1 ROUTE_TL=2 bin/fragment < "$f")"
done | tee $D/frag.log
