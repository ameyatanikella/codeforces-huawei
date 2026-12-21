set -eu
D=research/experiments/quarry
bash $D/run.sh learn25 s03 small:learn,LEARN=.55 mid:learn accustomed:learn,PERSIST=.35
