set -eu
bash build.sh refused
export WORKERS=6
python3 archived.py market1 1.85 study2,coast1,harbor2 adjusted stages refused:ROWS=4800:BEG=.22
python3 stats.py market1.csv
python3 totals.py market1
python3 refusedview.py market2 market1 1.7 refused:SET=1:ROWS=1560 refused:SET=2:ROWS=1560 refused:SET=4:ROWS=1560 refused:SET=8:ROWS=1560 refused:SET=1:ROWS=3000 refused:SET=3:ROWS=1500 refused:SET=5:ROWS=1500 refused:SET=9:ROWS=1500 refused:SET=1:ROWS=4800 refused:SET=15:ROWS=1200 refused:SET=15:ROWS=4800
test "$(wc -l < market2.csv)" -eq 792
