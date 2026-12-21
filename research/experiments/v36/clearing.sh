set -eu
bash build.sh clearing
g++ -O2 -std=c++20 -DTESTING36 -DSOLVER="\"$D/clearing.cpp\"" checkclearing.cpp -o "$D/checkclearing"
"$D/checkclearing"
WORKERS=6 python3 benchb.py trade1 1.825 wave1,probe0,harbor3 stages adjusted clearing clearing:WEIGHT=3.5:TAX=.4:BASE=.75 clearing:WEIGHT=-1.4:BASE=.42 clearing:WEIGHT=1.23:PACE=524288:BASE=.5 clearing:BILL=4:WEIGHT=2.8:BASE=1 clearing:WEIGHT=0:HARD=0 clearing:WEIGHT=1.92:BASE=.2:HARD=1.4
python3 stats.py trade1.csv
python3 meters.py trade1 TRADE
python3 totals.py trade1
SHORT=1 python3 strata.py trade1 clearing
