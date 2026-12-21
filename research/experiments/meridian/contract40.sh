set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py contract40 traits80315:1:8:14,spread90531:1:6:14,dag65037:1:8:15,tight671293:1:10:14 2.1 1893155 dunlin dunlin:r mr36 mr37 r4raw parts:0 outer:0 axis:4 axis:74 contract:0 contract:1 contract:2 contract:4 contract:5 contract:6 contract:8 contract:16 contract:32 contract:35 contract:36 contract:64 contract:66 contract:68 contract:128 contract:130 contract:132 contract:256 contract:512 contract:768 contract:772 bill:0 bill:2 bill:768
