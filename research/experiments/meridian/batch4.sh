set -eu
D=research/experiments/meridian
python3 $D/design.py wide:38681:3 thin:37282:2 mix:72913:2 tough:70891:3 order:30256:2 dag:4147:3
WORKERS=8 python3 $D/panel.py time2 wide38681:0,thin37282:0,tough70891:0,dag4147:0 2.0 7716331 mr01 mr01:r dunlin pricing:0 kagu@6 mr01@6
