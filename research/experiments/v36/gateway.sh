set -eu
bash build.sh gateway
WORKERS=6 python3 benchb.py gate1 1.896 study0,probe2,hollow1 adjusted stages gateway gateway:DETAIL=0:PERIOD=4096:COND=7 gateway:COND=1:READ=4 gateway:COND=2:EARLY=.22:PERIOD=16384:READ=7 gateway:COND=7:PERIOD=4096:DENS=6:DETAIL=1 gateway:EARLY=.46:PERIOD=2048:READ=4:DENS=5 gateway:EARLY=0:PERIOD=8192:READ=6:DENS=11:UNTIL=.44
python3 stats.py gate1.csv
python3 rates2.py gate1
python3 meters.py gate1 GATE
SHORT=1 python3 strata.py gate1 gateway
