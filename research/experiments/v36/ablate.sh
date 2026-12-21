set -eu
bash build.sh ablate
WORKERS=6 python3 bench.py partial1 1.90 probe0,probe1,probe2 vstar stages ablate ablate:ROWS=0 ablate:ROWS=0:STOP=.978:RUNB=0 ablate:STOP=.961:RUNB=0 ablate:STOP=.485 ablate:STOP=.659 ablate:STOP=.875
python3 stats.py partial1.csv
SHORT=1 python3 strata.py partial1 ablate
python3 totals.py partial1
