set -eu
d=research/experiments/aurora
bash $d/build.sh capslow aurora fix bill cap continuity fast sundial regret half
bash $d/build.sh compslow aurora fix bill cap half
WORKERS=7 python3 $d/four.py halfclock bills 4.0 compass:compslow capstan:capslow
python3 $d/audit_stats.py halfclock
