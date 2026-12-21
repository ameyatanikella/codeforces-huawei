set -eu
bash build.sh trail
python3 bench.py trail1 1.55 study2,study3 rapid trail trail:TAKE=.72:CR=.71:GOAL=.024:ROOM=.35 trail:TAKE=.5:CHOICES=4:SCANS=14:SPAN=3:DEP=6 trail:TAKE=.66:CR=.96:WANDER=.15:GOAL=.09:FLOOR=.012 trail:TAKE=.75:TABU=0:WANDER=.09:ROOM=.31:DEP=5:GOAL=.067 >trail1.log
