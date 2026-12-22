set -eu
D=research/experiments/launch
B=bin/launch
clang++ -O2 -std=c++23 -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all research/sources/former_names/solver_meridian.cpp -o "$B/sanmeridian"
for f in research/tests/ex/*.in bin/cf_local/cases/s1217a/p{01,03,07,10,13,15,18,20,23,24}_s00_*.in;do
 ROUTE_TL=.32 "$B/sanmeridian" <"$f" >"$B/sanmeridian.out"
 echo "$f" "$(bin/scorer "$f" "$B/sanmeridian.out"|head -1)"
done
