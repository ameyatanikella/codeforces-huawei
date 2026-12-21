set -eu
D=research/experiments/quarry
bash $D/build.sh epoch epochs.py
bash $D/run.sh feedback wide orig:epoch,PHASES=0 early:epoch every:epoch,PHASES=12,WIDTH=320,AT=.36,BACK=2 raise:epoch,PHASES=7,AT=.48,SURGE=.23,WIDTH=480 tall:epoch,PHASES=3,AT=.58,WIDTH=1400,BACK=2
