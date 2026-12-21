set -eu
bash build.sh forks
WORKERS=6 python3 forkrun.py forks1 1.758 study0,study1,study2,study3 adjusted stages forks
python3 stats.py forks1.csv
python3 meters.py forks1 PROBE
python3 totals.py forks1
