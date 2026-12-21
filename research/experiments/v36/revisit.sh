set -eu
bash build.sh revisit
WORKERS=6 python3 bench.py back1 1.63 trial2,study2,wave0 vstar stages vreef revisit revisit:VAR=.33:HIT=8192:DEPOT=34 revisit:BIAS=.85:VAR=3.4:STYLE2=1 revisit:HIT=65536:STYLE2=2:DEPOT=320:WAIT=14 revisit:HIT=16384:DEPOT=128:BIAS=1.7:VAR=1.4 revisit:START=.6:HIT=16384:BIAS=1.1:VAR=.73:DEPOT=512 revisit:START=.09:HIT=32768:DEPOT=64:WAIT=6:VAR=.95:SEEN=4
python3 stats.py back1.csv
python3 meters.py back1 VISITS
SHORT=1 python3 strata.py back1 revisit
