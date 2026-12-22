set -eu
D=research/experiments/quarry
for n in quarry strata36 contrast36;do
 clang++ -O3 -march=native -std=c++23 versions/compact/${n}_450.cpp -o bin/quarry/tests/${n}_450 &
 pids="${pids:-} $!"
done
for i in $pids;do wait "$i";done
python3 "$D/times.py" >"$D/retest.log"
cat "$D/retest.log"
