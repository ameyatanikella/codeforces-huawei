set -eu
bash build.sh alternating
export WORKERS=6
python3 historypost.py alt1 snapshots .27 islands alternating alternating:PARTS=16:BREADTH=.06 alternating:PARTS=9:BREADTH=.25:PIECES=1 alternating:PARTS=13:BREADTH=1.32 alternating:PARTS=13:BATH=.158:HOPS=14 alternating:PARTS=10:BATH=.21:BREADTH=.12 alternating:PARTS=14:BATH=.104:PIECES=1
