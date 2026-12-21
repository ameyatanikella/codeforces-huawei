set -eu
python3 research/experiments/v42/panel.py live bin/v42_study/next 2.0 8 -2 v38_original v36d soft:U_WHEN=2 soft soft:U_STEP=.027,U_DEPTH=320,U_MIX=.5,U_HEAT=.27,U_PRIOR=1 soft:U_WHEN=.48,U_STEP=.05,U_DEPTH=780,U_PRESS=1.5,U_WARP=.8,U_EARLY=.22 soft:U_WARP=1.1,U_WHEN=2,U_EARLY=.22 soft:U_GOAL=1.6,U_WARP=.55,U_EARLY=.16,U_PRIOR=1,U_DEPTH=512
