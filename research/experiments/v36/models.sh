set -e
g++ -O3 -ffast-math -march=native -std=c++20 fit.cpp -o "$D/fit"
for m in 0 1 2 3 4;do
 MODEL=$m FROM=1 "$D/fit" "$D"/train36/study[012]*.bin > model$m.txt 2> model$m.log
done
MODEL=0 FROM=0 UNTIL=0 "$D/fit" "$D"/train36/study[012]*.bin >model5.txt 2>model5.log
