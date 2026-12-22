set -eu
D=research/experiments/freeprefix
tag=$1; shift
python3 "$D/guide.py"
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_pricewalk.cpp -o bin/freeprefix/gls
python3 "$D/bench.py" "$tag" wide "$@"
python3 "$D/stats.py" "$tag" |tee "$D/$tag.log"
python3 "$D/risk.py" "$tag" >"$D/$tag.risk"
grep 'p10 ' "$D/$tag.risk"
