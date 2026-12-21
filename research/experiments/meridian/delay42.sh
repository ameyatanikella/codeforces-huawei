set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py delay42 traits36411:1:14:20,spread65317:1:12:18,dag4147:1:13:20,tight59133:0:3:9 2.25 1385819 dunlin dunlin:r mr36 mr37 r4raw parts:0 outer:0 axis:4 axis:74 delay:0 delay:1 delay:2 delay:4 delay:8 delay:9 delay:16 delay:17 delay:18 delay:24 delay:32 delay:64 delay:65 delay:72 delay:80 delay:88 delay:128 delay:256 delay:264 delay:320 delay:512 delay:528 delay:1024 delay:1032 delayA:0 delayA:8 delayA:72
