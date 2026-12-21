set -eu
bash build.sh tandem
python3 historypost.py both1 snapshots .314 islands tandem tandem:BATCH=1 tandem:BATCH=15:ORDER=2:DELAY=.15 tandem:BATCH=7:WIDTH=335:BOTH=1:LEN=83 tandem:BATCH=0:ORDER=1:LEN=120:TOLL=.1 tandem:BATCH=3:PAIR=4:GLOBE=.7:BREADTH=.35 tandem:BATCH=200
