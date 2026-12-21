set -euo pipefail
source low_power_check.sh
arms=(counter w0=unwind:MODEL=0 w1=unwind w2=unwind:MODEL=2 w3=unwind:MODEL=3 w4=unwind:MODEL=4 w5=unwind:MODEL=5 w6=unwind:EFFECT=-.84 w7=unwind:MODEL=0:BEND=.48 w8=unwind:MODEL=0:BEND=-.48 w9=unwind:TURN=.69 w10=unwind:MODEL=0:TURN=.69 w11=unwind:MODEL=4:TURN=.7 w12=unwind:MODEL=2:ORIGIN=.245)
python3 cftrial.py warp01 3409524773 813130 "${arms[@]}" "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py warp01 --control counter --arms w0 w1 w2 w3 w4 w5 w6 w7 w8 w9 w10 w11 w12
 python3 pairedc.py warp01 --control v27b
 python3 warpstats.py warp01
fi
