set -eu
bash testcounts.sh
bash build.sh core36b
bash assembleb.sh oldgraph oldpacked
bash assembleb.sh countgraph countpacked
bash assembleb.sh leanmodel leanpacked
WORKERS=4 python3 benchb.py graphfull full shh oldpacked core36b countpacked leanpacked
python3 stats.py graphfull.csv
for a in oldpacked countpacked leanpacked;do
 for b in v27b v36 core36b;do python3 paired36.py graphfull "$a" "$b";done
done
