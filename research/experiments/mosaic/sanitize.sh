set -euo pipefail
D=research/experiments/mosaic
f=bin/mosaic/chrono_debug
clang++ -std=c++23 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all research/sources/former_names/solver_chronos.cpp -o "$f"
for a in research/tests/ex/*.in bin/cf_local/cases/s1217a/p{01,03,07,10,12,13,15,20,23,25}_s00*.in;do
 ROUTE_TL=.8 "$f" < "$a" > "$f.out"
 bin/scorer "$a" "$f.out" |grep -q 'valid: yes'
 echo "$a OK"
done
