set -euo pipefail
python3 fair.py ls1 dev 1.7
python3 screen.py ls1_fair
python3 new.py
g++ -std=c++20 -Wall -O3 -march=native new.cpp -o "$BINDIR/new"
python3 run.py ns dev 1.9 'v20,v27b,new,new:MODE=5:WHEN=.43:RATE=.032:STEP=65536,new:MODE=6:PEN=.18:RATE=.08:WHEN=.37,new:PART=.28:LAG=112:WHEN=.4,new:MODE=1:PART=.25:RATE=.06:PEN=.09'
python3 fair.py ns dev 1.9
python3 screen.py ns_fair
