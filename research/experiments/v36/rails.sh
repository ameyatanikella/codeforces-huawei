set -eu
bash build.sh rails
export WORKERS=6
python3 historypost.py track1 snapshots .31 islands rails rails:LEN=20:FREE=9:PICK=1 rails:LEN=32:FREE=8:PICK=0:CENTER=2 rails:LEN=43:FREE=6:PICK=3 rails:LEN=32:FREE=8:PICK=5 rails:LEN=52:FREE=7:PICK=4 rails:LEN=23:FREE=10:PICK=2:CENTER=3 rails:LEN=25:FREE=8:PICK=6:NOISY=.14:CHARGE=.05 rails:LEN=39:FREE=8:PICK=6:PAIR=4:BREADTH=.24:CENTER=1.74
test "$(wc -l < track1.csv)" -eq 880
