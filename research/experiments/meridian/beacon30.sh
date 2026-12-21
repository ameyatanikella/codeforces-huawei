set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-5} CLOCKED=1
python3 $D/panel.py beacon30 traits80315:2:0:14,spread90531:2:4:15,dag65037:2:2:18,tight671293:1:1:10 2.0 418173 dunlin dunlin:r mr36 mr37 mr76 r4raw beacon:1 beacon:2 beacon:4 beacon:5 beacon:9 beacon:53 beacon:69 beacon:133 beacon:197 beacon:245 beacon:309 beacon:517 beacon:1029 beacon:2053 beacon:4101 beaconN:5 beaconN:245
