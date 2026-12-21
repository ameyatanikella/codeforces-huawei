set -eu
bash build.sh smooth
WORKERS=5 python3 bench.py shape1 1.62 study1,wave2 stages rolling vstar smooth smooth:SHAPE0=1:LIMIT=.08:WEIGHT=.56 smooth:SHAPE0=2:LIMIT=.33:WEIGHT=.61 smooth:SHAPE0=3:LIMIT=.44:WEIGHT=.68 smooth:SHAPE0=4:WEIGHT=.87 smooth:SHAPE0=5:WEIGHT=.25 smooth:SHAPE0=8:WEIGHT=.37 smooth:WEIGHT=0:PERT=.54:PHASES=6
python3 stats.py shape1.csv
python3 totals.py shape1
