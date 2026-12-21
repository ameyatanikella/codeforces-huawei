set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-5} CLOCKED=1
python3 $D/panel.py parts36 traits80315:1:11:25,spread90531:1:10:20,dag65037:1:11:25,tight671293:1:10:22 2.0 744091 dunlin dunlin:r mr36 mr37 r4raw mr101 mr102 mr104 mix105 mix106 mix107 mix118 mix119 parts:0 parts:1 parts:2 parts:4 parts:8 parts:16 parts:32 parts:64 parts:128 parts:256 parts:512 parts:1024 parts:2048 partsN:0 partsN:512
