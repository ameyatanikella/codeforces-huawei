set -e
bash build.sh flood
python3 replay.py flood1 ledger .19 trellis:ROWS=1680 trellis:ROWS=600 trellis:ROWS=192 trellis:ROWS=64 flood:ROWS=600:PAD=1:TAKE=130 flood:ROWS=128:PAD=2:TAKE=54 flood:ROWS=96:PAD=3:TAKE=32 flood:ROWS=192:PAD=4:TAKE=55:RULE=1 flood:ROWS=330:PAD=4:TAKE=63:RULE=2 flood:ROWS=720:PAD=6:TAKE=1 
