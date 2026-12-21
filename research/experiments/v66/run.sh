set -e
D=research/experiments/v66
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 $D/replay.cpp -o bin/replay66
mkdir -p bin/snap66
ls bin/cf_local/cases/s1217a/*s0[01]* | grep -v p20_ | xargs -P9 -n1 sh -c 'b=$(basename "$0" .in); SNAP=bin/snap66/$b ROUTE_TL=2 bin/replay66 < "$0" > bin/snap66/$b.out'
