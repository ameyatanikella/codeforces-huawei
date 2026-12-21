set -eu
bash build.sh vreef vrow vemit vcurr
python3 gen.py coast 362909887 4
WORKERS=6 python3 bench.py coast1 1.945 coast0,coast1,coast2,coast3 vstar vreef vrow vemit vcurr stages
python3 stats.py coast1.csv
python3 families.py coast1
python3 effect.py coast1 vstar
python3 rate.py coast1
