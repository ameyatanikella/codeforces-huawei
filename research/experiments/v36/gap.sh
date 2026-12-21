set -eu
bash build.sh gap
WORKERS=6 python3 bench.py gap1 1.63 study1,trial2,wave2 stages vstar reach gap gap:BIAS=4:SLOT=4:BACK=8 gap:BIAS=4:SLOT=1:BACK=72:EVERY=4096 gap:SLOT=2:BACK=120:COPY=2 gap:EVERY=2048:SLOT=3:BACK=2 gap:EVERY=16384:BIAS=6:BACK=64:SLOT=3:OLD=2 gap:EVERY=32768:BACK=80:SLOT=1:BIAS=1
python3 stats.py gap1.csv
python3 totals.py gap1
SHORT=1 python3 strata.py gap1 gap
