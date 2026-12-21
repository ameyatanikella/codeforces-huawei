set -e
bash build.sh strands
WORKERS=6 python3 bench.py strands1 1.44 study1,study2 stages twins0 strands strands:MENU=0:KEEP=.52:COARSE=10:COSTAR=1.3 strands:MENU=2:COSTAR=1.0:COARSE=12 strands:COARSE=5:KEEP=.64:STEP=16384:COSTAR=1.57 strands:KEEP=.38:COSTAR=1.8:COARSE=13:RANGE=9:MISS=0 strands:KEEP=.57:COSTAR=1.88:COARSE=12:OLDEN=.45:PRICES=.4
python3 stats.py strands1.csv
python3 totals.py strands1
