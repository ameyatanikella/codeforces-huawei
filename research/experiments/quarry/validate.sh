set -eu
D=research/experiments/quarry
q=bin/quarry/tests
mkdir -p "$q"
f=bin/cf_local/cases/s1217a/p23_s00_N497.in
for n in quarry strata36 contrast36;do
 clang++ -std=c++23 -march=native -O3 versions/compact/$n.cpp -o "$q/$n" &
 pids="${pids:-} $!"
done
for i in $pids;do wait "$i";done
for n in quarry strata36 contrast36;do
 /usr/bin/time -l "$q/$n" <"$f" >"$q/$n.out" 2>"$D/$n.memory"
 bin/scorer "$f" "$q/$n.out" |grep 'valid: yes'
 head -2 "$D/$n.memory"
done
pids=""
for im in 82549aa8f90a 1a329d91cbe1;do
 for n in quarry strata36 contrast36;do
  docker run --rm --network none --platform linux/amd64 -i "$im" sh -ec 'cat >/tmp/source.cpp;for std in 20 23;do g++ -std=c++$std -O2 -Wall -Wextra /tmp/source.cpp -o /tmp/main;echo "$(g++ -dumpfullversion) G++$std passed";done' <"versions/compact/$n.cpp" >"$D/$n.$im.log" 2>&1 &
  pids="$pids $!"
 done
done
for i in $pids;do wait "$i";done
grep 'passed' "$D"/*.*.log
