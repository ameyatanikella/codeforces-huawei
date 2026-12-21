set -eu
D=research/experiments/quarry
bash $D/build.sh slide slides.py
bash $D/run.sh shifts wide plain:slide one:slide,FILM=3,CHUNK=1 mix:slide,FILM=3,CHUNK=6,SPREAD=57 dense:slide,FILM=3,RATIO=4,BEGIN=.52 cluster:slide,FILM=3,CHUNK=3,SPREAD=13,RATIO=3
