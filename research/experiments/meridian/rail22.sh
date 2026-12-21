set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py rail22 high611413:0,loose41137:0 2.0 6233971 dunlin dunlin:r mr14 mr36 mr37 r4raw learn:8 field:0 field:32 fieldN:0 reserve:0 reserve:4 reserve:8 reserve:16 reserve:128 reserve:1024 reserve:4096 reserve:16384 reserveN:0 reserveN:4 reserveN:128 grain:0 grain:1 grain:2 grain:3 grainR:1 grainR:3
