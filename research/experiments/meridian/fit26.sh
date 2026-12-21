set -eu
D=research/experiments/meridian
B=bin/meridian
g++-16 -std=c++23 -O3 -march=native -ffast-math "$D/linkfit.cpp" -o "$B/linkfit"
all=""
for k in 0 1 2 3; do
 "$B/linkfit" "$B/link_train.bin" "$B/link_hold.bin" "$k" > "$D/grade$k.txt" &
 all="$all $!"
done
for pid in $all;do wait "$pid";done
for k in 0 1 2 3;do tail -2 "$D/grade$k.txt";done
