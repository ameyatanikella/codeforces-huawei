set -eu
D=research/experiments/mosaic
for name in tile split treecut;do
 target=bin/mosaic/standalone_$name
 clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_mosaic_$name.cpp -o "$target"
 for f in research/tests/ex/*.in bin/cf_local/cases/s1217a/p{03,13,23}_s00*.in;do
  ROUTE_TL=.28 "$target" < "$f" > "$target.out" 2>"$target.err"
  bin/scorer "$f" "$target.out" |grep -q 'valid: yes'
 done
 echo "$name built, five valid outputs"
done
python3 research/experiments/quarry/equivalence.py chronos
