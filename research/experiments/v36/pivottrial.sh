set -euo pipefail
source low_power_check.sh
if [ "${1:-}" != --dry ];then bash pivotcheck.sh;fi
arms=(counter p0=pivot:SIDES=0 p1=pivot p2=pivot:SIDES=2 p3=pivot:SIDES=3
  p4=pivot:REACH=7:BLOCKS=4:EVERY=512 p5=pivot:REACH=23:BLOCKS=9:EVERY=8192
  p6=pivot:BEGIN=.59:EVERY=1024 p7=pivot:PIVOT=0 p8=pivot:TOSS=0 p9=pivot:PIVOT=8:EVERY=1024
  p10=pivot:SIDES=2:EVERY=512:REACH=9:BLOCKS=3)
python3 cftrial.py pivots01 2801633747 497123 "${arms[@]}" "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py pivots01 --control v36c
 python3 pairedc.py pivots01 --control counter
 python3 pivotstats.py
fi
