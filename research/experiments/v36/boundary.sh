set -euo pipefail
source low_power_check.sh
a=(counter w00=boundary:WALL=0:AIM=0 w01=boundary:WALL=0 w10=boundary:AIM=0 w11=boundary
  w_v=boundary:CHANNEL=2 w_x=boundary:CHANNEL=3 w_b=boundary:CHANNEL=4
  w_hi=boundary:WALL=9:AIM=.84 w_late=boundary:START=55 w_focus=boundary:WALL=0:AIM=1.12)
python3 cftrial.py boundary01 5158093117 491863 "${a[@]}" "$@"
if [ "${1:-}" != --dry ];then
  python3 pairedc.py boundary01 --control v27b
  python3 pairedc.py boundary01 --control counter
  python3 boundary_stats.py
fi
