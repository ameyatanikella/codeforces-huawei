set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-5} CLOCKED=1
python3 $D/panel.py review46 traits80315:2:8:16,spread90531:2:6:14,dag65037:2:7:14,tight671293:0:14:16 3.6 3569403 dunlin dunlin:r mr36 mr37 r4raw axis:4 axis:74 axisN:74 parts:0 partsN:0 partsN:0@3.60 mix128 mix129 mix131 mix135 mix136 lat:15 lat7:15 orbit:0 tilt:1027 contract:4
