set -e
D=research/experiments/v87
TR=.12 TAG=_plain bash $D/replay.sh
TR=.044 SIZE=64 SLICE=.012 TAG=_cold bash $D/replay.sh
TR=.07 SIZE=175 SLICE=.06 TAG=_mild bash $D/replay.sh
TR=.082 SIZE=34 SLICE=.015 TAG=_tight bash $D/replay.sh
