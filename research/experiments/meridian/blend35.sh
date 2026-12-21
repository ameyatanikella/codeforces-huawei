set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py blend35 traits36411:2:2:11,spread65317:2:0:5,dag4147:2:3:10,tight59133:1:1:5 2.05 3847911 dunlin dunlin:r mr36 mr37 mr76 r4raw beacon:4 axis:4 axis:8 axis:74 axis:89 axis:121 axis:182 axis:345 axisN:74 dividend:0 dividend:1 dividend:4 dividend:8 dividend:16 dividend:32 dividend:64 dividend:128 dividend:256 dividend:512 dividend:324 dividendN:0 dividendN:128
