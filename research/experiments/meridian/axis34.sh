set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py axis34 traits36411:2:2:18,spread65317:2:0:14,dag4147:2:3:15,tight59133:1:1:9 3.6 4381407 dunlin dunlin:r mr36 mr37 mr76 mr77 r4raw beacon:4 beacon:4101 beacon:133 axis:4 axis:8 axis:16 axis:32 axis:64 axis:128 axis:256 axis:69 axis:74 axis:89 axis:121 axis:154 axis:182 axis:374 axis:345 axisN:74 axisN:89
