set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py orbit44 traits80315:0:17:23,spread90531:0:0:6,dag65037:0:12:19,tight671293:0:0:6 2.1 609435 dunlin dunlin:r mr36 mr37 r4raw axis:4 axis:74 axisN:74 parts:0 partsN:0 mix128 mix129 mix131 mix135 orbit:0 orbit:1 orbit:2 orbit:3 orbit:4 orbit:7 orbit:8 orbit:9 orbit:10 orbit:11 orbit:16 orbit:32 orbit:64 orbit:128 orbit:256 orbit:264 orbit:512 orbit:523 orbit:1024 orbit:1032 orbitD:0
