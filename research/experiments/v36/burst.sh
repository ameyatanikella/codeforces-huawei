set -e
bash build.sh burst
WORKERS=7 python3 bench.py burst1 1.42 study0,study1 stages twins0 burst burst:STEPS=2:SCALE=1.36:THIN=.95 burst:ALL=1:STEPS=3:BACK=1:SCALE=2.1:THIN=.43 burst:STEPS=6:FLIP=1:SCALE=1.3:THIN=.38 burst:ALL=1:STEPS=5:THIN=.2:PICK=.47:SCALE=1.2
python3 stats.py burst1.csv
python3 totals.py burst1
