set -eu
bash build.sh recall
export WORKERS=6
python3 bench.py echo1 1.79 study0,probe0,wave1,delta3 stages zoom vcurr recall recall:JOURNAL=0:PACE=32768:PEAK=1:REFILL=0 recall:JOURNAL=2:PACE=16384:OLD=3 recall:JOURNAL=3:PACE=8192:OLD=4:SUB=4 recall:REFILL=0:OLD=6:SUB=0 recall:REFILL=1:OLD=4:SUB=0 recall:JOURNAL=1:PACE=4096:SUB=8:PEAK=1:OLD=7:REFILL=0 recall:JOURNAL=1:PACE=32768:DEC=4:SUB=7:OLD=6
python3 stats.py echo1.csv
python3 totals.py echo1
python3 meters.py echo1 BOOK
SHORT=1 python3 strata.py echo1 recall
