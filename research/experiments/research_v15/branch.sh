set -e
while test "$(wc -l < jumps.csv)" -lt 241;do sleep 1;done
python3 bench.py focus v14,worm@2,worm@2:LEN=256:FREQ=256,worm@2:LEN=512:FREQ=256,worm@2:LEN=256:FREQ=256:CUT=0,worm@2:LEN=256:FREQ=256:TEMP=1.1 dev/hard,dev/fp 1.6 145 1 6 |tee focus.log
