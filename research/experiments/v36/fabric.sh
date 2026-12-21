set -eu
bash build.sh fabric
export WORKERS=6
python3 cabling.py mesh1 1.91 coast2,wave1,study1 stages adjusted fabric:ROWS=17800:BEG=.176
python3 stats.py mesh1.csv
python3 rate.py mesh1
python3 wired.py mesh2 mesh1 2.0 fabric:ROWS=17800 fabric:ROWS=1540 fabric:ROWS=3200 fabric:ROWS=6300 fabric:ROWS=9800 fabric:ROWS=12100 fabric:ROWS=4500:FROM=35 fabric:ROWS=6300:TO=75 fabric:ROWS=6100:FROM=7:TO=89 fabric:ROWS=1540:FROM=11
test "$(wc -l < mesh2.csv)" -eq 720
