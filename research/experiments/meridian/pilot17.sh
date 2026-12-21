set -eu
D=research/experiments/meridian
export WORKERS=4 CLOCKED=1
python3 $D/panel.py pilot17 dag4147:2:0:13,tough70891:0:10:22 2.0 98740317 dunlin mr14 mr30 mr29 pricing:0 learn:0 learn:1 learn:2 learn:4 learn:8 learn:16 learn:64 learn:128 learn:384 learnN:0 learnN:1 learnN:128 closure:0 closure:1 closure:2 closure:4 closure:8 closure:16 closure:32 closure:64 closure:128 closureN:1 closureN:64 race:0 race:256 splice:0 splice:128 imprint:0 imprint:512
