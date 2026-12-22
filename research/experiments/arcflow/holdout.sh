set -eu
D=research/experiments/arcflow
mkdir -p bin/holdChannel
for f in v38_original v36d channel; do
 clang++ -std=c++23 -O3 -march=native versions/compact/$f.cpp -o bin/holdChannel/$f &
done
wait
for f in v38_original v36d channel; do test -x bin/holdChannel/$f;done
python3 $D/holdout.py
