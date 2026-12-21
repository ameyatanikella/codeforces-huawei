set -eu
python3 gen.py raven 365738879 4
WORKERS=6 python3 benchb.py science1 1.963 raven0,raven1,raven2,raven3 adjusted volume:BEND=4.2:VOL=1:FAIR=.55 volume:BEND=2.5:VOL=.43:FAIR=.82 market_graph:LIST=15:DUAL=.72:METRIC=.22:WEIGHT=0:BASE=.91
python3 stats.py science1.csv
python3 totals.py science1
SHORT=1 python3 strata.py science1 volume
