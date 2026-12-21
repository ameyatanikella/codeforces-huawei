set -euo pipefail
source low_power_check.sh
a=(counter aimone g10=moving:FANF=0 g01=moving:QUICKF=0 g11=moving gtrial=moving0
     gcheap=moving:UNITS=1 gnext=moving:UNITS=2 gfar=moving:UNITS=3
     glow=moving:QUICKF=2:FANF=2 ghigh=moving:QUICKF=8:FANF=8 aimslotb steersmall)
python3 cftrial.py motion02 5291128907 820779 "${a[@]}" "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py motion02 --control v27b
 python3 pairedc.py motion02 --control counter
 python3 moving_stats.py
fi
