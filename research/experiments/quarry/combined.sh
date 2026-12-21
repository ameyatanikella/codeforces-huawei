set -eu
D=research/experiments/quarry
bash $D/build.sh joint joint.py
bash $D/run.sh combined s02 fast:epoch,PHASES=12,WIDTH=320,AT=.36,BACK=2 failed:bridge,FILM=4,PICK=2 both:joint,FILM=4,PICK=2,PHASES=12,WIDTH=320,AT=.36,BACK=2 sprint:epoch,PHASES=24,WIDTH=192,AT=.31,BACK=2
