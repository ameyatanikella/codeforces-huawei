set -eu
bash build.sh fullhist
python3 gen.py wave 362007107 4
WORKERS=6 python3 bench.py hcheck 1.95 wave0,wave1,wave2,wave3 v27b:ROUTE_RNG=26536 rapid fullhist fullhist:CUT=.785:WIDTH=960:DEG=15:TOLL=.13:JITTER=.035 fullhist:RARE=14:ACTIVE=10:FACTOR=1.76:INITPRICE=.74
python3 stats.py hcheck.csv
python3 totals.py hcheck
