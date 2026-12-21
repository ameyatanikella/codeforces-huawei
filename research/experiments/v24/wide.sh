set -eu
export BINDIR=/tmp/ic24
python3 follow.py
python3 shift.py 32 5
python3 bench.py wide.csv 1.9 'v20,v23,v24,bridge:WIDE=10' 12345 "$BINDIR"/proxy[67]/*.in "$BINDIR"/world32/*/*.in
python3 screen.py wide.csv
sed "s/isolate.csv/wide.csv/;s/==50/==75/;s/==8/==4/" isolation.py | python3
