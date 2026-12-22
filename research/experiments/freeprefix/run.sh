set -eu
D=research/experiments/freeprefix
tag=$1;shift
test ! -e bin/freeprefix/"$tag"
pids=''
for ref in v38_original v36d;do
 clang++ -march=native -O3 -std=c++23 "versions/compact/$ref.cpp" -o "bin/freeprefix/${ref%_original}" &
 pids="$pids $!"
done
for i in $pids;do wait "$i";done
python3 "$D/bench.py" "$tag" wide "$@" >"$D/$tag.progress" 2>&1 || { tail "$D/$tag.progress";exit 1; }
python3 "$D/stats.py" "$tag" |tee "$D/$tag.log"
