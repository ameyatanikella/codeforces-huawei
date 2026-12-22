set -euo pipefail
D=research/experiments/flux
pids=""
for name in assignment population;do
 for im in 82549aa8f90a 1a329d91cbe1;do
  docker run --rm --network none --platform linux/amd64 -i "$im" sh -ec 'cat >/tmp/source.cpp; g++ -std=c++23 -O2 -DONLINE_JUDGE /tmp/source.cpp -o /tmp/main; echo "$(g++ -dumpfullversion) G++23 passed"' <research/sources/former_names/solver_v40_"$name".cpp >"$D/gcc-$name-$im.log" 2>&1 &
  pids="$pids $!"
 done
done
for i in $pids;do wait "$i";done
grep passed "$D"/gcc-*.log
