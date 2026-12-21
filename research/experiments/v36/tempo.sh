set -eu
WORKERS=5 python3 ratecheck.py tempo 1.15 study1 stages
python3 rate.py strands1 flow1 menu1 rad1 tempo
