set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-5} CLOCKED=1
python3 $D/panel.py dispatch43 traits80315:2:0:8,spread90531:2:1:6,dag65037:2:0:7,tight671293:0:9:14 2.4 503779 dunlin dunlin:r mr36 mr37 r4raw axis:4 axis:74 axisN:74 parts:0 mix128 mix131 mix133 mix135 lat:7 lat:15 lat:47 lat:175 lat7:15 latK:15 contract:0 contract:2 contract:4 contract:768 delay:0 delay:8 delay:72 delay:256 tilt:1 tilt:33 tilt:97 tilt:1027
