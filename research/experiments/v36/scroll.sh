set -eu
bash build.sh scroll
WORKERS=6 python3 benchb.py localr1 1.75 wave2,probe2,coast2 stages adjusted scroll scroll:CLASS=5:PASTN=50:AUDIT=1 scroll:CLASS=3:EACH=4096:SPAN=14:FREQ=64 scroll:CLASS=4:SPAN=59:NEED=6 scroll:CLASS=0:SPAN=18:BEGIN=.45:PASTN=247:FREQ=128 scroll:CLASS=2:SPAN=21:PASTN=31:EACH=8192:FREQ=128:NEED=5 scroll:CLASS=4:SPAN=21:FREQ=64:JOLT=.74:NEED=4
python3 meters.py localr1 SCROLL
python3 stats.py localr1.csv
SHORT=1 python3 strata.py localr1 scroll
python3 totals.py localr1
