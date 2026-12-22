set -eu
mkdir -p bin/check54
cd bin/check54
python3 ../../research/experiments/v50/fake_clock.py ../../research/sources/former_names/solver_v54.cpp read.cpp
python3 ../../research/experiments/v54/pack.py read.cpp packed.cpp
for i in read packed;do clang++ -O3 -march=native -std=c++23 $i.cpp -o $i & done
clang++ -O3 -march=native -std=c++23 ../../versions/compact/v54.cpp -o release
wait
for f in ../cf_local/cases/s1217a/p{03,07,10,13,23}_s00*.in ../../research/experiments/v54/browser.in;do
 for i in read packed; do FAKE_STEP=.00025 ROUTE_TL=2 ./$i < "$f" > $i.out; done
 cmp read.out packed.out
 echo "$f matched"
done
/usr/bin/time -l env ROUTE_TL=2 ./release < ../cf_local/cases/s1217a/p03_s00_N497.in > large.out
../scorer ../cf_local/cases/s1217a/p03_s00_N497.in large.out
