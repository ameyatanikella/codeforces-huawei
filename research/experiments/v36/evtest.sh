set -e
bash build.sh events
python3 bench.py evt1 1.6 study0,study1 rapid events events:PAIRS=3:SIZES=3:TAKE=.46:PACE=4 events:PAIRS=2:BOTH=1:SIZES=5:TAKE=.62:PACE=8 events:TAKE=.58:PACE=10:LAMBDA=.28:TMAX=5 events:PAIRS=5:SIZES=1:PACE=2:TAKE=.62:COVER=.74 >evt1.log
