set -euo pipefail
D=research/experiments/v45
B=bin/v45_study
R=research/results/v45
case "$1" in
 support) python3 "$D/shared.py" support "$B/dev" 2.0 0 counter policy policy:A_PUSH=3.6,A_REL=1,A_WIDTH=.15,A_FOCUS=4 policy:A_PUSH=-1.8,A_FOCUS=6,A_ROWS=96 policy:A_PUSH=.8,A_FOCUS=9,A_WIDTH=.15;;
 steer) python3 "$D/shared.py" steering "$B/dev" 2.0 1,2 counter policy:A_PUSH=3.6,A_REL=1,A_WIDTH=.15,A_FOCUS=4 steer:A_PUSH=3.6,A_REL=1,A_WIDTH=.15,A_FOCUS=4,A_REPLACE=3,A_BID=.65,A_ROWS=96,A_PERIOD=524288 steer:A_PUSH=.7,A_REL=.6,A_WIDTH=.32,A_REPLACE=5,A_BID=.42,A_COUNT=12,A_PERIOD=524288 steer:A_PUSH=1.5,A_REL=1,A_FOCUS=2,A_REPLACE=2,A_COUNT=2,A_INCOMING=0,A_PERIOD=524288;;
esac
