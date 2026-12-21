set -e
bash build.sh book
WORKERS=6 python3 bench.py book1 1.82 wave0,trial0,study3 vstar rolling stages skipgrid:ROWS=1730:BEG=.35 book:ROWS=2400 book book:ROWS=24000:BEG=.43 book:ENTROPY=1:ROWS=8500 book:ENTROPY=2:ROWS=8500 book:ENTROPY=3:ROWS=8500
python3 stats.py book1.csv
python3 totals.py book1
SHORT=1 python3 strata.py book1 book
