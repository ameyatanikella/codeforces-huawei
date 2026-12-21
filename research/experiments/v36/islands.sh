set -eu
bash build.sh islands
python3 historypost.py isles1 snapshots .285 glued:LOCK=.81:FUZZ=.09:QUOTA=.42:MARGIN=.1:TOLL=.135:DEG=17 islands islands:PAIR=4:GLOBE=.75:BREADTH=.42 islands:PAIR=1:GLOBE=.65:BREADTH=.33:PIVOTS=12 islands:PAIR=2:GLOBE=.42:BREADTH=.52:PIECES=3 islands:PAIR=3:LEN=116:WIDTH=335:FUZZ=.36 islands:PAIR=2:GLOBE=.27:BREADTH=.15:LEN=80 islands:PAIR=0:PIECES=3:BREADTH=.13:FUZZ=.18
