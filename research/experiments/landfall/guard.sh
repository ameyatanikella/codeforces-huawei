set -eu
d=research/experiments/landfall
nm=$1
clang++ -std=c++23 -march=native -O3 -DMOCK_WIN versions/compact/$nm.cpp -o bin/stride/${nm}mock
while [ ! -s $d/$2.csv ];do sleep 2;done
python3 research/experiments/stride/releasecheck.py ${nm}mock
python3 $d/four.py ${nm}guard bills 4.0 $nm:${nm}mock
python3 $d/four.py ${nm}_cliffs cliffs 1.7 tempo:tempomock $nm:${nm}mock
python3 $d/four.py ${nm}_density edges2 1.6 tempo:tempomock $nm:${nm}mock
python3 $d/limits.py $nm
