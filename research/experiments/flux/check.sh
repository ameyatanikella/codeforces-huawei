set -euo pipefail
D=research/experiments/flux
for name in assignment population;do
 t=bin/flux/debug_$name
 src=research/sources/former_names/solver_v40_$name.cpp
 clang++ -O1 -g -std=c++23 -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all "$src" -o "$t"
 for f in research/tests/ex/*.in bin/cf_local/cases/s1217a/p{01,03,07,10,13,17,20,23,25}_s00*.in;do
  ROUTE_TL=.55 CHECK=1 "$t" < "$f" > "$t.out" 2>"$t.err" || { tail -15 "$t.err"; exit 1; }
  bin/scorer "$f" "$t.out" |grep -q 'valid: yes'
  echo "$name $f valid"
 done
done
