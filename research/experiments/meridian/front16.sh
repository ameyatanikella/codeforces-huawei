set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-6} CLOCKED=1
PYTHONPATH=$D python3 $D/gate.py python3 -c "from cpu import *;cpumany(published('mr29 mr27 mr14 mr25 mr30 seriema spoonbill jacana manakin auklet'.split()))"
python3 $D/panel.py front16 spread65317:2,traits36411:0 3.6 43691817 dunlin dunlin:r mr14 mr14:r mr29 mr27 mr30 mr25 seriema spoonbill jacana manakin auklet mr07 apexr1a pricing:0
