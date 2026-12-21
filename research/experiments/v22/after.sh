set -euo pipefail
export BINDIR=/tmp/ic22
while [[ ! -f rss.log ]] || ! grep -q "v22 " rss.log;do sleep 3;done
python3 mkupper.py
g++ -std=c++20 -O3 -march=native -Wall upper.cpp -o "$BINDIR/upper"
python3 upper.py | tee upper.log
LOG=1 bash do.sh 19 1.65 v20,v21,v22,lab,lab:ST=0:STRENGTH=1,lab:FD=.25:STRENGTH=.35:COST=.65,lab:FD=.07:STRENGTH=.55:COST=.55:ST=0,lab:FD=.06:STRENGTH=1.6:COST=.25 5 111
