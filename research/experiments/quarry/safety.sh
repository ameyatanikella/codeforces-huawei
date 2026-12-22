set -eu
D=research/experiments/quarry
mkdir -p bin/quarry/check
for n in quarry strata36 contrast36;do
 (
  clang++ -std=c++23 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer "versions/compact/${n}_450.cpp" -o "bin/quarry/check/$n"
  for f in research/tests/ex/*.in bin/cf_local/cases/contrast100/p{01,03,05,06,10,13,14,15,18,20,23,25}_s00_*.in;do
   ROUTE_TL=.36 "bin/quarry/check/$n" <"$f" >"bin/quarry/check/$n.out"
   bin/scorer "$f" "bin/quarry/check/$n.out" |grep 'valid: yes'
  done
 ) >"$D/verified/$n.san" 2>&1 &
 pids="${pids:-} $!"
done
for i in $pids;do wait "$i";done
grep -c 'valid: yes' "$D"/verified/*.san
