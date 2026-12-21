set -eu
bash build.sh resample
WORKERS=6 python3 bench.py sample1 1.68 wave0,trial1,probe2 vstar stages reach resample resample:SOAK=.74:RECENT=315:EACH=.058 resample:SOAK=1.6:RECENT=60:EACH=.012 resample:SOAK=2.5:RECENT=25:EACH=.008 resample:SOAK=.99:RECENT=150:LAG=5 resample:SOAK=1.33:RECENT=250:LAG=3:EACH=.065 resample:SOAK=.5:RECENT=117:OPEN=.24:EACH=.019
python3 stats.py sample1.csv
python3 meters.py sample1 DRAWS
SHORT=1 python3 strata.py sample1 resample
