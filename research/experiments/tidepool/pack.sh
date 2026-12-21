set -eu
d=research/experiments/tidepool
a=$1
test ! -e versions/$a.cpp
test ! -e research/sources/solver_$a.cpp
cp bin/stride/$a.cpp research/sources/solver_$a.cpp
GOAL=64980 python3 $d/pack.py research/sources/solver_$a.cpp versions/$a.cpp
wc -lc versions/$a.cpp
shasum -a 256 versions/$a.cpp
python3 $d/measure.py ${a}final:versions/$a.cpp
for x in $a ${a}final;do otool -t bin/stride/$x-cpu|tail -n+2|shasum;done
