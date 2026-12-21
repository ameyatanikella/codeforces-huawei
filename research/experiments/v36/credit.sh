set -eu
bash build.sh credit
WORKERS=6 python3 bench.py ucb1 1.72 wave2,study3,coast0 stages zoom credit credit:REWARD=0:CROWD=0:EARLY=2.3 credit:REWARD=1.14:EARLY=.1:CROWD=.29 credit:EARLY=.3:CROWD=.57:SUPPORT=0:REWARD=-.47 credit:LIFE0=.26:EARLY=.3:REWARD=.38 credit:EARLY=0:CROWD=-.41:REWARD=.37 credit:CROWD=.72:REWARD=.95:CONTEXT=0:FORGET=.82 credit:SUPPORT=0:CROWD=1.2:REWARD=1.74:EARLY=.53
python3 stats.py ucb1.csv
SHORT=1 python3 strata.py ucb1 credit
python3 meters.py ucb1 JOBS
python3 totals.py ucb1
