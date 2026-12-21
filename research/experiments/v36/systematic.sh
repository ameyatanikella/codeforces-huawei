set -eu
bash build.sh systematic
WORKERS=6 python3 bench.py orders1 1.82 study2,delta0,coast1 stages current zoom systematic systematic:LIST=0:GAPW=1:INC=15 systematic:LIST=2:GAPW=2:INC=7 systematic:LIST=3:GAPW=3:INC=5 systematic:LIST=1:GAPF=0 systematic:LIST=3:GAPF=16:GAPW=0:INC=27
python3 stats.py orders1.csv
python3 totals.py orders1
SHORT=1 python3 strata.py orders1 systematic
