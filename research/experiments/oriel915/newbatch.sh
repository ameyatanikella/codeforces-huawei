set -eu
D=research/experiments/oriel915
if python3 $D/weave.py >$D/weave.build.log 2>&1; then
 python3 $D/replay.py weave1 'dag65037:0,traits80315:0,flat64031:0,open4972:0,tight671293:0,budget23481:1' .20 'weave:1' 'weave:3+DEP=11+W=8+VIS=1100+PAIR=1200' 'weave:0+W=9+DEP=7+DS=.22' 'weave:1+POST=1+W=8+PAIR=850' 'weave:0+LOSS=.45+TOL=.45+DEP=11+DS=.22' || tail -10 $D/weave.build.log
fi
python3 $D/bench.py islands1 'order30256:0,shared26077:0,high31579:1,tough70891:1,mix72913:1' 2.11 kagu dunlin lean 'parcels:3' 'parcels:11+PORT=.18+KEEP=.42' 'parcels:3+PORT=.43+KEEP=.72+HEAT=1.18' 'parcels:3+PORT=.15+KEEP=.70+HEAT=1.12+FROM=.45' 'parcels:1+PORT=.28+KEEP=.58+FROM=.12+SPAN=.025' 'parcels:11+KEEP=.8+HEAT=1.27+TRUST=1.3' 'splice:22+HZ=11' 'splice:21+HZ=32' 'splice:0+HZ=5'
python3 $D/compare.py islands1
