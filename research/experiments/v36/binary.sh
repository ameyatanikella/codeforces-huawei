set -euo pipefail
source low_power_check.sh
if [ "${1:-}" != --dry ];then bash binarycheck.sh;fi
arms=(counter b0=binary:FIT=0 b1=binary b2=binary:FIT=2 b3=binary:FIT=3 b4=binary:FIT=4 b5=binary:FIT=5
  b6=binary:FIT=6:RANGE=17:EVERY=1024 b7=binary:EVERY=128 b8=binary:WARM=0
  b9=binary:EVERY=128:BEGIN=.62 b10=binary:RANGE=95:EVERY=1024)
python3 cftrial.py divide01 3065072707 844199 "${arms[@]}" "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py divide01 --control v27b
 python3 pairedc.py divide01 --control counter
 python3 binary_stats.py
fi
