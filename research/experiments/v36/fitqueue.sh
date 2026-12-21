set -u
bash build.sh learnfeat >learnfeat.log 2>&1 && python3 featuregen.py >>learnfeat.log 2>&1 
if [ -f fit_arcs.cpp ] && [ -d "$D/features" ]; then
 g++ -O3 -march=native -std=c++20 -Wall fit_arcs.cpp -o "$D/fit_arcs" >fitbuild.log 2>&1 && "$D"/fit "$D"/features/*.bin >fit.log 2>fiterr.log
fi
bash delta.sh >delta.log 2>&1
