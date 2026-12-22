set -e
D=research/experiments/arcflow
python3 $D/gibbs.py
clang++ -std=c++23 -march=native -O3 research/sources/former_names/solver_gibbs.cpp -o bin/gibbs
for f in bin/cf_local/cases/s1217a/p{03,05,23}_s00*.in;do TRACEG=1 ROUTE_TL=1 bin/gibbs < "$f" >$D/gibbs.out; bin/scorer "$f" $D/gibbs.out|tail -1;done
PANEL=s01 python3 $D/matched.py gibbs25 draw:gibbs hotter:gibbs,HEAT=2,ORDER=4 greedy:gibbs,HEAT=.19,ORDER=4
