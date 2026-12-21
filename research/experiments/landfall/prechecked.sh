set -eu
d=research/experiments/landfall
python3 $d/prechecked.py
for key in eddy swash wash; do clang++ -std=c++23 -O3 -march=native bin/stride/${key}fixed.cpp -o bin/stride/${key}fixed; done
while [ ! -s $d/estuary_limits.csv ];do sleep 2;done
python3 $d/four.py fixed_once price50 1.2 base:eddyfixed child:swashfixed both:washfixed
python3 $d/equalwork.py fixed_once
