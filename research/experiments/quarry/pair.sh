set -eu
D=research/experiments/quarry
bash $D/build.sh pair pair.py
bash $D/run.sh linked wide normal:pair wider:pair,OUT=16,PAIRS=14,EACH=64 fast:pair,PAIRS=3,EACH=8 exact:pair,CREDIT=0,PAIRS=12 rescue:pair,CREDIT=1,OUT=4,PAIRS=6,EACH=16
