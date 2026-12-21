set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py lat38 traits80315:2:0:16,spread90531:2:1:14,dag65037:2:0:14,tight671293:0:9:16 2.34 4123349 dunlin dunlin:r mr36 mr37 r4raw outer:5 ferry:3 mix118 lat:0 lat:1 lat:5 lat:7 lat:13 lat:15 lat:31 lat:47 lat:79 lat:175 lat:271 lat:559 lat:63 lat:1023 lat7:7 lat7:15 lat7:47 lat7:175 latK:7 latK:15 latK:47 latK:175
