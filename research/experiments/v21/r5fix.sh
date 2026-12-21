set -e
LOG=1 sh run.sh fix5 1.55 v20,lab:MODE=3:K=4,lab:MODE=0:K=8,lab:MODE=3:K=3:SPAN=96:PRESS=.17,lab:MODE=3:K=0 7
python3 diag.py fix5.csv
python3 mkhold.py
