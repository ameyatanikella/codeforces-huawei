set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py history47 traits80315:2:16:23,spread90531:2:14:21,dag65037:2:14:21,tight671293:0:5:9 2.05 4585209 dunlin dunlin:r mr36 mr37 r4raw axis:4 axisN:74 parts:0 partsN:0 mix128 mix129 trace:0 trace:1 trace:2 trace:4 trace:5 trace:8 trace:12 trace:16 trace:20 trace:32 trace:36 trace:64 trace:68 trace:128 trace:132 trace:256 trace:260 trace:512 trace:516 trace:1024 trace:1028 trace:1092 trace:1108 traceN:0 traceN:4 traceN:1028
