set -eu
python3 gen.py harbor 364159871 4
bash build.sh adjusted beacon
b='beacon:KEY=1:A=4.8:B=1.02:DIFF=.68'
WORKERS=6 python3 benchb.py harbor1 1.949 harbor0,harbor1,harbor2,harbor3 adjusted beacon "$b"
python3 stats.py harbor1.csv
for ctrl in v27b v36 adjusted;do python3 paired36.py harbor1 "$b" "$ctrl";done
python3 totals.py harbor1
python3 rate.py harbor1
