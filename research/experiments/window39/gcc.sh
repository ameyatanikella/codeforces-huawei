set -eu
D=research/experiments/window39
pids=""
for im in 82549aa8f90a 1a329d91cbe1;do
 for std in 20 23; do
  docker run --rm --network none --platform linux/amd64 -i "$im" sh -ec 'cat >/tmp/source.cpp; g++ -std=c++'"$std"' -O2 -DONLINE_JUDGE /tmp/source.cpp -o /tmp/main; echo "$(g++ -dumpfullversion) G++'"$std"' passed"' <versions/compact/v39c_width26.cpp >"$D/gcc-$std-$im.log" 2>&1 &
  pids="$pids $!"
 done
done
for i in $pids;do wait "$i";done
grep passed "$D"/gcc-*.log
