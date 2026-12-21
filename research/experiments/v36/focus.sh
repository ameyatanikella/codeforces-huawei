set -eu
bash build.sh focus
WORKERS=7 python3 bench.py foc1 1.32 study2,study3 stages slim focus focus:FACTOR=1.3 focus:ACTIVE=14:RARE=16:FACTOR=2:OLD=1:NEAR=55 focus:DYN=18:FACTOR=1.56 focus:ACTIVE=0:OLD=0:FACTOR=.88 focus:RARE=8:OLD=1:NEAR=35:FACTOR=1.2
python3 stats.py foc1.csv
python3 totals.py foc1
