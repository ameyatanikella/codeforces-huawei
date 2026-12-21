set -eu
D=research/experiments/quarry
bash $D/build.sh contrast contrast.py
bash $D/run.sh contest25 s01 joint:contrast latent:contrast,CONTRAST=1 plus:contrast,CONTRAST=2 minus:contrast,CONTRAST=2,RIVAL=-.25
