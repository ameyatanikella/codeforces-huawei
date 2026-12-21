set -eu
bash build.sh chartgap
export WORKERS=6
python3 benchb.py chart1 1.791 coast0,study2,wave1 stages adjusted chartgap chartgap:KT=2:SK=8:QK=12 chartgap:KT=4:SK=3:RK=.2:QK=8 chartgap:KT=5:SK=3:RK=1.13:QK=13 chartgap:KT=3:SK=5:WK=.2:QK=8
python3 stats.py chart1.csv
python3 totals.py chart1
python3 rate.py chart1
SHORT=1 python3 strata.py chart1 chartgap
