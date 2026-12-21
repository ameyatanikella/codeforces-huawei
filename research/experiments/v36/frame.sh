set -eu
bash build.sh frame
WORKERS=6 python3 benchb.py frame1 1.925 wave0,study2,coast2,probe2 stages adjusted frame:CODE={0..7} frame:CODE=7:PRICE=.9:TAPER=.81 frame:CODE=3:PRICE=.59:TAPER=.72
python3 stats.py frame1.csv
python3 effectframe.py frame1
python3 totals.py frame1
python3 rate.py frame1
