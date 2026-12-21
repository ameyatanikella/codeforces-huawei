set -eu
bash build.sh market_graph
WORKERS=6 python3 benchb.py market3 1.864 study3,harbor1,coast0 adjusted stages market_graph market_graph:LIST=15:DUAL=.57:WEIGHT=.81 market_graph:LIST=15:DUAL=.72:METRIC=.22:WEIGHT=0:BASE=.91 market_graph:LIST=9:METRIC=.41:WEIGHT=1.1:BASE=.34 market_graph:LIST=11:METRIC=.21:DUAL=.2:WEIGHT=.39 market_graph:LIST=15:METRIC=-.16:WEIGHT=-.58:DUAL=.15 market_graph:LIST=14:WEIGHT=.52:METRIC=.37:HARD=1.39 market_graph:LIST=15:METRIC=0:DUAL=.45:WEIGHT=0
python3 stats.py market3.csv
python3 meters.py market3 MKT
python3 totals.py market3
SHORT=1 python3 strata.py market3 market_graph
