set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py dynamic50 traits80315:0:17:23,spread90531:0:0:6,dag65037:0:12:19,tight671293:0:0:6 2.24 1458341 dunlin dunlin:r mr36 mr37 r4raw axis:4 axis:74 axisN:74 partsN:0 mix129 orbit:0 orbit:2 orbit:8 orbit:11 orbit:16 orbit:64 orbit:512 orbitD:0 trace:0 trace:4 trace:8 trace:68 trace:132 trace:260 trace:1028 traceN:4 meeting:0 meeting:4 meeting:5 meeting:6 meeting:20 meeting:36 meeting:68 meetingD:4 tilt:1027
