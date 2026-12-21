set -eu
bash build.sh promote
WORKERS=7 python3 bench.py menu1 1.51 wave0,wave2,trial1 rolling stages promote promote:BLEND=.48:DROP=.5 promote:BLEND=.73:HISTORY0=1.48:DROP=.6:TAR=1.4 promote:STYLE=2:HISTORY0=.96:DROP=6:TAR=1.26 promote:HEAT0=.45:BLEND=.82:DROP=1.4 promote:HEAT0=.9:DROP=4 promote:BLEND=0:DROP=2.2 
python3 stats.py menu1.csv
python3 totals.py menu1
SHORT=1 python3 strata.py menu1 promote
