set -euo pipefail
source low_power_check.sh
if [ "${1:-}" != --dry ];then bash forwardcheck.sh;fi
arms=(counter splitbeam f0=forward:ASSIGN=0 f1=forward f2=forward:DIR=2 f3=forward:DIR=3
    f4=forward:DIR=3:PER=1:EVERY=512 f5=forward:DIR=3:ASSIGN=4 f6=forward:DIR=3:EVERY=512:SPAN=28
    f7=forward:DIR=3:BEGIN=.58:EVERY=512 f8=forward:DIR=3:HEAT=0:GUIDE=0)
python3 cftrial.py dualsplit01 4091707521 73396 "${arms[@]}" "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py dualsplit01 --control v27b
 python3 pairedc.py dualsplit01 --control counter
 python3 forwardstats.py
fi
