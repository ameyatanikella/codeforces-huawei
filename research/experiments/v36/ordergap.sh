set -eu
bash build.sh ordergap
WORKERS=6 python3 dags.py skip1 1.74 wave0,delta2,coast1,study0,trial1 stages current ordergap:CAP0=0 ordergap ordergap:CAP0=2:FIX=24:PRICE=.9:BASE0=.25 ordergap:CAP0=8:FIX=72:BASE0=.77:PRICE=.48 ordergap:CAP0=14:FIX=26:SPAN=48:BASE0=.16:PRICE=.48:UNTIL=.69 ordergap:CAP0=3:FIX=85:BASE0=.64:PRICE=.38:UNTIL=.57 ordergap:CAP0=8:FIX=174:PRICE=.46:BASE0=.38
python3 stats.py skip1.csv
SHORT=1 python3 strata.py skip1 ordergap
python3 totals.py skip1
python3 meters.py skip1 OWED
