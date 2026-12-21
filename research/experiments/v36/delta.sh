set -eu
bash build.sh vsim vnext vsky vstar vwave
WORKERS=7 python3 bench.py fresh1 1.965 delta0,delta1,delta2,delta3 v27b:ROUTE_RNG=214157 vsim vnext vsky vstar vwave >fresh1.log 2>&1
python3 stats.py fresh1.csv
WORKERS=7 python3 bench.py alter1 1.845 world36387/ind,world36387/risk,world36387/block,world36387/tight,world36387/mix,axes36387/budget,axes36387/ties,axes36387/gain,axes36387/hazard,axes36387/roles vsim vnext vsky vstar vwave >alter1.log 2>&1
python3 stats.py alter1.csv
