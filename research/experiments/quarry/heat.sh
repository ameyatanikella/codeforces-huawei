set -eu
D=research/experiments/quarry
bash $D/build.sh heat heat.py
bash $D/run.sh turnover wide random:heat,TARGET=0 slow:heat,TARGET=-1 active:heat,TARGET=1 broad:heat,TARGET=-1,PART=.43,AMP=1.15,PERIOD=80 quick:heat,PERIOD=12,AMP=1.22,TARGET=1
