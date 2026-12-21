set -eu
bash build.sh forecast
WORKERS=5 python3 bench.py price1 1.79 delta1,delta2,delta3 stages vstar rolling forecast forecast:CYCLES=2:LOCAL=185:BOLTZ=.112:MIX=.21 forecast:OFF=.036:BOLTZ=.22:COIN=.81:MIX=.32 forecast:CYCLES=4:LOCAL=65:COIN=.18:MIX=.36:OFF=-.33 forecast:CYCLES=2:COIN=1.:LOCAL=165:OFF=-.18:MIX=.135:SHIFT=.08
python3 stats.py price1.csv
python3 totals.py price1
