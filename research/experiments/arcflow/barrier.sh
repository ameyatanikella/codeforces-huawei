set -e
D=research/experiments/arcflow
python3 $D/barrier.py
clang++ -std=c++23 -march=native -O3 research/sources/former_names/solver_separator.cpp -o bin/separator
for f in bin/cf_local/cases/s1217a/p{05,23}_s00*.in;do TRACESEP=1 ROUTE_TL=.5 bin/separator < "$f" >$D/barrier.out; bin/scorer "$f" $D/barrier.out |tail -1;done
python3 $D/dense.py sepDense plain:separator near:separator,NEAR=18,CAD=512,END=.68 late:separator,BEGIN=.35,END=.76,CAD=1024
