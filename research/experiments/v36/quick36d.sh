set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study"
export S=../../sources/former_names/solver_v27b.cpp
unset ROUTE_RNG ROUTE_TL
python3 send36d.py --verify
g++ -std=c++23 -O3 -march=native -Wall ../../../versions/compact/v36d.cpp -o "$D/v36d23"
for file in ../../tests/ex/*.in;do
 out="$D/quickd_$(basename "$file")"
 "$D/v36d23" <"$file" >"$out" 2>"$out.err"
 test ! -s "$out.err"
 "$D/score" "$file" "$out"|grep -E 'valid:|points:'
done
input=../research_v20/bench_shadow_holdout/shh_03_N497.in
/usr/bin/time -l "$D/v36d23" <"$input" >"$D/peak_v36d23.out" 2>peak_v36d23.log
grep -E 'real|maximum resident' peak_v36d23.log
"$D/score" "$input" "$D/peak_v36d23.out" |tee -a peak_v36d23.log
