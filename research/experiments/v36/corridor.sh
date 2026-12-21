set -euo pipefail
source low_power_check.sh
if [ "${1:-}" != --dry ];then bash corridorcheck.sh;fi
arms=(counter co0=corridor:AIM=0 co1=corridor co2=corridor:AIM=2 co3=corridor:AIM=3 co4=corridor:AIM=4 co5=corridor:AIM=5 co6=corridor:AIM=6 co7=corridor:SINGLE=0 co8=corridor:STRIDE=4096:OPEN=.42 co9=corridor:SPAN=230:SPICE=0 co10=corridor:OPEN=.64:STRIDE=2048:SPAN=34)
python3 cftrial.py step01 611358981 529208 "${arms[@]}" "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py step01 --control v27b
 python3 pairedc.py step01 --control counter
 python3 corridordata.py step01
fi
