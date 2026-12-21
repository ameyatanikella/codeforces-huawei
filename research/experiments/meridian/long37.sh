set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py long37 traits36411:2:11:20,spread65317:2:6:11,dag4147:2:11:18,tight59133:1:7:11 3.6 4316013 dunlin dunlin:r mr36 mr37 r4raw mr101 mr102 mr104 mix105 mix106 mix107 mix118 mix119 frontierN:0 ferry:3 retention:128 beacon:4 axis:74 dividend:0 parts:0 outer:5 outer:0 outer:21
