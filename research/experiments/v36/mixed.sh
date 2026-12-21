set -eu
bash build.sh mixcost mixvolume mixmarket
python3 gen.py willow 366027007 4
WORKERS=6 python3 benchb.py mixing1 1.923 willow0,willow1,willow2,willow3 adjusted mixcost mixvolume mixmarket forkrule:RATE=.15:SLIFT=.95:SDEAD=.20:SMAX=1.27
python3 stats.py mixing1.csv
python3 rates2.py mixing1
SHORT=1 python3 strata.py mixing1 mix
