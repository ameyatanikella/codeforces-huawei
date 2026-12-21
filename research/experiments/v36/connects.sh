set -eu
bash build.sh connects
WORKERS=6 python3 historypost.py aux1 snapshots .295 islands connects connects:WHAT=0:BONUS=.25:DEPTH=1 connects:WHAT=2:BONUS=.78:DEPTH=1:RATE=.16 connects:WHAT=1:BONUS=.25:DEPTH=0 connects:WHAT=0:BONUS=.63:DEPTH=3:CUT=.16 connects:BONUS=.39:DEPTH=1:WIDTH=270:TOLL=.17
