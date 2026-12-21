set -eu
D=research/experiments/quarry
bash $D/build.sh learn learn.py
bash $D/run.sh policy wide small:learn,LEARN=.55 mid:learn high:learn,LEARN=3 fresh:learn,PERSIST=-.5 accustomed:learn,PERSIST=.35
