set -eu
bash build.sh temper
export WORKERS=6
python3 historypost.py shell1 snapshots .34 islands temper temper:HEAT=.108:PEN=.012 temper:LEN=52:CYCLES=720:FORK=10:HEAT=.105 temper:FORK=5:CHOOSE=.85:HEAT=.135 temper:FORK=20:CHOOSE=.36:HEAT=.12:CYCLES=1080 temper:FORK=12:HEAT=.18:MIN=.08:PEN=.5 temper:LEN=70:HEAT=.085:PEN=.03:CYCLES=850
bash combinations.sh > combinations.log 2>&1
