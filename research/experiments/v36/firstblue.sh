set -euo pipefail
python3 builder.py blue0 blue1 blue2
python3 squeeze.py "$D/blue1.cpp" "$D/f1compact.cpp"
bash audit36.sh blue1
g++ -O3 -march=native -std=c++20 -Wall "$D/f1compact.cpp" -o "$D/f1compact"
g++ -O3 -march=native -std=c++23 -Wall "$D/f1compact.cpp" -o "$D/f123"
for f in ../../tests/ex/*.in;do
  for arm in f1compact f123;do
    out="$D/${arm}_$(basename "$f").out"
    "$D/$arm" <"$f" >"$out"
    "$D/score" "$f" "$out"
  done
done
wc -lc "$D/f1compact.cpp"
