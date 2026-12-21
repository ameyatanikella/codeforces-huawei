set -eu
bash build.sh reach
WORKERS=6 python3 bench.py past1 1.67 trial0,wave1,study2,probe1 vstar stages orbit reach reach:PAST=.63 reach:PAST=2.7 reach:PAST=-4 reach:PAST=-14 reach:RATE=2.4:COLD=.067 reach:OLD=6:FAN=10:PAST=-1 reach:AMT=0:PAST=-3 reach:AMT=.81:PAST=-2
python3 stats.py past1.csv
SHORT=1 python3 strata.py past1 reach
python3 totals.py past1
