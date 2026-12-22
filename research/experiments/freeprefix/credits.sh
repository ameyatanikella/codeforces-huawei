set -eu
D=research/experiments/freeprefix
tag=$1;shift
python3 "$D/credit.py"
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_finitecredit.cpp -o bin/freeprefix/credit
python3 "$D/bench.py" "$tag" wide "$@"
python3 "$D/stats.py" "$tag" |tee "$D/$tag.log"
python3 "$D/risk.py" "$tag" >"$D/$tag.risk"
head -1 bin/freeprefix/"$tag"/*p10_s02*.log|head -24
