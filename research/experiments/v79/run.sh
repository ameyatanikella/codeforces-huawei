set -e
python3 research/experiments/v79/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v79.cpp -o bin/v79
for a in 0 16 128;do
  AGE=$a MARGIN=2 TRACE79=1 ROUTE_TL=2 bin/v79 < bin/cf_local/cases/s1217a/p10_s00_N497.in >bin/probe79.out
done
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam recent79 bin/v79
runfam tabu79 bin/v79 "AGE=128 MARGIN=3"
runfam short79 bin/v79 "AGE=4 MARGIN=99"
python3 research/experiments/v52/cmp.py|tail -6
