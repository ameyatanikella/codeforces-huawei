set -e
mkdir -p bin/hold90
for f in v38_original v36d v90 v38_original_final;do
 clang++ -std=c++23 -O3 -march=native versions/compact/$f.cpp -o bin/hold90/$f &
done
wait
for f in v38_original v36d v90 v38_original_final;do test -x bin/hold90/$f;done
if cmp -s bin/hold90/v38_original bin/hold90/v38_original_final;then echo 'same binary';fi
python3 research/experiments/v90/holdout.py
