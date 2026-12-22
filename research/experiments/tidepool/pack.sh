set -eu
d=research/experiments/tidepool
a=$1
test ! -e versions/compact/$a.cpp
test ! -e research/sources/former_names/solver_$a.cpp
cp bin/stride/$a.cpp research/sources/former_names/solver_$a.cpp
GOAL=64980 python3 $d/pack.py research/sources/former_names/solver_$a.cpp versions/compact/$a.cpp
wc -lc versions/compact/$a.cpp
shasum -a 256 versions/compact/$a.cpp
python3 $d/measure.py ${a}final:versions/compact/$a.cpp
for x in $a ${a}final;do otool -t bin/stride/$x-cpu|tail -n+2|shasum;done
