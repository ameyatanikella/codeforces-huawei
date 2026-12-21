set -eu
d=research/experiments/landfall
python3 $d/balance.py
python3 $d/history.py >$d/cases.txt
python3 $d/final_checks.py
python3 $d/valid.py
python3 $d/readout.py >$d/report.txt
