set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-6} CLOCKED=1
python3 $D/panel.py ranked1 dag4147:2,tough70891:0 2.0 98740317 dunlin mr14 apexr1a mr29 mr07 pricing:0 learn:0 learn:1 learn:2 learn:4 learn:8 learn:16 learn:32 learn:64 learn:128 learn:129 learn:130 learn:384 learn:512 learn:768 learnN:0 learnN:1 learnN:2 learnN:4 learnN:128 learnN:384 learnN:768 
