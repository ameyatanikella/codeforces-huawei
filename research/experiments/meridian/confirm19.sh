set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/panel.py confirm19 high611413:1,loose41137:1,flat64031:1,tight59133:1,shared32567:1 3.6 34894017 dunlin dunlin:r apexr1a mr14 r4raw mr36 mr37 mr41 mr42 mr50 mr52 mr53
