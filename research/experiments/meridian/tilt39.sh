set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py tilt39 traits80315:2:16:25,spread90531:2:14:21,dag65037:2:14:20,tight671293:0:6:9 2.25 4191311 dunlin dunlin:r mr36 mr37 r4raw outer:5 ferry:3 mix118 tilt:0 tilt:1 tilt:2 tilt:3 tilt:5 tilt:6 tilt:7 tilt:9 tilt:10 tilt:17 tilt:33 tilt:34 tilt:35 tilt:65 tilt:66 tilt:67 tilt:97 tilt:98 tilt:99 tilt:129 tilt:257 tilt:513 tilt:1027 tilt:2051 arc:1 arc:33 arc:97
