set -eu
bash build.sh flexwidth
export WORKERS=6
python3 historypost.py range1 snapshots .31 islands flexwidth flexwidth:BAND=7:SLIDE=2 flexwidth:BAND=10:SLIDE=2:FUZZY=.13:FAR=.008 flexwidth:BAND=10:SLIDE=1:FOCUS=1 flexwidth:BAND=10:SLIDE=1:FOCUS=3:BREADTH=.22 flexwidth:BAND=9:SLIDE=1:FOCUS=4:LEN=46 flexwidth:BAND=11:SLIDE=0:BREADTH=.068:LEN=41:GLOBE=.55 flexwidth:BAND=10:SLIDE=3:FOCUS=3:LEN=56:BREADTH=.28 flexwidth:BAND=12:SLIDE=2:FUZZY=.45:BREADTH=.084
test "$(wc -l < range1.csv)" -eq 880
