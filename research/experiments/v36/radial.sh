set -eu
bash build.sh radial
WORKERS=7 python3 bench.py rad1 1.46 study1,study3 rolling stages radial radial:OPT=0:BETA=.67:DEP=3:TRI=4 radial:OPT=.8:BETA=.9:TRI=7:COST=1.22 radial:OPT=.37:TRI=7:COST=2.1:DEP=4 radial:BETA=1.11:DEP=8:TRI=3:PART=4
python3 stats.py rad1.csv
python3 totals.py rad1
