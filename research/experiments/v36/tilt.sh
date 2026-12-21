set -eu
bash build.sh tilt
WORKERS=6 python3 bench.py tilt1 1.44 study0,study1 stages twins0 tilt tilt:FORM=2:CYC=80:AX=.32:AY=.26:Z=.9:POW=.7 tilt:FORM=4:AX=.22:AY=.145:CYC=8:BASE=.25 tilt:FORM=3:BASE=.2:AX=.23:AY=.12:CYC=260 tilt:FORM=5:AX=0:AY=.145:BASE=.12 tilt:BASE=0:AX=0:AY=0
python3 stats.py tilt1.csv
python3 totals.py tilt1
