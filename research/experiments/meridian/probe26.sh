set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py probe26 traits80315:1:0:10,spread90531:1:0:7,dag65037:1:0:8 2.0 285527 dunlin dunlin:r mr36 mr37 r4raw compass:0 channel:0 channel:16 compassN:0 channelN:0 moor:0 moor:66
