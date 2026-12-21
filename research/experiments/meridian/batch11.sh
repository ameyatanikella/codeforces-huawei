set -eu
D=research/experiments/meridian
export WORKERS=7 CLOCKED=1
python3 $D/combo.py build
python3 $D/audit.py ctAud traits36411:1,spread65317:1,budget23481:1,tests:all,ex:all .4 0
python3 $D/panel.py combo1 traits36411:1,spread65317:1,budget23481:0 3.6 5801473 mr01 mr07 mr09 mr09:r combo3 combo5 combo6 combo7 combo7:r dunlin pricing:0
