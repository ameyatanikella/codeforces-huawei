set -euo pipefail
D=research/experiments/v45
B=bin/v45_study
python3 "$D/shared.py" paths "$B/dev" 2.0 3 counter jump jump:J_PERIOD=32768,J_ROWS=32,J_HORIZON=64,J_KEEP=.13,J_HEAT=1.4 jump:J_PERIOD=262144,J_ROWS=152,J_HORIZON=2400,J_KEEP=.75,J_HEAT=1.6 jump:J_PERIOD=65536,J_ROWS=56,J_HORIZON=720,J_KEEP=.05,J_HEAT=3.5 learn
