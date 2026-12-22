set -eu
D=research/experiments/quarry
pids=""
for im in 82549aa8f90a 1a329d91cbe1;do
 for n in quarry strata36 contrast36;do
  docker run --rm --network none --platform linux/amd64 -i "$im" sh -ec 'cat >/tmp/source.cpp;for std in 20 23;do g++ -std=c++$std -O2 /tmp/source.cpp -o /tmp/main;echo "$(g++ -dumpfullversion) G++$std passed";done' <"versions/compact/${n}_450.cpp" >"$D/verified/${n}_450.$im.log" 2>&1 &
  pids="$pids $!"
 done
done
for i in $pids;do wait "$i";done
grep passed "$D"/verified/*.*.log
