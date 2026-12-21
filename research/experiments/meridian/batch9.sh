set -eu
D=research/experiments/meridian
export WORKERS=6 CLOCKED=1
PYTHONPATH=$D python3 -c "from cpu import *;cpumany(published(['mr05']))"
python3 $D/panel.py pulse1 wide38681:2,dag4147:2 2.0 44821 pulse:0 pulse:1 pulse:3 pulse:7 pulse:9 pulse:17 pulse:33 pulse:71 focus:0 focus:1 focus:2 focus:6 focus:9 focus:32 focus:65 focus:129 focus:522 focus:1028 pricing:0 mr01 dunlin mr05 gapval:12 gapval:35 flex:0 flex:4 flex:22 flex:70 flex:324
