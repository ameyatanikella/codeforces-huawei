set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py confirm41 traits80315:1:0:8,spread90531:1:0:6,dag65037:1:1:8,tight671293:1:6:10 3.6 1052103 dunlin dunlin:r mr36 mr37 r4raw parts:0 parts:0@3.60 partsN:0 outer:0 outer:5 axis:4 axis:74 axisN:74 contract:0 tilt:1 mix128 mix129 mix135
