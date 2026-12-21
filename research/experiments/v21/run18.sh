set -eu
while [ ! -e r17.csv ] || [ $(wc -l <r17.csv) -lt 353 ];do sleep 2; done
python3 free_bound.py >free_bound.log
cat free_bound.log
python3 test_rank.py
g++ -std=c++20 -Wall -O3 -march=native rank.cpp -o /tmp/ic21/rank
python3 bench.py r18.csv 2 v20,v21,rank 34289 ../research_v20/bench_shadow{,_r5,_holdout}/*.in ../research_v20/improvement_holdout_inputs/*/*.in
python3 report.py r18.csv
