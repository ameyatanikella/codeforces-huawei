set -eu
python3 gen.py hollow 365328467 4
WORKERS=6 python3 benchb.py exchange4 1.978 hollow0,hollow1,hollow2,hollow3 adjusted market_graph:LIST=15:METRIC=0:DUAL=.45:WEIGHT=0 market_graph:LIST=11:METRIC=.21:DUAL=.2:WEIGHT=.39 market_graph:LIST=15:DUAL=.72:METRIC=.22:WEIGHT=0:BASE=.91 market_graph:LIST=15:METRIC=.1:DUAL=.34:WEIGHT=.61:WIDE=0 market_graph:LIST=15:METRIC=0:DUAL=.45:WEIGHT=0:WIDE=0
python3 stats.py exchange4.csv
python3 totals.py exchange4
SHORT=1 python3 strata.py exchange4 market_graph
