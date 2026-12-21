set -eu
bash build.sh tideplus
WORKERS=6 python3 benchb.py tideplus1 1.944 hollow0,harbor2,raven2 adjusted oldpacked tideplus:LOSS=0:DIV=0:MOOD=0 tideplus:OPEN=.65:END=.978:SPEND=.094:WIDTH=152:LOSS=.76:MOOD=.78 tideplus:OPEN=.76:END=.978:SPEND=.042:WIDTH=96:DIV=.005:LOSS=.35:MOOD=.4 tideplus:OPEN=.47:END=.91:SPEND=.124:WIDTH=80:SPAN=105:PHASE=.04:LOSS=.4:MOOD=.25
python3 stats.py tideplus1.csv
python3 compact36.py tideplus1
python3 meters.py tideplus1 TIDE
for a in $(cut -d, -f1 tideplus1.csv|sort -u|grep ^tideplus);do QUICK=1 python3 paired36.py tideplus1 "$a" oldpacked;done
