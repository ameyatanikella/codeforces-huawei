set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-5} CLOCKED=1
python3 $D/panel.py retain31 traits80315:0:2:17,spread90531:0:6:21,dag65037:0:0:12,tight671293:0:16:24 2.0 704331 dunlin dunlin:r mr36 mr37 mr76 mr77 r4raw retention:0 retention:2 retention:3 retention:4 retention:5 retention:6 retention:12 retention:16 retention:22 retention:32 retention:64 retention:128 retention:140 retentionN:0 retentionN:6 retentionN:128
