set -eu
D=research/experiments/v42
B=bin/v42_study
python3 "$D"/panel.py sample "$B"/dev 2.0 8 1 v38_original v36d batch:B_GUARD=0 batch batch:B_CREDIT=1 batch:B_CREDIT=1.6,B_STRENGTH=.55,B_ONLY=1 batch:B_CREDIT=.65,B_STRENGTH=.55,B_CHANCE=12,B_DEGREE=3 batch:B_CREDIT=.5,B_STRENGTH=.32,B_CHANCE=6,B_DEGREE=5
python3 "$D"/panel.py runs "$B"/dev 2.0 8 -3 v38_original v36d contract:R_TIP=0 contract contract:R_TIP=4,R_CHAIN=3,R_SLIDE=4 contract:R_TIP=7,R_CHAIN=1,R_BONUS=1.8,R_SLIDE=5,R_MINIMUM=14 contract:R_TIP=5,R_CHAIN=3,R_PULL=3,R_PACE=.86 contract:R_TIP=4,R_DAMP=.6,R_BONUS=2,R_MINIMUM=12
