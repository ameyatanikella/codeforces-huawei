set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-5} CLOCKED=1
python3 $D/panel.py candidates33 traits80315:0:2:17,spread90531:0:6:21,dag65037:0:0:12,tight671293:0:16:24 2.0 704331 dunlin dunlin:r mr36 mr37 mr76 mr77 r4raw retention:0 retention:2 retention:6 retention:12 retention:16 retention:64 retention:128 retentionN:0 retentionN:6 frontier:1 frontier:0 frontier:2 frontier:8 frontier:17 frontier:34 frontier:64 frontier:130 frontier:512 frontierN:0 ferry:0 ferry:3 ferry:16 ferry:27 ferry:67 ferry:83 ferryN:83
