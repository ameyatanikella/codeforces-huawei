set -e
python3 late.py
g++ -O3 -std=c++20 -march=native late.cpp -o "$BINDIR/late"
python3 run.py ls1 dev 1.7 'v20,v27b,late,late:LAG=16:FROM=.3:PART=.4,late:LAG=256:FROM=.61:PART=.93:CAP=1.6,late:LAG=112:FROM=.47:PART=.32:CAP=6'
python3 screen.py ls1
