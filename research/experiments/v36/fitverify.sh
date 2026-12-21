set -eu
g++ -O3 -ffast-math -march=native -std=c++20 fit.cpp -o "$D/origfit"
for m in 0 1 2 3 4 5; do
 if [ "$m" = 5 ]; then
  MODEL=0 FROM=0 UNTIL=0 "$D/origfit" "$D"/train36/study[012]*.bin >"$D/model$m.txt" 2>"$D/model$m.log"
 else
  MODEL=$m FROM=1 "$D/origfit" "$D"/train36/study[012]*.bin > "$D/model$m.txt" 2> "$D/model$m.log"
 fi
 cmp "model$m.txt" "$D/model$m.txt" || echo "revisit model $m"
done
