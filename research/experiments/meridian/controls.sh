set -eu
for i in kagu v36d v38_original dunlin; do
 g++-16 -std=c++23 -O3 -march=native versions/compact/$i.cpp -o bin/meridian/$i &
done
g++-16 -O3 -std=c++23 -march=native scorer/local_scorer.cpp -o bin/meridian/scorer
wait
for i in kagu v36d v38_original dunlin scorer; do test -x bin/meridian/$i; done
