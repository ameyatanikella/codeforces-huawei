set -eu
D=research/experiments/quarry
bash $D/build.sh bridge bridge.py
bash $D/run.sh intermediates wide cheap:bridge,FILM=4 deep:bridge,FILM=4,PICK=2 far:bridge,FILM=4,PICK=3 cold:bridge,FILM=4,PICK=2,BEGIN=.58
