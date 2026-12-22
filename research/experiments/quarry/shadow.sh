set -eu
D=research/experiments/quarry
set -- quarry strata36
for n;do
 clang++ -std=c++23 -march=native -O3 versions/compact/$n.cpp -o "bin/quarry/$n" &
 pids="${pids:-} $!"
done
for i in $pids;do wait "$i";done
bash $D/run.sh shadow shadow exact:exact quarry:quarry strata36:strata36
