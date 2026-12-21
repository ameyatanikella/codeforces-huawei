set -eu
bash dyadrun.sh >dyad.log 2>&1
WORKERS=4 python3 bench.py checkhist full shh fullhist
python3 stats.py checkhist.csv
python3 layers.py checkhist
WORKERS=6 python3 bench.py hmix 1.87 world36251/ind,world36251/risk,world36251/block,world36251/tight,world36251/mix,axes36251/budget,axes36251/ties,axes36251/gain,axes36251/hazard,axes36251/roles fullhist rapid
python3 stats.py hmix.csv
python3 layers.py hmix
