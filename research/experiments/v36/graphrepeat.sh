set -eu
bash assembleb.sh shortclock guardpacked
WORKERS=3 python3 benchb.py graphredo full shh countpacked guardpacked
python3 stats.py graphredo.csv
for a in countpacked guardpacked;do for b in v27b v36;do python3 paired36.py graphredo "$a" "$b";done;done
