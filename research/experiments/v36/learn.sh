set -e
bash build.sh samplepath
python3 sample.py
python3 fitpath.py
g++ -O3 -ffast-math -march=native -std=c++20 "$D/fitpath.cpp" -o "$D/fitpath"
for m in 0 1 2 3;do
 MODEL=$m EPOCHS=12 "$D/fitpath" "$D"/learn/study[012]*.bin > path$m.txt 2> path$m.log
done
